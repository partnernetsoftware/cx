# cx v0.5.105

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

Release date: 2026-12-11
Verified candidate commit: `a40e9052ea978164eecf7af2d5874dd97ab6ebca`
`cx-pkgs` lock (`std.lock.tsv`): `ef46a77bb8cddf22065991aa91409c43f9391a6a`

## Highlights
- **Generative C99 Differential Fuzzer (`tools/gen-cprog.cx`, `#345`/`#346`/`#347`)**: Landed `gen-cprog` v1+v2 achieving **500/500** randomized C99 differential pass rate and fixed x86_64 nested union braced initialization (`#347`), expanding `DIFF_ORACLE` to **148 cases** (148 same, 0 diff, 0 refused on `lnx/x86_64`).
- **Mutation Testing Scaled 5x (`tools/check-mutation.cx`)**: Expanded to **30/30** active non-equivalent mutants killed in **33s** (`0` survived).
- **P3 Workspace CLI (`S3-S4`, `#328`/`#330-r2`)**: Implemented `cx pkg fetch`, `cx pkg check`, and `cx pkg update` and wired Gate #20 `p3-workspace` (**17/17** fixtures PASS).
- **P4 Specification Coverage (`S3-S4`, `#332`/`#333-r2`)**: Expanded C99 Clause 6 + Clause 7 specification map to **72 rows** (`51 supported / 13 partial / 8 refused`, verified by `--release-summary`) and added `CX-M-2`/`CX-M-3`/`CX-M-4` negative refusal tests.
- **P7 Safety Model Foundation (`S0`)**: Added `spec/safety-model.md` and `CXM-array-bounds` (**42/42** checks PASS, **0** false rejections).
- **Windows ARM64 Refusals Reduced (`#344`)**: Reduced `win/arm64` `DIFF_ORACLE` refusals from **8 to 6** (matching `lnx/arm64=6` and `osx/arm64=6`).

## Fixed Bugs
| Bug | Fixed In | Summary |
|---|---|---|
| x86_64 nested union braced initialization (`#347`) | `v0.5.105` | Caught by `gen-cprog` v2; previously refused cleanly (`rc=1 CXM-aggregate-layout braced-init`, zero silent wrong value) on public `v0.5.101`..`v0.5.104`; now compiles and matches `cc` (`DIFF_ORACLE 148/0/0`). |

## Verification Matrix (Wave 5 `a40e9052ea97`, Run `48714418372` — 6/6 Native Targets SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | Status |
|---|---|---|---|---|
| `linux-x86_64` | `149745304948` | `total=112 same=110 refuse=0 expected_refuse=2 runtime_diff=0` | `same=148 diff=0 refused=0` (all CI gates PASS, incl. Gate #20 `p3-workspace 17/17`) | SUCCESS |
| `linux-arm64` | `149745304870` | `total=111 same=107 refuse=2 expected_refuse=2 runtime_diff=0` (`expected=2 actual=2`) | `same=142 diff=0 refused=6` (`refuse expected=6 actual=6, diff expected=0 actual=0`) | SUCCESS |
| `macos-x86_64` | `149745304959` | `total=111 same=109 refuse=0 expected_refuse=2 runtime_diff=0` (`expected=0 actual=0`) | `same=139 diff=7 refused=0 skipped=2` (`refuse expected=0 actual=0, diff expected=7 actual=7`) | SUCCESS |
| `macos-arm64` | `149745304751` | `total=111 same=107 refuse=2 expected_refuse=2 runtime_diff=0` (`expected=2 actual=2`) | `same=136 diff=4 refused=6 skipped=2` (`refuse expected=6 actual=6, diff expected=4 actual=4`) | SUCCESS |
| `windows-x86_64` | `149745304520` | `total=111 same=106 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` (`expected=2 actual=2`) | `same=109 diff=18 refused=6 ref_error=4 skipped=11` (`refuse expected=6 actual=6, diff expected=18 actual=18`) | SUCCESS |
| `windows-arm64` | `149745304829` | `total=111 same=106 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` (`expected=2 actual=2`; `WINDOWS_CONFORM 5/5`) | `same=109 diff=18 refused=6 ref_error=4 skipped=11` (`refuse expected=6 actual=6`, advisory/non-blocking) | SUCCESS |

## Test Suite
- **Generative Differential Fuzzing (`tools/gen-cprog.cx`)**: **500/500** PASS locally on `lnx/x86_64` and **50/50** PASS locally on `lnx/arm64` via QEMU (caught & closed `#347` nested union braced init; not yet wired into 6-target native CI — scheduled as the #1 item in `v0.5.106`).
- **Mutation Testing**: `tools/check-mutation.cx` **30/30** killed (`0` survived, 15 `x86_64` + 15 `ARM64`) in **33s**.
- **P3 Workspace Gate (`p3-workspace`)**: **17/17** fixtures PASS (`cx pkg fetch`/`check`/`update` + lock/shadowing/malformed refusal tests).
- **P4 C99 Specification Map**: **72 rows** across Clauses 6 & 7 (`51 supported / 13 partial / 8 refused`) + 8 refusal fixtures + `CX-M-2`/`3`/`4` negative tests.
- **P7 Safety (`CXM-array-bounds`)**: **42/42** PASS, **0** false rejections.
- **`DIFF_ORACLE`**: **148/0/0** on `lnx/x86_64`, **6** refusals on all 3 ARM64 targets (`lnx/arm64`, `osx/arm64`, `win/arm64`).

## Known Limitations

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.
- **Linux x86-64 C99 wrong-code audit**: the public v0.5.101 through v0.5.105 assets all reproduce three wrong results. `(p ? -1 : 1U) >> 31` with `p == 1` gives `4294967295` instead of `1`; comparing a signed `long long` of `-1` with an `unsigned int` of `1` using `<` gives `0` instead of `1`; `sizeof` a four-element `int` VLA after changing its bound variable to `1` gives `8` instead of `16` bytes (the differential fixture prints `10` instead of `12`). The cases and their controls are under `tests/c99-conform/`. This audit does not establish failures on other targets.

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
