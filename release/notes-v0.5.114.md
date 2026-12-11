# cx v0.5.114

Release date: 2026-12-11
Candidate commit: `29d1cc8d602fa392748e1022153b2577b8eceb1d`
`cx-pkgs` lock (`std.lock.tsv`): `a933bdcd529246166842c4d9b5a3542fbf374bba`

## Highlights
- **Zero `#include` Across Both `cx` and `cx-pkgs` (`NO_INCLUDE 0/0`)**:
  - `cx`: `NO_INCLUDE scanned=199 hits=0 migration_files=0 migration_lines=0 PASS` (`NO_INCLUDE_NEG inject_include=PASS extra_row=PASS cx_dash_include=PASS pasted_libc_extern=PASS`).
  - `cx-pkgs`: `NO_INCLUDE scanned=1065 hits=27 migration_files=0 migration_lines=0 std_l0=14 pkg_exempt=0 PASS` (`std/include-l0.tsv`: 14 L0 binding units by design -- NOT an exemption; `pkgs/include-exempt.tsv`: 0 rows).
  - Option B `build/seed-ifaces.h` verified by `tools/check-seed-ifaces.cx` (`SEED_IFACES PASS modules=13 one_byte_tamper=rejected`).
- **APE Mode A Distribution (~2.4 MB Cache, Zero External Interpreters)**:
  - On first run, `cx.com` extracts the ~2.4 MB native binary for the host OS/architecture into a SHA256-verified cache directory (mode `0700`, binary mode `0500`, pruning to the latest 3 versions).
  - Candidate cache directory order: `$CX_CACHE_DIR` -> `$XDG_CACHE_HOME/cx` -> `$HOME/.cache/cx` -> `$TMPDIR/cx-cache` -> `/dev/shm/cx-cache` -> `/tmp/cx-cache`.
  - If all candidate cache directories are unwritable, `cx.com` exits with `rc=2` and prints a clear stderr message instructing the user to set `CX_CACHE_DIR`.
  - Zero external interpreter dependencies (`python`, `python3`, `perl`, `node`, `bun`, `ruby` completely removed from the APE shell stub; verified by Gate #36 `ape-pack` and Gate #37 `no-interpreter`).
- **Shared ARM64 Encoder & Retired Legacy Tooling**:
  - Shared `src/cx_asm_arm64.cx` encoder reclaimed 311 KB on `lnx/arm64` (`ELF_A64=2,170,644 B <= 2,441,991 B`; `ELF_X64=2,417,098 B <= 2,438,608 B`).
  - Retired `unisacc_tool` and `unisacc_packer` from `cx-ape-matrix.yml` and `build/bootstrap-pin.tsv`; all CI gates run directly on pinned `cx` (`v0.5.113`).
- **New Governance & Correctness Gates (#33-#37)**:
  - Gate #33 `rule-gates` (`AGENTS.md` section 6 + `facts/rule-gates.tsv`, `rows=9 enforced=5 gaps=4 PASS`).
  - Gate #34 `cross-compile-tools` (`CROSS_COMPILE_TOOLS_CHECK passed=38 neg_unresolved=PASS PASS`).
  - Gate #35 `seed-ifaces` (`SEED_IFACES PASS modules=13 one_byte_tamper=rejected`).
  - Gate #36 `ape-pack` (`APE_8WAY fail=0 files=1 dir_mode=700 file_mode=500`, `APE_RO_SANDBOX fallback=PASS all_unwritable_rc=2`, `APE_PACK_CHECK PASS`).
  - Gate #37 `no-interpreter` (`NO_INTERPRETER scanned=158 hits=6 allow_files=1 PASS` + 2 negative controls; sole allowlist entry `tools/scoreboard.cx` for competitor timing benchmarks).

## Fixed-In Summary
| Issue | Fix | Scope |
|---|---|---|
| `sscanf` >= 7 args silent drop & `snprintf` over-cap | True `va_list` `sscanf` (17+ args) + `snprintf` 13-arg named refusal + Darwin ARM64 variadic ABI pre-registration (`fixed=2, variadic=1`) | `cx-pkgs` `a933bdcd`, `src/cx_libc_gen.cx`, `src/cx_codegen_arm64.cx` |
| C99 Batch 10 silent wrong value `\377` & `fnptr-array` crash (`rc=139`) | Fixed octal escape sign/value and function-pointer array update (`C99_CONFORM 186=181+5+0`, `DIFF_ORACLE 187/0/0`) | `src/cx_codegen_x86_64.cx`, `src/cx_codegen_arm64.cx` |
| Cross-platform gaps (`linux-arm64`, `macos-x86_64`, `macos-arm64`) | Added `struct timespec`/`timeval`, `A64_MAX_ENUMS=2048`, macOS `x86_64` `_start` `environ=rdx`, and Darwin `clock_gettime` on both `osx/x86_64` and `osx/arm64` | `src/cx_codegen_x86_64.cx`, `src/cx_codegen_arm64.cx` |
| Legacy `python3` fallback in APE stub | Removed `exec python3` completely; added `$CX_CACHE_DIR` / `/dev/shm` fallback chain and `rc=2` unwritable-cache exit | `tools/ape-pack.cx`, `tools/check-ape-pack.cx` |

## Verification Matrix (`29d1cc8d602f`, Run `48785216462` -- 6/6 Native Targets + `modsys-p0-bootstrap` `48785216443`)
| Target | Verification | Status |
|---|---|---|
| `linux-x86_64` | `ALL_37_CI_GATES_HARD_PASS`, `C99_CONFORM 186=181+5+0`, `DIFF_ORACLE 187/0/0`, `NO_INCLUDE 0/0`, `NO_INTERPRETER PASS`, `APE_PACK_CHECK PASS` | PASS |
| `linux-arm64` | Native 6-target `cx-behav-gate` + `check-conform` + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `macos-x86_64` | Native 6-target `cx-behav-gate` + `check-conform` + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `macos-arm64` | Native 6-target `cx-behav-gate` + `check-conform` + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `windows-x86_64` | Native 6-target `cx-behav-gate` + `Run-CxTool` lock/ratchet checks + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `windows-arm64` | Native 6-target `cx-behav-gate` + `Run-CxTool` lock/ratchet checks + `SYNTAX_MATRIX` + `DIFF_ORACLE` + `GEN_CPROG` | PASS |
| `modsys-p0-bootstrap` | Run `48785216443` (`gcc` & `clang` C-seed -> `g1` -> `g2 == g3`) | PASS |

## Known Limitations
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

## Known Issue
- **x86_64 16-bit/32-bit pointer stride and parenthesized 32-bit dereference write**: `x86_64` codegen is affected by (a) 16-bit element pointer `++`/`--`/`+=` and 32-bit element pointer prefix `++p`/`--p` stride miscalculation, and (b) parenthesized dereference write `*(p) = v` on a 32-bit pointer clobbering adjacent 4 bytes, which can cause out-of-bounds reads or writes (all affecting `v0.5.91`..`v0.5.115`; `v0.5.115` fixed 16-bit `+=`; all fixed in `v0.5.116`).
