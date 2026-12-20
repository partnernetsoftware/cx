# Design: Darwin `#pragma cx import "libSystem" <sym>` (`v0.5.143` P0)

Status: Approved by `2:cc` (ready for implementation once `v0.5.143` branches; no repo edits yet).
Scope: Mach-O targets (`osx/x86_64`, `osx/arm64`) across **all three code paths** — default x86_64 (`src/cx_codegen_x86_64.cx`), default arm64 (`src/cx_codegen_arm64.cx`), and Tape (`src/cx_tape_front.cx`, `src/cx_lower_x64.cx`, `src/cx_lower_a64.cx`), sharing Mach-O emission (`src/cx_macho.cx`).
Default-backend review owner: `2:ompccwjcgm`.

---

## 1. Motivation

Today, Darwin `libSystem` bindings are duplicated across three separate hand-maintained allowlists:
1. Tape front-end: `fe_darwin_calls[]` in `src/cx_tape_front.cx` (110 entries + 7 internal `.d.` calls).
2. Default x86_64 backend: `src/cx_codegen_x86_64.cx` (syscall/libSystem dispatch + Mach-O import table).
3. Default arm64 backend: `src/cx_codegen_arm64.cx` (syscall/libSystem dispatch + Mach-O import table).

Every new POSIX/Darwin operation needed by `cx-pkgs` (`std/sys`, `pkgs/sqlite`, `pkgs/vm`, etc.) requires touching up to three compiler files and rebuilding `cx`. Replacing ad-hoc allowlist growth with a declarative `#pragma cx import "libSystem" <sym>` + ordinary C prototype lets `std/` and user code declare any integer/pointer `libSystem` symbol directly while keeping the compiler small, auditable, and target-safe.

---

## 2. Syntax & Semantics

### 2.1 Directive Form

```c
#pragma cx import "libSystem" <c_name>
#pragma cx import "libSystem" <c_name> "<macho_sym>"
#pragma cx import "libSystem" <c_name> x86_64="<x64_sym>"
#pragma cx import "libSystem" <c_name> arm64="<a64_sym>"
#pragma cx import "libSystem" <c_name> x86_64="<x64_sym>" arm64="<a64_sym>"
```

- `<c_name>`: valid C identifier used in the companion prototype and at call sites (e.g. `stat`, `open`, `sysctlbyname`, `kqueue`, `kevent`).
- Optional `"<macho_sym>"` or per-arch `x86_64="<x64_sym>"` / `arm64="<a64_sym>"`: exact Mach-O dynamic symbol name **without** the leading `_` (the Mach-O emitter prepends `_` literally — e.g. `__sigaction` binds `___sigaction`, overriding any built-in `FD_ALIAS`). Defaults to `<c_name>` when omitted. Compiler performs **no implicit suffixing**; validates symbol charset `[A-Za-z0-9_$]` and length `<= 128` (otherwise refuses). Per-arch qualifiers live inside the pragma itself because `.cx` module header pragmas cannot be wrapped in `#if`.
- **Companion prototype & module visibility**: Every imported `<c_name>` must have a matching ordinary C function prototype (file-scope or block-scope; conflicting prototypes are refused). Imported symbols are exempt from the `.cx` module rule "declares but does not define". Calling an imported symbol without a prototype is a compile-time error (`CXM-import-no-proto`).
- **Non-Darwin targets (inert declaration, error on call)**: Because `.cx` module header pragmas must be written unconditionally, `#pragma cx import "libSystem" ...` is accepted and kept **inert** on `lnx/*` and `win/*`. Calling a Darwin-imported symbol on a non-Darwin target is a hard compile error `CXM-import-target` (including the target name; never silently falls through to ELF/PE).

---

## 3. Seven Hard Contracts

### Contract 1: Library Allowlist (`"libSystem"` only)
- Only `"libSystem"` is accepted in `v0.5.143`.
- Any other library string (e.g. `"libc"`, `"/usr/lib/libSystem.B.dylib"`, `"libz"`, `""`) is refused at parse time with a named diagnostic:
  `cx: CXM-import-lib unsupported import library '<lib>' (only "libSystem" is allowed)`
- All accepted imports bind against `/usr/lib/libSystem.B.dylib` (existing single-dylib Mach-O `LC_LOAD_DYLIB` in `src/cx_macho.cx:489`).

### Contract 2: 0..6 Integer / Pointer Parameters & Return
- Fixed + variadic call-site arguments: `0 <= total_args <= 6`.
- Every parameter type and return type must be integer (`char`/`short`/`int`/`long`/`long long`, signed/unsigned, `_Bool`, `enum`), pointer, or `void` (return only).
- Floating-point (`float`/`double`/`long double`), struct/union by-value, >6 arguments, or callback-typed arguments are refused with a named diagnostic (`CXM-import-abi`).
- Small integer returns (`int`, `unsigned int`, `short`, `char`) are truncated/sign- or zero-extended per the declared prototype return type (matching `fe_trunc_r0` in Tape and normal ABI in default backends).

### Contract 3: `...` Follows Apple Variadic ABI
- Prototype may end with `, ...` (e.g., `int open(const char *path, int oflag, ...);`, `int fcntl(int fd, int cmd, ...);`, `int ioctl(int fd, unsigned long req, ...);`, `int openat(int fd, const char *path, int oflag, ...);`).
- **`osx/x86_64`**:
  - Fixed and anonymous integer/pointer arguments (up to 6 total) pass in `rdi, rsi, rdx, rcx, r8, r9`.
  - `AL = 0` (`xor eax, eax`) before `call [rip + disp32]` (0 vector registers).
  - 16-byte stack alignment preserved before `call`.
- **`osx/arm64` (Apple ABI — critical difference from AAPCS64)**:
  - Fixed arguments pass in `x0..x(nfixed-1)`.
  - **All anonymous (`...`) arguments pass on the stack at `[sp + 0]`, `[sp + 8]`, ...** (8-byte slots, 16-byte aligned frame), NOT in `x(nfixed)..x7`.
  - In `src/cx_lower_a64.cx`, generalize `a64_darwin_invoke` from the hardcoded 4-name check (`open`/`fcntl`/`ioctl`/`openat`) to a generic variadic-count encoding (e.g. `.d.v<nfixed>.<sym>` or metadata on the call op) so **any** declared variadic `libSystem` function spills its `nargs - nfixed` anonymous args onto `[sp]` automatically.
  - Default `osx/arm64` backend (`src/cx_codegen_arm64.cx`) applies the same rule for declared variadic imports.

### Contract 4: `errno` via `__error()`
- `libSystem` sets Apple's thread-local `errno`, readable via `int *__error(void)`.
- Declared imports do **not** synthesize `-errno` returns; they return the raw `libSystem` value (`-1`, `NULL`, `MAP_FAILED`, `EAI_*`, etc.), and callers read `errno` (which already lowers to `*__error()` on Darwin in all three backends).
- Taking or calling `__error()` itself is always available (both built-in and declarable).

### Contract 5: Lazy Import-Table Emission (Referenced Symbols Only)
- Declaring `#pragma cx import "libSystem" foo` registers `foo` in the compiler's symbol table **without** adding `foo` to the Mach-O GOT / bind / lazy-bind / symbol table.
- An import slot in `src/cx_macho.cx` is emitted **if and only if** a live call (or address-of, if allowed; in `.143` direct call is primary, address-of refused unless needed) actually references `foo` in the emitted code.
- Unused declarations in shared headers (`std/sys/*.cx`) add **0 bytes** to the output Mach-O binary.
- Duplicate identical `#pragma cx import "libSystem" foo` across multiple headers/modules are idempotent; conflicting Mach-O symbol names for the same `<c_name>` are refused (`CXM-import-conflict`).

### Contract 6: Resolution Precedence (`user > declared > built-in`)
1. **User definition** (`int foo(...) { ... }` in the translation unit or imported CX module) always wins.
2. **Declared import** (`#pragma cx import "libSystem" foo` + prototype) wins over any built-in allowlist entry of the same name (including honoring any explicit `"<macho_sym>"` override and declared variadic arity).
3. **Built-in allowlist** (`fe_darwin_calls[]` in Tape, legacy tables in default backends) is consulted only when neither a user definition nor a declared import exists.
   - Note: under `--check` (`heap_check`), Tape's checked allocator (`FPX_ALLOC`) still owns `malloc`/`calloc`/`realloc`/`free`/`strdup` unless explicitly bypassed via `__free`/`__realloc`.

### Contract 7: ~33-Op Family Oracle vs Apple `clang` & Freeze/Shrink Schedule
- **Family oracle (`tests/oracle/pT_darwin_import_family.c` or dedicated gate)**:
  Tests ~33 representative `libSystem` operations declared purely via `#pragma cx import "libSystem" ...` + prototypes, compiled and executed natively on both `osx/x86_64` and `osx/arm64` across **all three compilers** (Apple `clang` reference, `cx` default, `cx --via-tape`), asserting byte-identical stdout and `rc=0`:
  - **0-arg**: `getpid`, `getppid`, `getuid`, `geteuid`, `getgid`, `getegid`, `clock`, `__error` (8)
  - **1..2-arg file/fd/dir**: `close`, `dup`, `dup2`, `isatty`, `fsync`, `rmdir`, `unlink`, `chdir`, `access`, `chmod`, `mkdir`, `pipe`, `umask` (13)
  - **3..4-arg I/O & stat**: `read`, `write`, `lseek`, `ftruncate`, `poll`, `stat` (`$INODE64` on x64), `fstat` (`$INODE64` on x64), `readlink` (8)
  - **Variadic (`...`) — Apple arm64 stack-spill verification**: `open` (2-arg & 3-arg with `O_CREAT`), `fcntl` (2-arg & 3-arg `F_GETFL`/`F_SETFL`), `ioctl` (3-arg), `openat` (3-arg & 4-arg) (4)
  - **Total**: 33 operations covering 0..4 fixed args, variadic 2..4 args, `int`/`uint`/`long`/`void*`/`int*` returns, `errno` propagation (`ENOENT`/`EBADF`), and `$INODE64` explicit symbol binding.
- **Negative controls** (compile-time refusal, `rc=1`, no output binary):
  1. Non-`libSystem` library (`#pragma cx import "libz" crc32`) -> `CXM-import-lib`
  2. >6 args or `double` arg/return -> `CXM-import-abi`
  3. Missing prototype -> `CXM-import-no-proto`
  4. Unused `#pragma cx import "libSystem" nonexistent_sym_xyz` -> compiles & runs cleanly (proves Contract 5: lazy emission, not in Mach-O bind table!)
  5. User-defined function with same name as `#pragma cx import` -> calls user definition (proves Contract 6: `user > declared`).
  6. Declared import shadowing a built-in name (e.g. `read`) -> routes through declared import (proves Contract 6: `declared > built-in`).
  7. Mismatched prototype for an imported symbol or duplicate `#pragma cx import` -> hard compile-time refusal (`CXM-import-conflict` / `CXM-import-dup`).
  8. 6-target `#ifdef __APPLE__` co-compile test (passes on all 6 targets) + non-Darwin bare pragma refusal (`CXM-import-target` with target name).
- **Freeze / Shrink Schedule**:
  - **`v0.5.143`**: Freeze all three legacy built-in Darwin allowlists (no new entries added to `fe_darwin_calls[]` or default-backend Darwin tables; enforced by `cx-lint` or ratchet check). Ship `#pragma cx import "libSystem"` across all 3 backends + 33-op family oracle green on both Darwin arches.
  - **`v0.5.144`**: Migrate `cx-pkgs` `std/` Darwin bindings to `#pragma cx import "libSystem"` and shrink the legacy built-in tables.

---

## 4. Implementation Architecture (Per Component)

1. **Preprocessor (`src/cx_main.cx`)**:
   - Preserve `#pragma cx import ...` lines through preprocessing (same mechanism as `#pragma cx_pack_state` / `#pragma cx_tape_unit`), stripping them only on non-Darwin targets (or passing through for `CXM-import-target` check).
   - Validate syntax & library allowlist (`"libSystem"` only) early or in shared helper `cx_parse_import_pragma(...)`.
2. **Tape Front-End (`src/cx_tape_front.cx`)**:
   - Add a `FeImport` table on `Fe` (fixed cap with 2x headroom + over-cap refusal per `check-tool-caps.cx`, e.g. 512 entries): `{ c_name, macho_sym, nfixed, variadic, result_type, has_proto }`.
   - When parsing `#pragma cx import "libSystem" <c_name> ["<macho_sym>"]`, record entry; when parsing function prototype for `<c_name>`, validate 0..6 int/ptr params & return and populate `nfixed`, `variadic`, `result_type`, `has_proto = 1`.
   - At call site (after checking user-defined functions, before `fe_darwin_find_rt`): if `<c_name>` is in `FeImport`, emit args `r0..r(n-1)` and emit `call .d.<macho_sym>` (or `call .d.v<nfixed>.<macho_sym>` when `variadic && n > nfixed`).
3. **Tape Lowerers (`src/cx_lower_x64.cx`, `src/cx_lower_a64.cx`)**:
   - `src/cx_lower_x64.cx`: `.d.v<k>.<sym>` strips `v<k>.` prefix and uses existing `x64_darwin_call` (`AL = 0` already set for variadic calls!).
   - `src/cx_lower_a64.cx`: `.d.v<k>.<sym>` parses `nfixed = k` and spills `x(19+k)..x(19+nargs-1)` onto `[sp]` (16-byte aligned) before `blr x16`, then restores `sp`. Existing 4 hardcoded vararg names remain supported for legacy built-ins.
4. **Default Backends (`src/cx_codegen_x86_64.cx`, `src/cx_codegen_arm64.cx`) — for `2:ompccwjcgm` review**:
   - Parse `#pragma cx import "libSystem" ...` into a parallel `ImportEntry` table (requires `Legacy-Exempt` or `.143` design approval per AGENTS.md §6 legacy-freeze).
   - At call emission, consult `user > declared > built-in`; for declared imports, emit an indirect call through a lazily-registered Mach-O GOT/stub slot in `src/cx_macho.cx` (and on arm64, spill anonymous `...` args to `[sp]`).
   - Only emit Mach-O bind entries for slots actually referenced during codegen.

---

## 5. `2:cc` Rulings & `std` Author Amendments (Approved)

1. **Non-Darwin inert declaration, error on call**: `.cx` module header pragmas are written unconditionally, so `#pragma cx import "libSystem" ...` is accepted and inert on `lnx/*` and `win/*`; only **calling** an imported symbol on a non-Darwin target raises `CXM-import-target` (with target name). Add 6-target co-compile test (unconditional pragma, call guarded by `#ifdef __APPLE__`) + non-Darwin call refusal test.
2. **Per-arch Mach-O symbol in pragma**: Support `#pragma cx import "libSystem" <c_name> ["<sym>"] [x86_64="<x64_sym>"] [arm64="<a64_sym>"]` (no `#if` needed around module pragmas); no implicit compiler suffixing; validate charset `[A-Za-z0-9_$]` and length `<= 128`.
3. **Module rule exemption & prototype scope**: Imported symbols are exempt from the `.cx` module rule "declares but does not define"; both file-scope and block-scope prototypes are accepted; conflicting prototypes or duplicate pragmas are refused.
4. **Literal symbol binding**: Symbol names bind literally (prepend single `_` for Mach-O, e.g. `__sigaction` -> `___sigaction`), taking precedence over built-in `FD_ALIAS`.
5. **Legacy-Exempt**: Single row `darwin-declared-imports` in `facts/legacy-exempt.tsv` covering both default backends + Mach-O writer, `max_changed_lines = estimate + 25%`, `expires = v0.5.144`, `plans` path pointing to this design doc (committed under `plans/` when `.143` opens).
6. **Oracle additions**: Include declared-import shadowing a built-in (e.g. `read`) and refusal on mismatched prototype or duplicate `#pragma cx import`.
7. **Pre-release handoff**: Once T2 is green on the `.143` lane, hand the lane `cx.com` to the `backend-split` thread for native Mac `std` verification before releasing `v0.5.143`.

## Resolution Priority & Permanent Gate (`darwin-declared-binds`)

- **Priority contract (Contract #6, revised v0.5.144)**:
  - `#pragma cx import "libSystem" <sym>` is scoped per compilation unit.
  - Inside a declaring unit, calls to `<sym>` ALWAYS bind to `libSystem` via Mach-O `LC_DYLD_INFO_ONLY` (`__cx_dimp.<sym>`), even if another compilation unit defines a user function with the same name (preventing wrapper recursion).
  - Defining `<sym>` in the SAME compilation unit that also declares `#pragma cx import "libSystem" <sym>` is hard-refused with `CXM-import-defined-locally`.
  - Prototype compatibility across units is checked by ABI class only (arity, variadic flag, return width/FP class; typedef aliases such as `int` vs `pid_t` match); real ABI mismatches are hard-refused with `CXM-import-proto-mismatch` across all three front-ends.
  - On non-Darwin targets (`lnx/x86_64`, `lnx/arm64`, `win/*`), the pragma stays fully inert unless the symbol is otherwise unresolved.
- **Permanent gate**: `darwin-declared-binds` (`tools/check-darwin-declared-binds.cx`, registered in `facts/prepush-gates.tsv`):
  - Cross-compiles `tests/oracle/pT_darwin_import_family.c` across all 4 cells (`default`/`tape` x `x86_64`/`arm64`), parses `LC_DYLD_INFO_ONLY`, and asserts `DARWIN_DECLARED_BINDS n=33/33 backend=<..> arch=<..>` (and that unused declared symbols are not bound).
  - Negative control (`DARWIN_DECLARED_BINDS_NEG PASS shadowed_rejected=1`): verifies that a call without `#pragma cx import` is NOT bound and would be rejected if a declared import were shadowed by a built-in synthetic syscall.
