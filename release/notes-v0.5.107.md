# cx v0.5.107

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

Release date: 2026-12-11
Commit: `6edf974bbac15ab9f67acf2b646a2da6269b5329` (Wave 6 FREEZE CANDIDATE -> `<TBD_FINAL_MAIN_SHA>`)
`cx-pkgs` lock (`std.lock.tsv`): `5945374720d3` (P4 S5 68/72 fn-exporting modules, 512 exports + C99-7.8/7.11/7.14 stdlib)

## Highlights
- **P5 Tape IR T2 (`#354`/`#356`)**: C99 -> Tapebin v1 frontend prototype verified **10/10** via 4-way differential oracle.
- **P7 Safety S2 (`#357`)**: Tape shadow-memory runtime checker (**5/5** memory safety traps caught, **10/10** valid programs with **0** false traps).
- **Generative Differential Fuzzing (`gen-cprog` v3 + v4, `#358`)**: Expanded generative C99 fuzzer running natively across all 6 CI targets (**6/6 PASS**).
- **Windows `DIFF_ORACLE` Real Execution Fallback (`tests/oracle-win-expected/`)**: Reverted the 4 temporary `tests/win-skip-baseline.tsv` rows back to 11 and added `tests/oracle-win-expected/` so `cx` genuinely executes all 4 host-MinGW-rejected cases (`pD_setenv_getenv.c`, `pR_strftime.c`, `pT_struct_bitfields.c`, `pT_block_linkage.c`) on Windows against expected outputs (real execution, not skip reclassification).
- **C99-6.7.3 `const`-Assignment Diagnostics (`#370`)**: Added `CXM-const-assign` enforcement on both x86_64 and ARM64 (`DIFF_ORACLE 150/0/0`, C99 coverage `52/12/8`).
- **Benchmark Timing Stability**: Upgraded `tools/check-bench-timing.cx` to median-of-3 sampling for >5% regression guarding.
- **`cx-pkgs` P4 S5 + C99 Stdlib (`5945374720d3`, `#365`/`#366`/`#368`)**: Completed P4 S5 contract coverage across **100%** of function-exporting modules (**68/72** modules, **512** exports) plus C99-7.8 (`<inttypes.h>`), C99-7.11 (`<locale.h>`), and C99-7.14 (`<signal.h>`) stdlib additions.
- **C99 Conformance Expansion (`#362`/`#369`)**: Expanded `tests/c99-conform/` (`35 -> 37 -> 39 -> 54`) with VLA parameter dynamic row-stride support (`0` refused, `0` diff).

## Fixed Bugs & Wave 3-6 Updates
- **3 C99 Silent Wrong Values (`#371-r4`)**: Fixed character literals `\a`/`\v` and string literals `\a`/`\b`/`\f`/`\v` (verified **14/14 CHAR + 14/14 STR** exact match vs host `cc` on Wave 5 self-hosted `g3` for both Linux `x86_64` and Linux `arm64` QEMU), negative `enum` signedness on `x86_64`, and C99 `for`-init variable shadowing on `x86_64`. Known Issues retrofitted on public `v0.5.101..v0.5.106` (6/6 verified, zero duplicates).
- **C99 Coverage & Scoreboard (`#374`)**: Upgraded `facts/c99-features.tsv` to `55/9/8` (`supported=55`, `partial=9`, `refused=8`) and added `release/scoreboard-v0.5.107.md`.
- **ARM64 Fixes (`#375` + Wave 6)**: Fixed ARM64 `pT_generic_compatible_types.c`, `pC_member_pointee`, and `pC_c99_711_locale.c` (`linux-arm64` `148/0/6`, `macos-arm64` `142/4/6`, `windows-arm64` `118/19/6`).

## Verification Matrix (Wave 6 `6edf974bbac1`, Run `48726892070` — 6/6 Native Targets SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / `LP64` | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149786458461` | `total=114 same=112 refuse=0 expected_refuse=2 runtime_diff=0` | `same=154 diff=0 refused=0` | `gen-cprog PASS`, `c99-conform PASS` (54=49+5+0), `LP64_DATA_MODEL_PROBE PASS` | SUCCESS |
| `linux-arm64` | `149786458387` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=148 diff=0 refused=6 ref_error=0 skipped=0` | `GEN_CPROG PASS same=25 diff=0 refuse=0`, `LP64_DATA_MODEL_PROBE PASS` | SUCCESS |
| `macos-x86_64` | `149786458399` | `total=113 same=111 refuse=0 expected_refuse=2 runtime_diff=0` | `same=145 diff=7 refused=0 ref_error=0 skipped=2` (`154/154`) | `GEN_CPROG PASS same=25 diff=0 refuse=0` | SUCCESS |
| `macos-arm64` | `149786458458` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=142 diff=4 refused=6 ref_error=0 skipped=2` | `GEN_CPROG PASS same=25 diff=0 refuse=0`, `LP64_DATA_MODEL_PROBE PASS` | SUCCESS |
| `windows-x86_64` | `149786458494` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=117 diff=20 refused=6 ref_error=0 skipped=11` (`WIN_SKIP_RATCHET 11==11`) | `GEN_CPROG PASS same=25 diff=0 refuse=0`, `LP64_DATA_MODEL_PROBE PASS` | SUCCESS |
| `windows-arm64` | `149786458042` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=118 diff=19 refused=6 ref_error=0 skipped=11` (`WIN_SKIP_RATCHET 11==11`, advisory) | `GEN_CPROG PASS same=25 diff=0 refuse=0`, `LP64_DATA_MODEL_PROBE PASS` | SUCCESS |

## Test Suite
- **6-Target Native `gen-cprog` v3+v4**: `6/6` native CI targets PASS.
- **P5 T2 C99 -> Tapebin**: `10/10` 4-way oracle PASS.
- **P7 S2 Shadow-Memory Checker**: `5/5` traps caught, `10/10` valid (`0` false traps).
- **C99 Conformance Suite**: `54` cases (`49` SAME, `5` expected REFUSED, `0` DIFF).
- **Windows `DIFF_ORACLE`**: All 4 host-MinGW-rejected cases genuinely executed by `cx` on Windows via `tests/oracle-win-expected/` (`tests/win-skip-baseline.tsv` restored to 11 rows).

## Known Limitations

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.
- **Windows x86_64 setenv/unsetenv**: On Windows x86_64, setenv/unsetenv are no-ops (tracked for fix in v0.5.108; Windows arm64 uses real kernel32 environment APIs).
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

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
