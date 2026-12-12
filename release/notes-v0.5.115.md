# cx v0.5.115

Release date: 2026-12-12
Freeze base commit: `b2b7867263757733e929564e89ce4b5b7752279e`
`cx-pkgs` lock (`std.lock.tsv`): `86ba8860c8848c21b81708f09e90a70f89a5453f`

## North Star 4-Dimension Comparison (`v0.5.114` -> `v0.5.115`)

| Dimension | Measure | `v0.5.114` | `v0.5.115` | Delta / Status |
|---|---|---:|---:|---|
| **Quality** | `C99_CONFORM` (262-case expanded corpus) | 240/262 (91.6%, 22 refused) | **259/262 (98.9%, 3 refused, 0 DIFF)** | +19 SAME, 0 silent wrong values |
| **Quality** | `DIFF_ORACLE` (Linux x86_64) | 187/187 | **202/202 (0 DIFF, 0 unexpected)** | +15 cases |
| **Quality** | Windows `DIFF_ORACLE` diff ratchet | 18 | **2** | -16 Windows diffs |
| **Quality** | Q1 6-target cross-compile parity | n/a | **Gate #40 (`compiled=2742 skipped=42`)** | Full 464-case x 6-target parity |
| **Quality** | Native Windows portability | Symlinks + `autocrlf=false` + `-run` refused | **0 symlinks (Gate #41), default `autocrlf=true` PASS, native Windows `-run`** | 3/3 Owner native Windows items |
| **Performance** | `matmul` runtime | baseline | **-11.6%** | Faster generated code |
| **Performance** | Self-compile wall time | baseline | **-7.9%** | Faster compiler |
| **Performance** | D4a `-run` cold start (native ELF) | ~2.6 ms | **0.6 ms** | Sub-millisecond native cold start |
| **Size** | `elf-x86_64` `SIZE_BUDGET` (`cum_max`) | 2,438,608 B | **2,438,608 B (UNCHANGED)** | Reclaimed >8 KB via R1 shared helper dedup |
| **Engineering** | CI workflows foreign scripts | Legacy shell/PowerShell blocks | **5/5 workflows, 0 foreign scripts (`NO_INTERPRETER PASS`)** | 100% pure `.cx` CI tooling |
| **Engineering** | Governance & release hardening | `RULE_GATES 5/9` | **`RULE_GATES 9/9`, physical 2-job APE isolation, 6-col provenance, 3-asset re-download, `prepush-guard.cx` + `check-no-test-shrink.cx`** | Mechanical enforcement |

## Highlights
- **C99 Conformance Reaches 98.9% (259/262 SAME, Only 3 Refused, 0 DIFF)**:
  - Landed macro paste (`#499`), `ptrdiff_t` record stride (`#500`), designated union initializers (`#501`), compound literals (`#503`), function-pointer declarations (`#506`), VLA bounds/typedefs (`#509`), and array parameter decay (`#512`) while keeping `SIZE_BUDGET` `cum_max=2,438,608 B` untouched via R1 shared helper deduplication.
- **Native Windows First-Class Portability**:
  - Removed all `mode 120000` symlinks (`cx`: 4 -> 0, `cx-pkgs`: 19 -> 0) and added Gate #41 `tools/check-no-symlinks.cx` (streaming `scan_fd_lines()` with pipe negative control).
  - Added `.gitattributes` (`* text=auto eol=lf`), normalized CRLF in `tools/gen-libc-embed.cx`, and removed `git config --global core.autocrlf false` from Windows CI so both `windows-x86_64` and `windows-arm64` pass on default Windows checkout.
  - Enabled native Windows `cx -run FILE -- args` via `%TEMP%/cx-run-<pid>.exe` using `cx_cli_launch` (`_spawnv`) with automatic cleanup and `WIN_RUN_PROBE` CI coverage.
- **Zero Foreign Scripts Across 5/5 Workflows & Hardened Release Pipeline**:
  - Migrated all CI logic to 0-`#include` `.cx` tools (`tools/ci-behav-gate.cx`, `tools/ci-behav-win.cx`, `tools/ci-ape-matrix.cx`, `tools/ci-ape-matrix-win.cx`), with trusted-runner bootstrap SHA256 verification before first execution.
  - Split APE release promotion into physically isolated read-only `release-gate` (verifying `PAYLOAD_EQUALS_GEN3`, 6/6 platform receipts, remote tag/commit binding, and 3-asset re-download) and `contents: write` `publish` job.
  - Added mechanical `tools/prepush-guard.cx` and strict zero-delete `tools/check-no-test-shrink.cx`.
- **Documentation & Architecture Planning**:
  - Archived 70 stale plan/doc files to `archive/plans/` and `archive/docs/` with `archive/README.md` index and `tools/doc-links.cx` anti-archive-reference negative control.
  - Added `plans/reuse-design.md` (R1-R7), `plans/p9-libc-bridge.md` (P9 system libc bridge + Section 8 `--libc=cx-mini`), and updated `plans/roadmap.md` (`v0.5.115 -> v0.5.120` including `nn-arm`).

## Fixed-In Summary
| Issue | Fix | Scope |
|---|---|---|
| C99 corpus refusals (22 -> 3) | Fixed macro paste, `ptrdiff_t` stride, designated unions, compound literals, fnptr decls, VLAs, and array-param decay (`C99_CONFORM 259/262`) | `src/cx_codegen_x86_64.cx`, `src/cx_codegen_arm64.cx`, `tests/c99-conform/baseline.tsv` |
| ARM64 `vfprintf` & Darwin `dirent` regressions | Added on-demand ARM64 `vfprintf` runtime (`pC_vprintf_family.c` 6/6) and preserved `osx/arm64` `osx_dir_src` | `src/cx_codegen_arm64.cx` |
| Windows `autocrlf=true` & symlink breakage | Added `.gitattributes`, `fgets_lf()` CRLF normalization in `tools/gen-libc-embed.cx`, removed all symlinks + Gate #41 `check-no-symlinks.cx` | `.gitattributes`, `tools/gen-libc-embed.cx`, `tools/check-no-symlinks.cx` |
| Windows `cx -run FILE -- args` refused / `rc=127` | Enabled `run_mode` on `win/x86_64` & `win/arm64` via `%TEMP%/cx-run-<pid>.exe`, routed `cx_cli_execute` through `cx_cli_launch` (`_spawnv`), added `WIN_RUN_PROBE` + `%TEMP%` cleanup verification | `src/cx_main.cx`, `tools/ci-behav-win.cx` |
| CI workflow shell scripts & APE release-gate isolation | Migrated 5/5 workflows to pure `.cx`, verified bootstrap SHA before first exec, isolated `release-gate` vs `publish` jobs, added `prepush-guard.cx` + `check-no-test-shrink.cx` | `.github/workflows/*.yml`, `tools/ci-*.cx`, `tools/prepush-guard.cx`, `tools/check-no-test-shrink.cx` |

## Intermediate Unverified Commits & Fixes (Audit Trail)
- `7621df547410` (`windows-arm64` `pT_unsigned_format_perror.c` diff/stale-refuse from premature ARM64 win perror) -> fixed in `c28a2e98bd59` (reverted 4-line teaser; full 6-target perror unification scheduled for P9).
- `580262302435` (`linux-x86_64` `prepush-gates` `expected=45` vs 46 rows, Windows `GEN_LIBC FAIL` on default CRLF checkout, `macos-arm64` cancelled) -> fixed in `cee1ebb63926` (`EXPECTED_GATES 46 / CI_GATES 41` + `fgets_lf()` CRLF normalization; verified 6/6 in Run `48832261446`).
- `cbb78257b471` (Windows `WIN_RUN_PROBE rc=127` due to `cx_cli_execute` calling `execve` instead of `cx_cli_launch`) -> cancelled Run `48833844582` and fixed in `f863829812e4` (verified 6/6 + Modsys in Run `48834793139` / `48834793184`).
- Note: tag `v0.5.115` was re-tagged once prior to publication due to a CI workflow step-split fix in `.github/workflows/cx-ape-matrix.yml`; product source was unchanged.

## Verification Matrix (`f863829812e4` Run `48834793139` & `b2b786726375` -- 6/6 Native Targets + `modsys-p0-bootstrap`)
| Target | Verification | Status |
|---|---|---|
| `linux-x86_64` | `ALL_41_CI_GATES_HARD_PASS`, `C99_CONFORM 262=259+3+0`, `DIFF_ORACLE 202/202`, `Q1_PARITY`, `NO_SYMLINKS`, `RULE_GATES 9/9` | PASS |
| `linux-arm64` | Native `cx-behav-gate` + `check-conform` + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `macos-x86_64` | Native `cx-behav-gate` + `check-conform` + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `macos-arm64` | Native `cx-behav-gate` + `check-conform` (49/49) + `SYNTAX_MATRIX` + `DIFF_ORACLE` (202/202) + `GEN_CPROG` | PASS |
| `windows-x86_64` | Default `autocrlf=true`, `WIN_POLICY_SELFTEST` 4/4, `WIN_RUN_PROBE`, `WINDOWS_CONFORM 5/5`, `DIFF_ORACLE` (ratchet 2==2) | PASS |
| `windows-arm64` | Default `autocrlf=true`, `WIN_POLICY_SELFTEST` 4/4, `WIN_RUN_PROBE`, `WINDOWS_CONFORM 5/5`, `DIFF_ORACLE` (ratchet 2==2) | PASS |
| `modsys-p0-bootstrap` | Run `48834793184` (`gcc` & `clang` C-seed -> `g1` -> `g2 == g3` cross-seed byte identity) | PASS |

## Known Limitations
- `C99_CONFORM`: 3 remaining explicit refusals (out of 262 cases; 0 DIFF), tracked verbatim in `tests/c99-conform/baseline.tsv`.
- Windows `DIFF_ORACLE`: 2 remaining host-UCRT formatting diffs (`pF_double_format.c` `NaN`/`inf` and `pT_unsigned_format_perror.c`), scheduled for unified 6-target shims in P9 (`v0.5.116`).
- `long double` (80-bit x87) on `windows-x86_64` and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.
- `std.lock.tsv` is intentionally held at `86ba8860c8848c21b81708f09e90a70f89a5453f` pending compiled-symbol `std` export matrix verification in `v0.5.116`.
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`; `+=` also affected in `v0.5.91`..`v0.5.114`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`, observed `0`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`, observed `335544320`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
