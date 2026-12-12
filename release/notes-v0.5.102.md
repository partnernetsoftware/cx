# cx v0.5.102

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

- **Data model**: `cx` uses the LP64 data model on all targets, including Windows (`long` is 64-bit, unlike MSVC/MinGW LLP64).
- **Linux x86_64 built-in size-class allocator**: single-threaded only; `malloc` and `free` are not thread-safe.
- **`137_funcall_struct_args.c`**: stdout is byte-identical to `cc`; `cx` exits `0` per C99/C11 `main()` implicit `return 0` (system `cc` in C89 mode returns `26`).
- **Syntax matrix**: `ret_f80_direct_return` (80-bit `long double` return) remains `COMPILE_REFUSE` on non-`lnx/x86_64` targets (5 rows total across all 6 targets).
- **x86_64 `++`/`--` on `float`/`double`**: prefix/postfix `++`/`--` on `float`/`double` variables falls through to integer add/sub (fixed in v0.5.103 #278; zero `bbt-zgrid` impact).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
