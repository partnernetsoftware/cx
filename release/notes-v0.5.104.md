# cx v0.5.104

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

Release date: 2026-12-11
Verified candidate commit: `8b5369e0605ecefc440f2e4cc66e604e98c757c4`
`cx-pkgs` lock (`std.lock.tsv`): `ef46a77bb8cddf22065991aa91409c43f9391a6a` (P4 S5 `std/abi.tsv` + generated `std/api.tsv`)

## Highlights
- **P3 Workspace & Dependency Resolution (S1-S2)**: Implemented `cx.toml` and `cx.lock` resolution in `src/cxmod.c` with SHA-256 lock verification, cache/shadowing/malformed-file refusal tests (`tests/cli/p3/`), and `tools/check-p3-s1.cx` (`cxroot.tsv` remains supported as legacy fallback).
- **P4 Language Specification & Coverage Gate (S1-S2 + S5)**: Added `plans/p4-spec-design.md`, `facts/spec-native.tsv`, `facts/spec-coverage.tsv`, `tools/check-spec.cx`, `tools/gen-spec-coverage.cx`, C99 Clause 6 coverage (`#331`), and synced `cx-pkgs` P4 S5 (`ef46a77bb8cd`).
- **ARM64 Single-Digit Refusals (`lnx/arm64 = 6`, Zero Non-`long double` Refusals)**: Reduced `DIFF_ORACLE` refusals on `lnx/arm64` to **6** (all `long double` / x87-80bit only), with `osx/arm64` and `win/arm64` also in single digits across 147 oracle cases.
- **Structural Sandbox for `REAL_CORPUS` (`#339`)**: All executed real-user (`bbt-zgrid`) checks and offline `cmd/inspect.cx --self-test` / `--unknown-flag` now run inside a credential-free, network-isolated sandbox (empty `HOME`, cleared proxy environment variables, mandatory `unshare -r -n` with `REFUSE` if unavailable), guarded by an in-gate structural negative control (`REAL_CORPUS_SANDBOX_NEG PASS cred_blocked=1 net_blocked=1`) and codified in `AGENTS.md` Section 3.
- **In-Repo Public Release Verifier (`#335`)**: Added `tools/verify-public-release.cx` for self-contained Step-4 post-release verification.
- **P5 Tape IR T0 (`#341-r2`)**: Landed P5 Tape IR T0 foundation and design document in `plans/` ahead of `v0.5.105`/`v0.5.106` lowering work.
- **`DIFF_ORACLE` Expanded to 147 Cases**: 147 same, 0 diff, 0 refused on `lnx/x86_64`; both `lnx/arm64` and `osx/arm64` at **6 refused** (zero non-`long double` refusals!).

## Breaking / Behavioral Changes
- **`REAL_CORPUS` Structural Sandbox**: `tools/check-real-corpus.cx` now requires `unshare -r -n` and runs all real-user checks with an empty `HOME` and cleared proxy environment variables (refuses with exit code 2 if `unshare -r -n` is unavailable; never downgrades to a networked run).
- **`cx.toml` / `cx.lock` Added & Precedence (`cxroot.tsv` Compat to `v0.6`)**: Added `cx.toml` and `cx.lock` resolution with SHA-256 offline verification. When both `cx.toml` and `cxroot.tsv` exist in the nearest ancestor directory, `cx.toml` takes precedence; legacy `cxroot.tsv` remains supported through `v0.6`.
- **`cx-pkgs` Pin Update**: `std.lock.tsv` updated to `ef46a77bb8cd` (P4 S5 conform/spec sync).

## Fixed Bugs (Previously Affected Public Releases)
| Bug | Fixed In | Previously Affected | Summary |
|---|---|---|---|
| C99 `for`-loop init `struct*` declaration SIGSEGV on `x86_64` (`#334`) | `v0.5.104` | `v0.5.99`..`v0.5.103` | `struct*` declared in `for`-loop initializer could SIGSEGV at runtime on `x86_64`. |
| C99 `for`-loop init `int*` declaration 8-byte stride wrong value on `x86_64` (`#338`) | `v0.5.104` | `v0.5.99`..`v0.5.103` | Pointer arithmetic on `int*` declared in `for`-loop initializer used 8-byte stride instead of 4-byte stride. |
| 2D pointer-array stride regression test & fix (`#323-r2`) | `v0.5.104` | `v0.5.103` dev | Added `tests/oracle/pC_2d_ptr_array_stride.c` covering 2D pointer-array stride across all 6 targets. |

## Verification Matrix (FINAL Wave 13 `8b5369e0605e`, Run `48712038481` — 6/6 Native Targets SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | Status |
|---|---|---|---|---|
| `linux-x86_64` | `149737464506` | `total=112 same=110 refuse=0 expected_refuse=2 runtime_diff=0` | `same=147 diff=0 refused=0` (`ALL_19_CI_GATES_HARD_PASS`; local `REAL_CORPUS 28/28` + `REAL_CORPUS_SANDBOX_NEG PASS`) | SUCCESS |
| `linux-arm64` | `149737464685` | `total=111 same=107 refuse=2 expected_refuse=2 runtime_diff=0` (`expected=2 actual=2`) | `same=141 diff=0 refused=6` (`refuse expected=6 actual=6, diff expected=0 actual=0` — zero non-`long double`!) | SUCCESS |
| `macos-x86_64` | `149737464572` | `total=111 same=109 refuse=0 expected_refuse=2 runtime_diff=0` (`expected=0 actual=0`) | `same=138 diff=7 refused=0 skipped=2` (`refuse expected=0 actual=0, diff expected=7 actual=7`) | SUCCESS |
| `macos-arm64` | `149737464065` | `total=111 same=107 refuse=2 expected_refuse=2 runtime_diff=0` (`expected=2 actual=2`) | `same=135 diff=4 refused=6 skipped=2` (`refuse expected=6 actual=6, diff expected=4 actual=4` — zero non-`long double`!) | SUCCESS |
| `windows-x86_64` | `149737464548` | `total=111 same=106 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` (`expected=2 actual=2`) | `same=108 diff=18 refused=6 ref_error=4 skipped=11` (`refuse expected=6 actual=6, diff expected=18 actual=18`) | SUCCESS |
| `windows-arm64` | `149737464545` | `total=111 same=106 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` (`expected=2 actual=2`; `WINDOWS_CONFORM 5/5`) | `same=108 diff=18 refused=6 ref_error=4 skipped=11` (advisory/non-blocking) | SUCCESS |

## Test Suite
- **New Red-First Cases & Negative Controls Added in `v0.5.104`**:
  - `tests/oracle/pC_2d_ptr_array_stride.c` (`#323-r2`, 2D pointer-array stride across all 6 targets)
  - `tests/oracle/pC_for_init_struct_ptr.c` (`#334`, C99 `for`-loop init `struct*` SIGSEGV fix)
  - `tests/oracle/pC_for_init_ptr_family.c` (`#338`, C99 `for`-loop init `int*` 8-byte stride fix)
  - `tests/cli/p3/` (`#325`/`#327`, 11 P3 workspace/lock fixtures: locked OK, tampered SHA, missing cache, `cx.toml` vs `cxroot.tsv` precedence, legacy fallback, malformed/unknown key, shadowing)
  - P4 S2 (`#331`, 48 C99 Clause 6 specification checks)
  - P5 T0 (`#341-r2`, 8 Tape IR fixtures & negative controls)
  - `REAL_CORPUS_SANDBOX_NEG` (`#339`, in-gate structural negative control verifying `open("$HOME/.bbt01-bybit")` and `connect(1.1.1.1:443)` are both blocked inside `unshare -r -n`)
- **P4 C99 Specification Coverage Delta**: `0 -> 48` Clause 6 subclauses in `facts/c99-features.tsv` (**41 supported, 6 partial, 1 refused**: `C99-6.10.6 _Pragma`), verified by `tools/check-c99-features.cx`.
- **Windows `DIFF_ORACLE` Skips & Reference Errors**: `windows-x86_64` `skipped=11` accounts for POSIX-only oracle cases (`fork`/`exec`/`pipe`/POSIX signals/TZif/ELF ctor-dtor) tracked 1-to-1 in `tests/win-skip-baseline.tsv`; `ref_error=4` occurs where host MinGW `cc` lacks POSIX headers/APIs (item-by-item audit & reduction queued for `v0.5.105`).
- **Mutation Testing**: `6/6` active non-equivalent mutants killed (`0` survived, `tools/check-mutation.cx`; expansion to 30 mutants in progress for `v0.5.105`).

## Known Limitations

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.
- **Linux ARM64 octal subscripts (v0.5.101 through v0.5.104)**: the public compiler can reject a valid access such as `int a[9]; a[010] = 19;` because the compile-time guard treats `010` as decimal 10. The hex control `0x8` works. This was reproduced from the four published assets in QEMU. The same audit found failures in v0.5.101 for octal array dimensions, octal and hex enum values, and octal and hex `case` values; those five controls match the reference in v0.5.102 through v0.5.104. The global-initializer and `#if` controls match in all four releases. See the `radix-*` C99 regression cases.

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
