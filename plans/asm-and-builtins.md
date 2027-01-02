# Assembly, Intrinsics, and Builtins Policy & Roadmap (`plans/asm-and-builtins.md`)

Status: Draft r4 (final) for v0.5.127 freeze documentation bundle (implementation begins in v0.5.128).
Baseline commit: `50b27505` (v0.5.127).

## 1. Current State (Anchored to v0.5.126 / v0.5.127 Code)

As of `50b27505`, `cx` implements the following behavior across its backends:

- **Statement-level inline assembly & GCC extended assembly**: Rejected. There is no statement-level `asm` / `__asm__` lowering in `src/cx_codegen_x86_64.cx`, `src/cx_codegen_arm64.cx`, or `src/cx_tape_front.cx`. One exception is planned for v0.5.168: an empty template (`plans/cc-compat.md`, "The five projects").
- **Assembly files and object/asm emission**: `-S` (emit assembly) and `-c` (emit relocatable object file) are refused with exit code 2; `.s` / `.S` assembly inputs are not supported (note: `src/cx_main.cx:4565` does not reject the first input solely by suffix, so failure stage and exit code depend on input position/parse).
- **Assembly symbol labels (`__asm__("label")`)**: Parsed only in limited declaration positions (`src/cx_codegen_x86_64.cx:11902`, `src/cx_codegen_arm64.cx:5035-5053`, `src/cx_tape_front.cx:5565`). Today, block-scope `extern` variable labels work (and `arm64:5035-5053` already handles block-scope function asm bindings), whereas **file-scope** `extern` variable labels and **file-scope** function declaration labels fail (at parse, codegen, or link depending on backend).
- **Builtins**: Only three builtins are implemented:
  - `__builtin_expect` (2 args) and `__builtin_expect_with_probability` (3 args), currently **x86_64 default backend only** (`src/cx_codegen_x86_64.cx:6567-6568`, not all six targets)
  - `__builtin_offsetof` (`src/cx_main.cx:1503`, `src/cx_codegen_x86_64.cx:1199,5732`, `src/cx_codegen_arm64.cx:2415,3897`, `src/cx_tape_front.cx:5172`)
- **PRD discrepancy**: `prd.md:22-23` currently states *"asm only for measured hot spots in cx-pkgs/std with a portable C twin"*, which does not reflect the actual compiler surface or the decision to keep hand-written assembly inside Tape lowerer intrinsics rather than user-facing inline assembly.

---

## 2. Track A: User-Visible Compatibility (v0.5.128+, Staged; A1/A2 First)

### A1. Assembly Symbol Labels on File-Scope `extern` Variables and Function Declarations (Bug Fix)

- **Target version**: `v0.5.128`
- **Owner**: Compiler Frontend & Codegen Lead (assigned by `agy-pm` at v0.5.128 kickoff; verified by `ompcdx2`)
- **Classification**: Bug fix (starts with a red regression test on the unfixed compiler per AGENTS.md T1).
- **Minimal reproduction (must fail red before fix, pass green after fix)**:
  ```c
  extern int foo __asm__("bar");
  int bar = 7;
  int main(void) { return foo - 7; }
  ```
- **Scope**:
  - Support `asm("sym")` / `__asm("sym")` / `__asm__("sym")` on file-scope `extern` variable declarations and function declarations (including standard C/POSIX header symbol redirections on Linux/macOS/Windows).
  - Identical behavior in both the default backend and the Tape pipeline (`--via-tape`).
- **6-target acceptance cases (product gate, blocking)**:
  - **Positive** (all 6 targets: `lnx`/`osx`/`win` x `x86_64`/`arm64`):
    1. Minimal file-scope `extern` variable repro above exits `0` (reads `bar == 7`).
    2. Function declaration redirection (`int my_fn(int) __asm__("real_fn"); int real_fn(int x) { return x + 1; }`) returns `42` for `my_fn(41)`.
    3. Both default backend and `--via-tape` produce identical exit code and output.
  - **Negative controls** (all 6 targets):
    1. Empty label `extern int x __asm__("");` -> refused with non-zero exit and explicit diagnostic.
    2. Non-string-literal label `extern int x __asm__(123);` -> refused with non-zero exit.
    3. Label referencing an undefined symbol -> link-time error naming the target symbol (never silent 0).
- **User-visible change**: Real-world C headers using `__asm__("symbol")` for ABI/versioned symbol redirection on file-scope `extern` variables and functions compile and link cleanly on all six targets.

### A2. Empty Compiler Memory Barrier

- **Target version**: `v0.5.128`
- **Owner**: Compiler Codegen & Tape Lowerer Lead (assigned by `agy-pm`; verified by `ompcdx2`)
- **Scope**:
  - Support `__asm__ volatile("" ::: "memory")` and `__asm__ __volatile__("" ::: "memory")` (including `asm` / `__asm` spellings).
  - Lower to a real compiler optimization/scheduling barrier in both default codegen and Tape IR/lowering: all live memory values cached in registers must be invalidated across the barrier, and dead-store elimination / load-store hoisting must not cross it.
- **6-target acceptance cases (product gate, blocking)**:
  - **Positive (substantive compiler-barrier proofs, not compile-only)** (all 6 targets, default backend and `--via-tape`):
    - Note: `__asm__ volatile("" ::: "memory")` is a **compiler-only** optimization/scheduling barrier; it does not emit hardware memory fences or guarantee hardware memory ordering / async-signal safety by itself.
    1. **No dead-store merging (disassembly proof)**: A function writes `*p = 1; __asm__ volatile("" ::: "memory"); *p = 2;` where `p` is a non-volatile pointer; verify via emitted machine code / disassembly that **both** stores are emitted in program order and not collapsed into a single `*p = 2`.
    2. **No load caching across barrier (disassembly proof)**: A function reads `int a = *p; __asm__ volatile("" ::: "memory"); int b = *p; return a + b;`; verify via emitted machine code / disassembly that `*p` is reloaded from memory after the barrier rather than reusing the register holding `a`.
  - **Negative controls** (all 6 targets):
    1. Non-empty template `__asm__ volatile("nop" ::: "memory")` -> refused by A4 with actionable diagnostic (not silently treated as A2).
    2. Non-`"memory"` clobber `__asm__ volatile("" ::: "eax")` -> refused by A4.
- **User-visible change**: Low-level C code using `__asm__ volatile("" ::: "memory")` compiles and preserves compiler-level load/store ordering across the barrier on all six targets.

### A3. Explicit Hardware, Compatibility, and Atomic Builtins

- **Target version**:
  - `v0.5.128` (**A3a**): low-cost compatibility builtins, bit/control/overflow builtins, and x86/arm64 cycle/feature builtins.
  - `v0.5.129` (**A3b**): GCC `__atomic_*` and legacy `__sync_*` source families, native and Tape.
- **Owner**: Compiler Codegen & Tape Lowerer Lead (assigned by `agy-pm`; verified by `ompcdx2`)
- **A3b atomics (P0–P2)**: `facts/builtins-support.tsv` lists the source spellings. No libatomic ABI or 16-byte operations. Use naturally aligned 1/2/4/8-byte objects. Statically known misalignment is rejected; a dynamically misaligned access traps before touching the object.
  - Scalar `_n` and generic load, store, exchange and compare-exchange support the matching GCC source signatures. Generic forms transfer object representations. Failed CAS updates `expected`; successful CAS leaves it unchanged. Weak may use strong CAS.
  - Fetch-before and fetch-after arithmetic and bitwise operations include NAND (`~(old & operand)`). Pointer arithmetic counts bytes. Legacy `__sync_*` uses sequential consistency, including the lock aliases. Lock-free queries do not perform an access.
  - All six order constants are available. Consume is strengthened to acquire or stronger; dynamic valid orders may be strengthened to sequential consistency. Invalid constants are rejected, invalid dynamic orders trap. Failure order cannot be release, acq_rel, or stronger than success. Signal fences constrain the compiler; thread fences also enforce machine ordering. ARM64 uses baseline exclusives, not mandatory LSE. Extra sequentially consistent barriers are conservative; remove only with native litmus evidence.
  - **P3 (`v0.5.130`)**: `<stdatomic.h>` and `_Atomic` cover naturally aligned 1/2/4/8-byte integer, boolean and object pointer values, not full C11 conformance. Implicit loads, stores and supported integer read-modify-writes are sequentially consistent. Pointer increments and C11 fetch-add/sub count elements, not bytes. Use `atomic_flag` through its dedicated operations. Floating-point and aggregate atomics and unsupported compound assignments are rejected. This subset does not require `__has_builtin` or a threads library.
- **Per-builtin specification matrix**:

| Builtin / Header | Authoritative spec | `x86_64` (lnx/osx/win) | `arm64` (lnx/osx/win) | Unsupported refusal / notes |
|---|---|---|---|---|
| `__has_builtin(x)` | Clang Language Extensions (`__has_builtin`) | Preprocessor query reading `facts/builtins-support.tsv` | Same | Supported on all 6 targets; lets ported code feature-detect |
| `__builtin_constant_p(e)` | GCC Manual "Other Built-in Functions" | Compile-time constant check (may conservatively return 0) | Same | Supported on all 6 targets |
| `__builtin_prefetch(...)` | GCC Manual "Other Built-in Functions" | `prefetcht0` or no-op | `prfm` or no-op | Supported on all 6 targets |
| `__builtin_memcpy/memset/memcmp/strlen` | GCC Manual "Other Built-in Functions" | Lowered to intrinsic (Track B) or `std`/libc call | Same | Supported on all 6 targets |
| `__builtin_choose_expr`, `__builtin_types_compatible_p` | GCC Manual "Other Built-in Functions" | Compile-time selection / type check | Same | Supported on all 6 targets |
| `__builtin_huge_val`, `__builtin_inf`, `__builtin_nan` | GCC Manual "Other Built-in Functions" | IEEE 754 constant | Same | Supported on all 6 targets |
| `__builtin_trap()` | GCC Manual "Other Built-in Functions" | `ud2` | `brk #0x1` | Supported on all 6 targets |
| `__builtin_unreachable()` | GCC Manual "Other Built-in Functions" | `ud2` (or trap in `--check`) | `brk #0x1` | Supported on all 6 targets |
| `__builtin_readcyclecounter()` | Clang Language Extensions (`__builtin_readcyclecounter`) | `rdtsc; shl rdx,32; or rax,rdx` | `mrs x0, cntvct_el0` | Supported on all 6 targets; note: on `arm64` this is the virtual timer count, not CPU cycles |
| `__builtin_ia32_rdtsc()`, `__rdtsc()` (`<x86intrin.h>`) | GCC x86 Built-ins / Intel SDM Vol. 2 `RDTSC` | `rdtsc; shl rdx,32; or rax,rdx` | Refused | Compile error on `arm64`: `CXM-builtin-unsupported: __builtin_ia32_rdtsc is x86_64-only` (exit 1); `<x86intrin.h>` provided by `std` |
| `__get_cpuid`, `__get_cpuid_count`, `__cpuid_count` (`<cpuid.h>`), `__builtin_cpu_init`, `__builtin_cpu_supports(feat)` | GCC x86 Built-ins (`<cpuid.h>`, `__builtin_cpu_supports`) | `cpuid` (preserving `rbx`) + runtime feature bitmask | Refused | Compile error on `arm64`: `CXM-builtin-unsupported: x86 cpuid builtin is x86_64-only` (exit 1); `<cpuid.h>` provided by `std` |
| `__builtin_bswap16/32/64` | GCC Manual "Other Built-in Functions" | `rol ax,8` / `bswap` | `rev16` / `rev32` / `rev` | Supported on all 6 targets |
| `__builtin_clz/clzl/clzll` | GCC Manual "Other Built-in Functions" | `bsr` + `xor` (or `lzcnt`), **0 -> bit width** | `clz` (**0 -> bit width**) | Supported on all 6 targets. **cx choice**: input `0` is defined to return bit width (32/64) to avoid silent UB; `--check` may trap |
| `__builtin_ctz/ctzl/ctzll` | GCC Manual "Other Built-in Functions" | `bsf` (or `tzcnt`), **0 -> bit width** | `rbit` + `clz` (**0 -> bit width**) | Supported on all 6 targets. **cx choice**: input `0` is defined to return bit width (32/64) to avoid silent UB; `--check` may trap |
| `__builtin_popcount/l/ll` | GCC Manual "Other Built-in Functions" | SWAR (or runtime-dispatched `popcnt`) | SWAR / `cnt` | Supported on all 6 targets |
| `__builtin_add/sub/mul_overflow` | GCC Manual "Arithmetic with Overflow Checking" | `add`/`sub`/`imul` + `seto`/`setc` | `adds`/`subs`/`mul`+`smulh`/`umulh` | Supported on all 6 targets |
| `__atomic_*` and `__sync_*` | GCC Manual, Atomic Builtins | `mov` / `xchg` / `lock xadd` / `lock cmpxchg` / `mfence` | `ldar` / `stlr` / `ldaxr`+`stlxr` / `dmb ish` | Unsupported object width: `CXM-atomic-unsupported-size` (exit 1) |

- **6-target acceptance cases (product gate, blocking)**:
  - **Positive**:
    - Differential oracle against host GCC/Clang on defined non-zero edge values (`1`, `INT_MIN`, `INT_MAX`, `UINT64_MAX`, sign boundaries, all overflow combinations) on all 6 targets; plus **standalone assertions** (not GCC oracle, since GCC leaves `clz(0)`/`ctz(0)` as UB) verifying `__builtin_clz/clzl/clzll(0)` and `__builtin_ctz/ctzl/ctzll(0)` return the exact bit width (`32`/`64`).
    - **Atomics acceptance (runs today without `std` threads)**:
      1. Signal handler vs main flow atomic flag/counter updates (`__atomic_fetch_add`, `__atomic_exchange_n`, `__atomic_signal_fence`).
      2. Cross-process shared-memory stress (`fork` + `MAP_SHARED` on Linux/macOS; `CreateProcess` + `CreateFileMapping`/`MapViewOfFile` on Windows) performing concurrent `__atomic_fetch_add` and `__atomic_compare_exchange_n` (verifying exact final sum, zero lost updates).
      *(Multi-threaded stress tests will be added once `std` provides threads.)*
  - **Negative controls**:
    1. `__builtin_ia32_rdtsc()` and `__builtin_cpu_supports("avx2")` compiled for `lnx/arm64`, `osx/arm64`, `win/arm64` -> explicit refusal with `CXM-builtin-unsupported` (never silent 0).
    2. Generic `__atomic_load(&s16, &dst16, __ATOMIC_SEQ_CST)` on a 16-byte struct (proving width refusal rather than `_n` scalar-type rejection) or invalid memory-order constant -> explicit refusal (`CXM-atomic-unsupported-size` / invalid memorder).
- **User-visible change**: Portable C codebases (crypto, compression, allocators, lock-free data structures) using standard GCC/Clang builtins, `__has_builtin`, and `__atomic_*`/`__sync_*` compile natively across all six targets with predictable semantics.

### A4. Actionable Diagnostics for Unsupported Inline Assembly

- **Target version**: `v0.5.128`
- **Owner**: Compiler Frontend Lead (assigned by `agy-pm`; verified by `ompcdx2`)
- **Scope**:
  - Any `asm` / `__asm` / `__asm__` statement other than the A2 empty memory barrier is rejected with a clear diagnostic naming the unsupported form and suggesting the `cx` replacement (e.g., `rdtsc` -> `__builtin_readcyclecounter()` / `__builtin_ia32_rdtsc()`, `bswap` -> `__builtin_bswap*`, `lock`/`mfence` -> `__atomic_*`, empty barrier -> `__asm__ volatile("" ::: "memory")`).
- **6-target acceptance cases (product gate, blocking)**:
  - **Positive** (all 6 targets): Each rejected pattern (`rdtsc`, `bswap`, `mfence`, arbitrary `"nop"`) exits non-zero and prints both the refusal reason and the suggested builtin.
  - **Negative control**: Ensure A1 declaration labels and A2 memory barriers are NOT caught by A4.
- **User-visible change**: Developers porting C libraries immediately see why inline assembly is rejected and which `cx` builtin replaces it.

---

## 3. Track B: Performance Intrinsics (Aligned with Track L / L0b)

- **Target version**: `v0.5.128` (`memcpy`/`memset`/`memcmp`) & `v0.5.129` (`SHA-256`)
- **Owner**: Tape Lowerer & Performance Lead (assigned by `agy-pm`; verified by `ompcdx2`)
- **Design & dispatch rules**:
  - Hot-spot acceleration for `cx-pkgs` and `std/` is implemented as **Tape lowerer intrinsics** (never user-facing inline assembly).
  - **Runtime CPU dispatch only**: Any optional ISA extension (AVX2, SHA-NI, ARMv8 SHA/NEON) **must** be detected at runtime and dispatched inside the intrinsic — never specialized to the build host's CPU at compile time — so CXTB cache keys and byte-identical `G2==G3` self-host reproducibility remain intact.
  - **Call-path scope**:
    - Under `--via-tape` (the Tape backend): calls to `memcpy`, `memset`, `memcmp`, `__builtin_memcpy/memset/memcmp`, and `std`/`cx-pkgs` SHA-256 block compression lower directly to the Tape lowerer intrinsics.
    - Under the default (non-Tape) backend: calls continue to use the existing `std`/libc implementation unless explicitly wired in a follow-up item; release notes and receipts state clearly which backend path is measured.
- **Byte-for-byte C-twin differential verification**:
  - For **`memcpy` / `memset` / `memcmp`**: Differential harness comparing the Tape intrinsic against the portable C twin across all lengths `0..256`, powers of two +/- `1..15` up to `65536`, all source/destination alignments `0..63`, and guard-byte canary checks before and after destination buffers (zero out-of-bounds writes, byte-identical output and return value).
  - For **`SHA-256`**: Differential harness against the C twin on NIST FIPS 180-4 short/long/Monte-Carlo vectors plus every byte length `0..1024` and random multi-block inputs up to `1 MiB`; require 32-byte digest identity on all 6 targets.
- **Benchmark acceptance targets (recorded against BOTH v0.5.127 `cx` and host system libc)**:
  - **`memcpy` / `memset` / `memcmp`** (64 KiB buffer, Linux x86_64 & arm64): reach within **>= 70%** of host system libc (`glibc`/`musl`) throughput, and record the exact ratio against both v0.5.127 `cx` and host libc in the release receipt.
  - **`SHA-256`** (1 MiB input; v0.5.126 baseline receipt = **187 MB/s**): reach **>= 350 MB/s** on scalar/vector baseline and **>= 800 MB/s** when runtime-dispatched SHA-NI / ARMv8 SHA is present, recording both v0.5.127 `cx` and host OpenSSL/system reference numbers in the receipt.
  - Must not regress `facts/tape-build-ratchet.tsv` or `facts/tape-bench-ratchet.tsv`.
- **6-target acceptance cases**:
  - **Positive**: C-twin byte-for-byte differential suite passes 100% on all 6 targets; bench targets met on Linux x86_64/arm64.
  - **Negative control**: Inject a 1-byte mutation in the intrinsic or canary buffer -> differential harness must fail non-zero.
- **User-visible change**: Programs running on the Tape backend (`--via-tape`) get native-speed memory and SHA-256 primitives automatically without writing target-specific assembly, while preserving byte-identical builds across machines.

### 3.1 Short copies of a constant length (x86_64, planned for v0.5.167)

**Today.** `src/cx_lower_x64.cx` makes `rep movsb` of every `.memcpy`, whatever its length. Measured on 2027-01-01 on a Skylake Xeon
with v0.5.165: `memcpy(b, a, 8)` takes 13 ns, and about 33 ns when the target lies 8 or 16 bytes behind the source, as two
locals often do. Eight releases from v0.5.115 to v0.5.165 take 12 to 16 ns in the first case, so it is no regression. A program
that turns a double into 64 bits with `memcpy`, the way C prescribes, pays this each time: in the JavaScript engine of
`cxbun` a plain loop became twice as fast when only that was written in another way.

**Change.** When the length is a constant from 0 to 64, the lowering writes plain loads and stores. A length known only at run time and
a longer constant stay as they are. The same for `.memset` only if a measurement shows a gain.

**Kept as it is.**

- The result of the call is the target, and both arguments are evaluated once, also for length 0.
- `__cx_move_forward`, with which the runtime builds `memmove`, relies on a copy from low to high addresses. It keeps `rep movsb`, or the
  short form loads everything before it stores anything.
- No instruction beyond SSE2, and the same code on every build host.

**Done when.**

| What | Measure |
|---|---|
| Speed | `memcpy` of 8 constant bytes takes at most 2 ns on the host of the measurement above, in both positions |
| Result | Every length from 0 to 65, every alignment from 0 to 15 of source and target, with guard bytes before and behind: equal to a copy byte by byte, on all targets with x86_64 |
| `memmove` | Its overlap cases pass in both directions |
| Cost | The instructions of the fixed sources and the size of `cx.com` do not grow; the self-build is measured before and after |
| A check that can fail | One mutant in the short form (a length off by one) is killed by the case above |

arm64 copies in blocks and has not been measured for short lengths; the first step there is the same measurement.

### 3.2 Fewer instructions for each operation (planned for v0.5.168, first step of "faster code from Tape")

**Today.** The code from Tape uses many instructions for a small amount of work. Three inner loops of multi-word multiplication show it.
Measured on 2027-01-01 and 2027-01-02 on a Skylake Xeon with the commit 00fc1387 of v0.5.166; v0.5.165 takes the same time:

| Loop | ns per step | Instructions per step | ns per instruction |
|---|---|---|---|
| carry kept per word | 4.4 | 46 | 0.09 |
| column of products | 3.4 to 3.8 | 36 | 0.10 |
| column, four products a step | 2.1 | 26 | 0.08 |

The time follows the number of instructions. A first guess, that the time goes into locals kept in memory, was tested with a prototype
and is wrong: with the carry and the index in registers the first loop has 52 instructions and takes 4.7 ns, and the compiler built that
way executes 3.2 % more instructions and takes 3.2 % longer to build itself. A register that is first copied to another one saves nothing.

**Change.** One shape at a time, in the lowering or in the text before it, each as a commit of its own:

1. Constants that are put into a register and never read.
2. An operand read from the frame or from a register by the operation itself, without a copy to `rcx` first.
3. An index times 1, 2, 4 or 8 in the address of the load or store. A sign extension that repeats an earlier one goes as well.
4. A value kept over the right side of an operation in one register, without two copies.
5. A comparison that only steers a jump, without the value 0 or 1.

After these, locals of an innermost loop in registers are tried again; the prototype is kept for that. arm64 is counted in the same way
and may need another order.

**State on 2027-01-02.** The five steps are written and wait for v0.5.168. The self build executes 4 % fewer instructions. The three loops take 33, 28 and
19 instructions a step; that is not yet the 25, 20 and 15 of the table below, so the item stays open. Loop registers on top of the five steps were tried:
45, 38 and 20 instructions, and 3.2 % more for the self build. The copies between registers, the cut to 32 bits and the temporary slots are still there. Before
another try, an operation and a comparison have to use a resident register directly, and the lowering has to know which value is still needed and how wide it is.

**Done when.**

| What | Measure |
|---|---|
| Each step | The instructions of the fixed sources (`tools/check-tape-d6.cx`) go down, for the compiler that is built with the step; a step that does not show this is left out |
| All steps | The three loops take at most 25, 20 and 15 instructions a step; the time of the self build is given before and after |
| Goal with loop registers | 1.5, 1.2 and 0.8 ns for the three loops on the same host |
| Result | The same output as without the change for the test set and for generated expressions and loops, on all six targets. Flags are read only where they are still valid |
| A check that can fail | At least one mutant for each step is killed |

### 3.3 High half of a 64-bit product: `__umulh` (planned for v0.5.168)

**Today.** There is no way to get the upper 64 bits of a 64 by 64 bit product in one step: `unsigned __int128` and inline assembly with a
template are refused. Public-key code falls back to words of 28 or 32 bits and does four to five times as many steps.

**Change.** The builtin `unsigned long long __umulh(unsigned long long, unsigned long long)`, a name that code for Windows already uses on
both processors: `mul` on x86_64, `umulh` on arm64. The lower half is the ordinary product. It is found by `__has_builtin`.

**Done when.** All pairs of the edge values 0, 1, 2^32-1, 2^32, 2^63, 2^64-1 and 100,000 generated pairs equal a version made of four 32-bit
products, on all six targets, also with constant arguments; a mutant that uses the signed instruction is killed.

The type `unsigned __int128` itself has no version. It touches the calling convention of every target; it is taken up when a program needs
it for more than the high half of a product.

---

## 4. Track C: Out of Plan (Reopened Only by Chairman Decision)

The following are **not planned** and will only be reopened by explicit Chairman decision:

1. **Full GCC extended inline assembly** (arbitrary instruction templates, operand constraint solver, register-allocator clobber negotiation):
   - Requires maintaining a full textual assembler parser and constraint solver per architecture, directly conflicting with `cx`'s small single-APE binary and zero-silent-wrong-value goal (`prd.md:17`).
2. **External or built-in `.s` / `.S` text assembler**:
   - Breaks single-language `.cx` source purity and introduces target-specific dialect drift (AT&T vs Intel, GAS vs Apple `as` vs MASM).
3. **`-S` (emit assembly)**. (`-c` stood here until 2027-01-02; it comes with Tape in the object file, `plans/cc-compat.md`.)
   - Conflicts with `cx`'s single-file APE compilation model, module visibility boundaries (`#pragma cx use`), and byte-identical `G2==G3` self-host reproducibility.

---

## 5. Track D: Single-Source-of-Truth Fact Table & Conformance Gate

- **Target version**: `v0.5.128` (lands alongside A1/A2)
- **Owner**: Tooling & Conformance Lead (assigned by `agy-pm`; verified by `ompcdx2`)
- **Single source of truth (`facts/builtins-support.tsv`)**:
  - Schema: `name\tcategory\tspec_ref\tlnx_x86_64\tlnx_arm64\tosx_x86_64\tosx_arm64\twin_x86_64\twin_arm64\tmin_version`
  - Allowed cell values: `supported`, `refused`, `planned`.
  - **Single consumer contract**: `__has_builtin`, PRD/docs summary tables, the GNU-extension conformance runner, and `tools/cx-lint.cx` all read directly from `facts/builtins-support.tsv`. No hand-copied support matrices in docs or ad-hoc special cases in codegen.
- **Two-tier gating (preserving Chairman's non-blocking conformance rule)**:
  1. **Product gate (blocking)**: Each item's own regression tests (A1..A4, Track B differential harness, and `facts/builtins-support.tsv` schema/sync check) live in the regular product test suite and **block** push/release on all six targets.
  2. **GNU extension conformance suite (non-blocking)**: Added under `tests/conform/` covering broader third-party GNU extension compatibility; remains **non-blocking** for release (distinct from the existing `c99-conform` and `tape-conform` gates in `facts/prepush-gates.tsv:33,113`, which remain blocking).
- **6-target acceptance cases**:
  - **Positive**: `facts/builtins-support.tsv` validates cleanly; product regression tests pass on all 6 targets; GNU conformance suite runs and reports counts with denominators (`ran == expected`).
  - **Negative control**: Changing a `supported` cell to `refused` (or adding an unregistered builtin) causes the fact-table check to fail non-zero.
- **User-visible change**: Users and agents can query one authoritative table (`facts/builtins-support.tsv`) — and use `__has_builtin` in code — to know the exact builtin/intrinsic support status on every target.
