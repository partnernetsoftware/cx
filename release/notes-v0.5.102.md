# cx v0.5.102

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

Released: 2026-12-11
Bootstrap compiler: `cx v0.5.101` (`cx.com` SHA256 `3a0843124e43f3c313252c4d5325d1f62b980f25e6bbbc7bc5813ff8dfeddd52`)

## Highlights

- **All 6 targets syntax-matrix refusal baseline reduced from 156 -> 5 rows total** (`lnx/x86_64=0`, `osx/x86_64=1`, `win/x86_64=1`, `lnx/arm64=1`, `osx/arm64=1`, `win/arm64=1` — only `ret_f80_direct_return` remains outside `lnx/x86_64`):
  - Windows & macOS x86_64: bitfields, `f64` `printf` slots, `__attribute__((constructor/destructor))`, indirect call `r10d` fix (`fprintf_through_pointer`), Darwin `_Exit`, Darwin `INODE64` `opendir()`/`readdir()`, Darwin `mkstemp` `O_CREAT|O_EXCL`, `osx/x86_64` `SYS_exit` byte-scanner fix, and `stdout_buffered` exit flush.
  - ARM64 (Linux, macOS, Windows): unified bitfields, `#pragma pack`/layout, anonymous members & designated initializers, `intmax_t`/`ptrdiff_t`/`uintmax_t`, `lit_const_global`, `signal` + `FILE` stream (`libc-sigpipe-ign` PASS), `putchar`/`isatty`/`perror`, Unix `opendir`/`qsort`, and Linux ARM64 POSIX syscalls (`mmap`/`mprotect`/`munmap`/`poll`/`pipe2`, `getcwd` `EINVAL`).
- **6/6 blocking `DIFF_ORACLE` with 1-to-1 ratchets (`ORACLE_REFUSE_RATCHET`, `ORACLE_DIFF_RATCHET`, `OSX_SKIP_RATCHET`, `WIN_SKIP_RATCHET`)**:
  - `DIFF_ORACLE 142/0/0` on `linux-x86_64` (including rescued `p30_struct_assign24.c` & `p31_flt_lt.c`, `pT_stdio_mixed_stream.c`, and 77-syscall Linux POSIX `errno` sweep).
  - Fixed all 6 ARM64 (all OS) silent wrong-value oracle diffs (`p07_stackargs_int.c`, `pC_char_array_load.c`, `pC_string_field.c`, `pSwitch_default_order.c`, `pF_decimal_exact.c`, `pF_printf_many_args.c`) plus `pT_u32_arithmetic.c`, `pF_double_call_compare.c`, and `pT_fprintf_function_pointer.c` -> **0 real ARM64 diffs**.
  - Fixed Windows x86_64 UCRT stdio ordering & exact decimal `strtod`, plus ref-cc cold-start warm-up.
- **Safety & TCC corpus**:
  - `static` local subobject address (`&static_local[i]`) fixed without regressing automatic stack-escape `CXM-E290`.
  - Binding-level provenance proof for `46_grep.c` -> `TCC_ORACLE 104/137` (`runtime_diff=1`, all 13 global narrow-pointer refusal probes intact).
- **In-repo shared verification infrastructure**:
  - Parallel `tools/prepush-gates.cx` (CI/local shared 16-gate table in `facts/prepush-gates.tsv`), `tools/check-tool-caps.cx` (`TOOL_CAPS` 13 rows), `tools/check-workspace.cx`, and `AGENTS.md` / `prd.md`.

## Native 6-Target Verification (`cx-behav-gate.yml` run `48694443893`, Wave 1Z `6946d9c17b03`)

- **linux-x86_64** (job `149677881768`, `success`): `SYNTAX_MATRIX` 106 same / 0 refuse / 2 expected_refuse / 0 skipped (108 total), `DIFF_ORACLE` 142/0/0, `CONFORM` 48/48, `REAL_CORPUS` 28/28, `TCC_ORACLE` 104/137 (`runtime_diff=1`), `GATE12_EXACT` 56/56, `CROSS_GEN_6TARGET` 6/6, `TOOL_CAPS` 13/13.
- **linux-arm64** (job `149677881691`, `success`): `SYNTAX_MATRIX` 104 same / 1 refuse / 0 skipped (105 total), `DIFF_ORACLE` 101 same / 0 diff / 41 refuse, `CONFORM` 49/49.
- **macos-x86_64** (job `149677881717`, `success`): `SYNTAX_MATRIX` 104 same / 1 refuse / 2 expected_refuse / 0 skipped (107 total), `DIFF_ORACLE` 124 same / 6 diff / 10 refuse / 2 skip, `CONFORM` 48/48, `DARWIN_X64_DIRENT` 142, `DARWIN_FORK_PIPE` PASS.
- **macos-arm64** (job `149677881758`, `success`): `SYNTAX_MATRIX` 104 same / 1 refuse / 0 skipped (105 total), `DIFF_ORACLE` 97 same / 2 diff / 41 refuse / 2 skip, `CONFORM` 49/49, `DARWIN_FORK_PIPE` PASS.
- **windows-x86_64** (job `149677881398`, `success`): `SYNTAX_MATRIX` 103 same / 1 refuse / 2 expected_refuse / 1 skipped (107 total), `DIFF_ORACLE` 101 same / 16 diff / 10 refuse / 11 skip, `WIN_CONFORM` 5/5.
- **windows-arm64** (job `149677881755`, `success`): `SYNTAX_MATRIX` 103 same / 1 refuse / 1 skipped (105 total), `WIN_CONFORM` 5/5.

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- **Data model**: `cx` uses the LP64 data model on all targets, including Windows (`long` is 64-bit, unlike MSVC/MinGW LLP64).
- **Linux x86_64 built-in size-class allocator**: single-threaded only; `malloc` and `free` are not thread-safe.
- **`137_funcall_struct_args.c`**: stdout is byte-identical to `cc`; `cx` exits `0` per C99/C11 `main()` implicit `return 0` (system `cc` in C89 mode returns `26`).
- **Syntax matrix**: `ret_f80_direct_return` (80-bit `long double` return) remains `COMPILE_REFUSE` on non-`lnx/x86_64` targets (5 rows total across all 6 targets).
- **x86_64 `++`/`--` on `float`/`double`**: prefix/postfix `++`/`--` on `float`/`double` variables falls through to integer add/sub (fixed in v0.5.103 #278; zero `bbt-zgrid` impact).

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
