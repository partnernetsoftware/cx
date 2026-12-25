# cx 0.5.101 Release Notes (Draft)

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

## Summary

`cx 0.5.101` fixes the P0 Linux x86_64 built-in syscall `errno` propagation bug (`read`/`write`/`open`/`close`/`fcntl`/`waitpid`), restores `linux-arm64` and `windows-arm64` to blocking status in `cx-ape-matrix.yml` (5/6 blocking targets), expands ARM64 binary64 `<math.h>` and calling-convention coverage, and enforces count-parity and strict missing-source checks across all verification harnesses.

## Highlights (Wave 1A–1L)

- **P0 Fix — Linux x86_64 Syscall `errno` Propagation & `EINTR` Retry (`#173`)**:
  - Fixes Linux x86_64 built-in `read`, `write`, `open`, `close`, `fcntl`, and `waitpid` to translate raw negative kernel returns (`-4095..-1`) into `errno = -ret` and return `-1`, matching POSIX and `send`/`recv`.
  - Resolves the Known issue documented in `v0.5.98`, `v0.5.99`, and `v0.5.100` where `errno == EINTR` retry loops (`waitpid` interrupted by `SIGALRM`/`SIGCHLD` or blocking `read` interrupted by a signal) could exit prematurely or misreport `0`/EOF.
  - Verified by new `tests/conform/check-linux-io-errno.cx` (`EAGAIN`/`EINTR`/`EBADF`, `STD_IO_ERRNO waitpid_retries=2 exit=42`, `failed=0`) and `SYNTAX_MATRIX` `posix_fd_errno` (`97/97`).
- **CI Blocking Expansion, Bootstrap Pin & Native Windows Harnesses**:
  - Upgrades `build/bootstrap-pin.tsv` to `v0.5.100` (`906fc03996f3`) and enforces tested-binary SHA-256/`--version` identity assertions in CI (`#189`).
  - Restores `linux-arm64` and `windows-arm64` to blocking targets in `.github/workflows/cx-ape-matrix.yml` (5/6 blocking targets; confirmed 5/6 NATIVE GREEN on CI run `48660414794`) and adds verified Apple Silicon `macos-arm64` 48/48 conform baseline rows (`#192`, from native CI run `48668045241`; `libc-sigpipe-ign` deferred honestly to `v0.5.102`).
  - Expands ARM64 `printf`/`fprintf`/`snprintf` from `4 -> 12` arguments, fixes Windows `cx_runv_timeout` stack guard page (`#190`, `#191-r2`, `SYNTAX_MATRIX 99/99`) and Win64 IAT thunk 16-byte `RSP` alignment (`#196`), and enables native Windows `SYNTAX_MATRIX` (`#163`) and `DIFF_ORACLE` (`#169`, `#171`, `#185` explicit 11-row `tests/win-skip-baseline.tsv` ratchet). `varargs_user_valist_8` is `SAME` on x86_64 (`linux-x86_64`, `windows-x86_64`) and honestly `COMPILE_REFUSE` on ARM64 (tracked for `v0.5.102`).
- **Harness Caps, Count-Parity & Strict Corpus Enforcement (`#148`, `#160`)**:
  - Bumps `tools/check-diff-oracle.cx` `MAXC` (`128 -> 512`) and `tools/check-syntax-matrix.cx` `MAX_CASES` (`96 -> 256`).
  - Adds `*_PARITY` accounting checks across `check-diff-oracle.cx`, `check-syntax-matrix.cx`, `check-tcc-oracle.cx`, and `check-real-corpus.cx`.
  - Makes `tools/check-real-corpus.cx` fail immediately (`rc=2`) on any missing source file (`expected=28 ran=N`, zero silent skips; verified with wrong-`cx_root` mutation check).
- **ARM64 Codegen & `<math.h>` Expansion**:
  - ARM64 `>12` stack-argument calling convention support up to 24 arguments (`#150`, verified up to 20 args on `lnx/arm64`).
  - Full ARM64 binary64 `<math.h>` suite: hardware `fabs`/`fsqrt`/`frintm`/`frintp` (`#158`), `sin`/`cos` (`#161`), `fmod`/`exp`/`log`/`atan2` (`#164`), `pow`/`tan`/`atan`/`ldexp` (`#168`), and `asin`/`acos`/`frexp`/`round` (`#170`).
  - ARM64 `opendir`/`readdir`/`closedir`/`qsort` support (`#171`, enabling `win/arm64` `tools/check-diff-oracle.cx` PE build) and unified ARM64 BSS/global storage for `static`-local variables/arrays and `extern` globals (`#199`, verified 8/8 under `qemu-aarch64-static`; awaiting native `linux-arm64`/`macos-arm64`/`windows-arm64` CI logs).
- **C99/C11 Frontend, Headers & Standard Library**:
  - C99 `_Bool` normalization and `_Generic(_Bool)` selection (`#156`).
  - LP64 `<inttypes.h>` format macros & types (`#162`, `pT_lp64_inttypes.c SAME`).
  - `_Generic(x++, ...)` postfix controlling expressions and `#if __has_include(<stdio.h>)` built-in header detection (`#151`).
  - Attribute position handling (`#144` -> `82_attribs_position.c SAME`).
  - C99 recursive brace elision, anonymous structs, function-pointer relocations, and subscript-call (`#165`, `DIFF_ORACLE 136==136`).
  - C99 `printf`/`snprintf` formatting fixes (`#184`, `pT_c99_format_truncation.c SAME`): `%p` hex pointer formatting, `%.0d` zero suppression, and `>4095B` output without silent truncation (resolving the `v0.5.98`/`v0.5.99`/`v0.5.100` Known issue).
  - `vendor/std` pipe sync (`#166`) and Darwin `x86_64`/`arm64` carry-flag `errno` propagation (`#178`, `#182`).

## Verification Scoreboard (Wave 2G `1fa3e72378a1`, Run `48677541717` — 6/6 NATIVE GREEN)

- **Self-host fixed point (`gen0=v0.5.100`, `g2 == g3`)**: `PASS` (`2015549 bytes`, `19b297333d3bb7749dd6806917aafe45c5e1407cc1333fbba777f027d01f9b48`)
- **Cross-gen 6-target (`G2 == G3`)**: `6/6 identical` (`wall_ms=6677`)
- **DIFF_ORACLE**: `138/0/0` (`DIFF_ORACLE_PARITY accounted=138 dir_files=138`, `MAXC 128 -> 512`, incl. `pT_fflush_errno.c` & `pT_c99_format_truncation.c SAME`)
- **SYNTAX_MATRIX (Wave 2G `48677541717` 6/6 NATIVE GREEN, `MAX_CASES 96 -> 256`, `SYNTAX_REFUSE_RATCHET` 0 unexpected / 0 stale)**:
  - `linux-x86_64` (`149619484350`): `104/104 same, 0 refused, 0 skipped` (`CONFORM 48/48`, `T1-T4` + `static_flexible_tail` 5/5 `SAME`)
  - `linux-arm64` (`149619483998`): `56/103 same, 47 refused (listed in tests/syntax-refuse-baseline.tsv), 0 skipped` (`CONFORM 48/48`, `T1-T4` 4/4 `SAME`)
  - `macos-x86_64` (`149619484511`): `95/103 same, 8 refused (listed in tests/syntax-refuse-baseline.tsv), 0 skipped` (`CONFORM 48/48`, `DARWIN_FORK_PIPE PASS`, `T1-T4` 4/4 `SAME`)
  - `macos-arm64` (`149619484565`): `56/103 same, 47 refused (listed in tests/syntax-refuse-baseline.tsv), 0 skipped` (`CONFORM 48/48`, `DARWIN_FORK_PIPE PASS`, `T1-T4` 4/4 `SAME`)
  - `windows-x86_64` (`149619484496`): `83/103 same, 19 refused (listed in tests/syntax-refuse-baseline.tsv), 1 skipped` (`WINDOWS_CONFORM 5/5`, `T1-T4` 4/4 `SAME`; 19 refused breakdown, tracked for `v0.5.102` Batch 1: 11 bitfield/`#pragma pack`, 6 float-return ABI, 1 UCRT variadic fnptr, 1 ELF ctor/dtor priorities)
  - `windows-arm64` (`149619484504`): `56/103 same, 46 refused (listed in tests/syntax-refuse-baseline.tsv), 1 skipped` (`WINDOWS_CONFORM 5/5`, `T1-T4` 4/4 `SAME`)
- **TCC_ORACLE (137 total)**: `103/137 SAME` (`compile_refuse=18 runtime_diff=1 skipped=15`, `TCC_ORACLE_PARITY accounted=137 dir_files=137`)
- **REAL_CORPUS (incl. 11 safe `bbt-zgrid` checks)**: `28/28 PASS` (`expected=28 ran=28`, strict missing-source `rc=2` verified)
- **GATE12_EXACT**: `56/56 PASS`
- **CONFORM & Native 4/4 Unix Proofs**: `PASS` on all 4 Unix targets — `linux-x86_64` (`STD_IO_ERRNO waitpid_retries=2 exit=42`, `failed=0`), `linux-arm64` (run `48668043508` job `149586369131`: `CONFORM 48/48` + `STD_IO_ERRNO PASS waitpid_eintr=1 exit=37`), `macos-x86_64` (run `48668043508` job `149586369326`: `CONFORM 48/48` + `tests/x64-darwin-errno.c` exited `0`, `#182`), and `macos-arm64` (run `48669198461` job `149590379807`: FIRST EVER `CONFORM 48/48` + `LP64_DATA_MODEL_PROBE PASS` + `tests/arm-darwin-errno.c` exited `0`, `#178`)
- **bare-archive `STD_LOCK`**: `PASS (rows=130)`

## Platform Status

<!-- PLATFORM_STATUS_BEGIN -->
<!-- AUTO-GENERATED BY tools/gen-platform-notes.cx IN cx-ape-matrix.yml PROMOTE -->
(Placeholder: populated automatically from live CI run job results before publishing.)
<!-- PLATFORM_STATUS_END -->

### Windows `WIN_DIFF_ORACLE_OBSERVE` (Non-blocking in `v0.5.101`; blocking with ratchet in `v0.5.102`)

- `windows-x86_64`: `same=76 diff=15 refused=33 ref_error=4 skipped=10` (`DIFF_ORACLE_PARITY accounted=138 dir_files=138 skipped=10`)
- `windows-arm64`: `same=45 diff=15 refused=64 ref_error=4 skipped=10` (`DIFF_ORACLE_PARITY accounted=138 dir_files=138 skipped=10`)

## Known issues fixed in v0.5.101

| # | Public Known issue (v0.5.98 / v0.5.99 / v0.5.100) | Fixed in v0.5.101 | Verification gate |
|---|---|---|---|
| 1 | `static` local variables persistence (`v0.5.98`: all forms including scalars/uninitialized arrays; `v0.5.99`/`v0.5.100`: initialized `static` local arrays/structs allocated on stack, re-initialized per call, returning dangling pointers) | Unified BSS/data lowering for `static` local scalars, arrays, and structs across all 6 targets (`#199`, `#202`, `#207`) | `DIFF_ORACLE 138/0/0` + `SYNTAX_MATRIX 104/104` (`struct_local_static`, `qual_local_static_scalar`, `fnptr-conditional`, 5 new static-local cases) + T1-T4 static-local probes across all 6 targets |
| 2 | Linux x86_64/ARM64 and Darwin x86_64/ARM64 built-in syscall `errno` propagation and `EINTR` `waitpid` retry (`read`/`write`/`open`/`close`/`fcntl`/`waitpid` returned raw `-errno` or missed carry-flag `errno`) | Translate Linux `-4095..-1` and Darwin carry-flag returns into `errno` + return `-1` (`#173`, `#177`, `#178`, `#182`, `#187`) | Native 4/4 Unix CI: `linux-x86_64` `STD_IO_ERRNO waitpid_retries=2 exit=42`, `linux-arm64` job `149586369131` (`waitpid_eintr=1 exit=37`), `macos-x86_64` job `149586369326`, `macos-arm64` job `149590379807` |
| 3 | Linux x86_64 `printf`/`snprintf` formatting defects (`%p` empty output, `%.0d` on `0` printing `"0"`, `>4095B` output silently truncated at 4095B) | Fixed `%p` hex pointer output, `%.0d` zero suppression, and unbounded `>4095B` `printf` emission (`#184`) | `DIFF_ORACLE 138/0/0` (`pT_c99_format_truncation.c SAME`) + Step-4 4500B `printf` probe |
| 4 | ARM64 `printf`/`fprintf`/`snprintf` 4-argument cap (dropped arguments beyond the 4th) | Expanded ARM64 variadic `printf`/`fprintf`/`snprintf` support from 4 to 12 arguments (`#190`, `#191-r2`) | `SYNTAX_MATRIX 99/99` (`varargs12` cases; note `varargs_user_valist_8` remains `SAME` on x86_64 and honest `COMPILE_REFUSE` on ARM64, tracked for `v0.5.102`) |
| 5 | ARM64 `extern` global and `static` local silent wrong values (`arr_global_extern`, `qual_global_extern_const`, `qual_local_static_scalar`, `struct_local_static`) | Unified ARM64 BSS/global symbol lowering and addressing (`#199`, `#202`) + strict-shrink `tests/syntax-refuse-baseline.tsv` (`#201`, 176 -> 167 rows) | `qemu-aarch64-static` 8/8 PASS on all 4 cases + T1-T4; awaiting native `linux-arm64`/`macos-arm64`/`windows-arm64` CI |
| 6 | Windows `O_APPEND` truncation, Win64 IAT thunk `RSP` 16-byte misalignment (`0xC0000005`), missing `opendir` (`errno=0`), and `CreateProcessA` timeout / stack guard page | Fixed Windows `O_APPEND` (`#186`), Win64 IAT `and $-16,%rsp` (`#196`), `FindFirstFileA`/`FindNextFileA`/`FindClose` `opendir` (`#203`), and `CreateProcessA` `cx_runv_timeout` heap buffer (`#181`, `#190`) | `windows-x86_64` job `149613500204` (`WIN_SYNTAX_MATRIX PASS 83/103`, `WINDOWS_CONFORM 5/5`) & `windows-arm64` job `149613499775` (`WIN_SYNTAX_MATRIX PASS 56/103`, `WINDOWS_CONFORM 5/5`) + `objdump -p` `KERNEL32.dll` imports (`#203`) |
| 7 | macOS (`osx/x86_64` and `osx/arm64`) built-in `fork()`/`pipe()` XNU dual-register return ABI (`fork()` missed `rdx`/`x1` child zeroing; `pipe()` missed storing `eax+edx`/`w0+w1` into `fd[2]`) | Fixed XNU `fork()` `rdx`/`x1` child-return check and `pipe()` `fd[2]` store across `osx/x86_64` and `osx/arm64` in `v0.5.101` (`#220-r2`) | VERIFIED NATIVELY via `tests/darwin-fork-pipe.c` (`DARWIN_FORK_PIPE PASS`) on both `macos-x86_64` (`149619484511`) and `macos-arm64` (`149619484565`) in run `48677541717` |

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- **Data model**: `cx` uses the LP64 data model on all targets, including Windows (`long` is 64-bit, unlike MSVC).
- **Linux x86_64 built-in size-class allocator**: single-threaded only; `malloc` and `free` are not thread-safe.
- **`137_funcall_struct_args.c`**: stdout is byte-identical to `cc`; `cx` exits `0` per C99/C11 `main()` implicit `return 0` (system `cc` in C89 mode returns `26`).
- **Non-`linux-x86_64` `DIFF_ORACLE` wrong values (Category (c), tracked for `v0.5.102`; all pass on `linux-x86_64 138/0/0`; remaining Windows diffs — 10 on `win/x86_64`, 9 on `win/arm64` incl. `p12_fmt_zu.c` — are LP64 vs MinGW LLP64 `long=4`)**:
  - `win/x86_64` (5): `p08_lenmods.c`, `p12_fmt_zu.c`, `pC_enum_sizeof.c`, `pF_decimal_exact.c`, `pF_printf_many_args.c`.
  - `windows-arm64 only` (0): none (`p12_fmt_zu.c` on `win/arm64` is pure LP64 `sizeof(long)==8` vs MinGW LLP64 `4`).
  - `arm64 (all OS)` (6, reproduced identically on `lnx/arm64` under `qemu-aarch64-static`): `pF_decimal_exact.c`, `pF_printf_many_args.c`, `p07_stackargs_int.c`, `pC_char_array_load.c`, `pC_string_field.c`, `pSwitch_default_order.c`.
- ARM64 (all OS) silent wrong-value diff on `pT_u32_arithmetic.c` (C99 usual arithmetic conversion `uint32_t` op `signed long` -> unsigned prints unmasked 64-bit values; x86_64 unaffected); fixed in v0.5.102.
- macOS x86_64 (`osx/x86_64`) built-in `opendir()`/`readdir()` emitted Linux `O_DIRECTORY=0x10000` and Linux dirent offsets instead of Darwin INODE64 `getdirentries64` (`osx/arm64` unaffected); fixed in v0.5.102.
- x86_64 prefix/postfix `++`/`--` on `float`/`double` variables falls through to integer add/sub (e.g. `r19_double_update.c` prints `5 15` vs `cc` `6 15`); fixed in v0.5.103 (`#278`).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- `lnx/arm64`, default back end and `--via-tape`: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135` (`--via-tape`: `v0.5.116`). See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
