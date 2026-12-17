# Platform-ABI Indirect Calls and Unified Variadics (`plans/indirect-call-abi.md`)

| Wave | Scope | Target Version | Status | Owner |
|---|---|---|---|---|
| Wave 1 | `src/cx_abi_call.cx`, `src/cx_abi_return.cx` FP extension, `facts/abi-call-limits.tsv` -> `src/cx_limits.cx` | v0.5.136 | in-progress | team |
| Wave 2 | SysV x86_64 default + Tape x86_64 indirect calls & `va_list` | v0.5.137 | planned | team |
| Wave 3 | `win/x86_64` default backend indirect calls & `va_list` | v0.5.137 | planned | claude-win |
| Wave 3b | ARM64 three OSes (`lnx/arm64`, `osx/arm64`, `win/arm64`) default + Tape arm64 | v0.5.138 | planned | team |
| Wave 4 | By-value aggregate (struct/union) platform ABI across foreign & CX fnptrs | v0.5.138-v0.5.139 | planned | team + claude-win |

## 1. Problem Statement

Today, indirect calls through function pointers (`fp(...)`, `arr[i](...)`, `s.m(...)`, `p->m(...)`) diverge across backends and targets:
- x86_64 default, arm64 default, and Tape each maintain separate ad-hoc argument marshaling, return-value retrieval, and variadic slot logic.
- Variadic functions on x86_64 still use a CX-private unified slot layout instead of platform `va_list`, preventing a function pointer of a standard C variadic prototype from calling both CX-compiled variadic functions and host libc functions with mixed `int`/`double` arguments.
- Function-pointer signatures on structs, typedefs, arrays, and globals historically lost parameter/return metadata in individual code paths, causing silent wrong values on floating-point returns (`xmm0`/`s0`/`d0`), implicit parameter conversions (`int -> double`, `double -> float`), and Darwin/Win64 ARM64 variadic calls.

## 2. Target Architecture (`src/cx_abi_*.cx`)

### 2.0 Taking the Address of a CX Function (Path A: Zero-Thunk Native ABI)
This design selects **Path A**: CX's internal calling convention for floating-point, variadic, and (in Wave 4) by-value struct parameters and returns equals the platform ABI directly. Taking the address of any CX function (`&fn` or `fn` decay) yields its direct code address with **no wrapper thunk**. A host C caller (`.so`/`.dll` compiled by gcc/clang/MSVC) can invoke a CX function pointer directly using standard platform ABI, and CX can invoke a host libc/OS function pointer directly using the same code path.

All three code generators (x86_64 default, arm64 default, Tape) consume a single set of target-indexed ABI tables under `src/cx_abi_*.cx`:

### 2.1 `src/cx_abi_return.cx` (extend existing)
- Unifies call return-value retrieval for both direct and indirect calls across all 6 targets:
  - Integer widths (`i8`/`u8`/`i16`/`u16`/`i32`/`u32`/`i64`/`u64`/`ptr`): sign/zero extension kind.
  - Floating-point returns: `f32` (`xmm0` / `s0`) and `f64` (`xmm0` / `d0`).
  - Aggregate returns: hidden return buffer register (`rdi` on SysV x64, `rcx` on Win64 x64, `x8` on AAPCS64/Apple/Win64 ARM64), extended in Wave 4 for register-returned small aggregates.

### 2.2 `src/cx_abi_call.cx` (new)
Single table indexed by `(arch, os_kind)` driving argument classification and stack discipline for both direct and indirect calls:

| Target | GPR args | FPR args | Variadic calling convention | Stack alignment & home |
|---|---|---|---|---|
| `lnx/x86_64`, `osx/x86_64` | `rdi,rsi,rdx,rcx,r8,r9` | `xmm0..xmm7` | `al = n_xmm` (0..8); FP in `xmm`, int in GPR, overflow on stack | 16B before `call` |
| `win/x86_64` | `rcx,rdx,r8,r9` (positional) | `xmm0..xmm3` (positional) | Mirror FP in both `xmmN` and corresponding GPR `rcx..r9`; no `%al`; callee spills `rcx..r9` to caller-allocated 32B home space | 16B before `call` + 32B shadow space |
| `lnx/arm64` | `x0..x7` | `s0..s7` / `d0..d7` | Same register rules (`x0..x7`, `d0..d7`), overflow on 8B stack | 16B `sp` |
| `osx/arm64` | `x0..x7` | `s0..s7` / `d0..d7` | All anonymous args on 8B-aligned stack (never in `x`/`d` regs) | 16B `sp` |
| `win/arm64` | `x0..x7` | `s0..s7` / `d0..d7` | Variadic functions use integer convention for all args (including named and anonymous FP in `x0..x7`, overflow on stack); no x64-style mirroring, no 32B caller shadow space; callee allocates its own register save area | 16B `sp` |

- **Signature propagation invariant**: every function-pointer value (local, global, static, typedef, struct/union member, array element, cast) carries a canonical `CxCallSig` (return kind, fixed param count, `variadic` flag, per-param FP/single/width masks). Fixed arguments are always implicitly converted to the declared parameter type before marshaling; anonymous variadic `float` is promoted to `double`.
- **Argument count limit**: unified to `>= 127` (C11 5.2.4.1) via `facts/abi-call-limits.tsv` -> `src/cx_limits.cx`; no hardcoded `6`/`8`/`12`/`24` literals outside `cx_limits.cx`.

### 2.3 `src/cx_abi_va.cx` (new, merged with Host ABI Plan B)
Retires the CX unified variadic slot in favor of native platform `va_list`:
- **SysV x86_64 (`lnx/x86_64`, `osx/x86_64`)**: `typedef struct __va_list_tag va_list[1];` (`sizeof(va_list) == 24`, decays to pointer as parameter `sizeof == 8`); prologue saves `rdi..r9` (48B) + `xmm0..xmm7` (128B, gated on `al != 0`) into 176B `reg_save_area`. Callgrind Ir impact of the 176B variadic prologue must be measured parent vs candidate on the same variadic fixture across both `al == 0` (integer-only) and `al != 0` (FP) paths; the Ir ratchet only tightens and is never relaxed.
- **Win64 x86_64 (`win/x86_64`)**: `typedef char *va_list;` (`sizeof == 8`); callee spills `rcx..r9` into caller-allocated 32B home space.
- **Win64 ARM64 (`win/arm64`)**: `typedef char *va_list;` (`sizeof == 8`); callee allocates its own `x0..x7` register save area (no caller shadow space).
- **AAPCS64 Linux (`lnx/arm64`)**: 32B `struct __va_list` (`__stack`, `__gr_top`, `__vr_top`, `__gr_offs`, `__vr_offs`).
- **Apple ARM64 (`osx/arm64`)**: `typedef char *va_list;` pointing directly to the 8B-aligned stack argument area.
- **Dirty upper 32 bits**: `va_arg(ap, unsigned int)` zero-extends (`mov eax, eax` / `mov w0, w0`) per SysV/AAPCS64 rules where upper 32 bits of 32-bit GPR args are unspecified.

## 3. Migration Order

1. **Wave 1 (v0.5.136, team)**: Land `src/cx_abi_call.cx`, extend `src/cx_abi_return.cx` for FP returns, and generate `src/cx_limits.cx` from `facts/abi-call-limits.tsv` (`>= 127` args). No behaviour change yet; existing gates stay green.
2. **Wave 2 (v0.5.137, team)**: Migrate SysV x86_64 default backend + Tape x86_64 indirect calls and `va_list` (`__va_list_tag[1]`) onto `cx_abi_call.cx` / `cx_abi_va.cx`.
3. **Wave 3 (v0.5.137, `claude-win`)**: Migrate `win/x86_64` default backend onto the exact same `cx_abi_call.cx` / `cx_abi_va.cx` tables (FP-in-GPR mirroring, 32B caller home space, `char *va_list`).
4. **Wave 3b (v0.5.138, team)**: Migrate ARM64 three OSes (`lnx/arm64`, `osx/arm64`, `win/arm64`) default backend + Tape arm64 onto `cx_abi_call.cx` / `cx_abi_va.cx` (retiring ad-hoc `A64Variadic` / `ffp` packing; `win/arm64` variadic uses integer convention + callee save area).
5. **Wave 4 (v0.5.138-v0.5.139, team + `claude-win`)**: Migrate by-value struct/union parameters and returns to platform ABI:
   - SysV x86_64: per-eightbyte classification for `<= 16B` aggregates (unaligned fields -> `MEMORY`; if remaining GPR/XMM registers are insufficient, the entire aggregate falls back to the stack).
   - Win64 x86_64: `1`/`2`/`4`/`8B` aggregates scalarized in GPR; other sizes passed by hidden pointer.
   - AAPCS64 (`lnx/arm64`, `osx/arm64`, `win/arm64`): HFA in `s0..s3` / `d0..d3` (except `win/arm64` variadic functions per §2.2) and `<= 16B` non-HFA in `x` registers.

## 4. Acceptance & Negative Controls (T1 / T2 / T5)

- **Bidirectional host <-> CX interop (Path A, zero-thunk)**:
  - Three compatible-prototype pairs, each compared CX vs host byte-for-byte with mixed `int`/`double` arguments:
    1. `int (*)(char *, size_t, const char *, ...)` -- CX `snprintf` vs host `snprintf`;
    2. `int (*)(FILE *, const char *, ...)` -- CX `fprintf` vs host `fprintf`;
    3. `int (*)(char *, size_t, const char *, va_list)` -- CX `vsnprintf` vs host `vsnprintf`.
  - CX calls a gcc/clang-compiled `.so`/`.dll` helper through a function pointer with mixed `int`/`double`/`float`/pointer/127-arg parameters.
  - Host C code calls a CX function pointer (`&cx_fn` passed to host without any thunk) for `v*`, variadic, and FP-returning functions; outputs match byte-for-byte.
  - Win64 mixed `int`/`double` calls through a function pointer to host UCRT `snprintf`.
  - SysV dirty upper-32-bit GPR (`0xDEADBEEF_FFFFFFFF` in `rsi`) passed to `va_arg(ap, unsigned int)` yields `4294967295`.
- **Wave 4 acceptance**:
  - Windows: `SetConsoleCursorPosition(HANDLE, COORD)` (4B struct passed by value).
  - `q20`: taking the address of libc functions and invoking them through function pointers.
  - SysV (`lnx/x86_64` and `osx/x86_64`): at least one `<=16B` struct passed and returned by value across foreign function pointers on each OS (covering eightbyte classification and register-exhaustion stack fallback).
  - AAPCS64 (`lnx/arm64` and `osx/arm64`): Homogeneous Floating-point Aggregate (HFA) passed and returned in `s0..s3` / `d0..d3`.
- **Negative controls (mutants only)**:
  - Every ABI rule in `cx_abi_call.cx`, `cx_abi_return.cx`, and `cx_abi_va.cx` has a dedicated `check-mutation` mutant killed only by the new ABI gate (no UB-based negative controls).
- **Gates**: `Lane-Ir` (`compile-ir.yml`), `Lane-APE` (`cx-ape-matrix.yml`), `rt-behaviour-diff`, `rt-emit-allowlist`, `check-mutation`, and native 6-target CI all green per wave.
