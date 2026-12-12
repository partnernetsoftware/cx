# cx v0.5.103

Release date: 2026-12-11
Verified candidate commit: `c5425e870aa044ae8d940135e257ee0e6e6900ed`
`cx-pkgs` lock (`std.lock.tsv`): `2a4e571fc09d1922059bb09df72187bc3752f87f`

## Breaking & Behavioral Changes
- **In-tree `vendor/` removed**: Building `cx` from source now requires a clean `partnernetsoftware/cx-pkgs` checkout at the exact commit pinned in `std.lock.tsv` (`2a4e571fc09d1922059bb09df72187bc3752f87f`), located at `~/repos/cx-pkgs` or `$CX_PKGS`. Prebuilt `cx.com` releases continue to embed `std/` directly.
- **New unified `cx` CLI subcommands**: Added `cx build`, `cx run`, `cx check`, `cx test`, `cx fmt`, `cx init`, `cx version`, and `cx help` via `cli/cx_cli.cx` (legacy direct file invocation remains supported).
- **Output-path safety guard (`-o`)**: `-o` now refuses to overwrite existing source files (`.c`/`.cx`/`.h`) or directories.

## Highlights
- **100% Vendor-Free Repository**: Removed the in-tree `vendor/` copy. Standard library and package modules resolve directly from external `partnernetsoftware/cx-pkgs` pinned by single-line `std.lock.tsv` (`2a4e571fc09d1922059bb09df72187bc3752f87f`) via `P` rows in `cxroot.tsv`, verified across all 6 native CI targets.
- **Full P2 CLI (S1-S6)**: Unified `cli/cx_cli.cx` subcommands (`build`, `run`, `check`, `test`, `fmt`, `init`, `version`, `help`), output-path safety guard (`-o` refuses overwriting source/directory targets), and `facts/cli-commands.tsv` parity gate.
- **6-Target Native Oracle & Syntax Matrix**:
  - `osx/x86_64`: **0 refusals** in both `DIFF_ORACLE` and `SYNTAX_MATRIX`.
  - ARM64 (`lnx/arm64`, `osx/arm64`, `win/arm64`): `DIFF_ORACLE` refusals reduced from **41 to 14** (`lnx/arm64`, `osx/arm64`) and **17** (`win/arm64`) across 144 oracle cases, with full `float`/`double` static initializers, bit-field layout, `va_arg`, and aggregate returns.
  - `win/x86_64`: `DIFF_ORACLE` refusals reduced from **10 to 6**, with `fldcw 0x037f` restoring 64-bit x87 precision (`pT_trig_binary64.c` PASS) and PE64 cross-page IAT layout fix.
- **unisacc Test Suite Migration (Batch 1 + Batch 2)**:
  - Imported 156 preprocessor oracle cases (`tests/pp-oracle/`), 33 standalone C cases (`tests/unisacc-c/`), and 37 Batch 2 C99 cases (`tests/unisacc-b2/`, wired as Gate #20 `unisacc-b2` at 37/37 parity).
- **Mutation & Pre-Push Verification**:
  - Added `tools/check-mutation.cx` (6/6 active non-equivalent mutants killed) and split `@generated-runtime` into parallel `sha256-header` + `libc-generated` CI gates.
  - `DIFF_ORACLE` expanded to **144 cases** (144 same, 0 diff, 0 refused on `lnx/x86_64`).

## Fixed Bugs (Previously Affected Public Releases)
| Bug | Fixed In | Previously Affected | Summary |
|---|---|---|---|
| `float`/`double` prefix/postfix `++`/`--` wrong value on `x86_64` | `v0.5.103` | `v0.5.98`..`v0.5.102` | Fell through to integer add/sub instead of SSE floating-point increment/decrement. |
| Buffered `stdout` not flushed on `exit()` (`osx/x86_64`, `win/arm64`) | `v0.5.103` | `v0.5.101`..`v0.5.102` | Programs exiting via `exit()` or `puts()` on `win/arm64` could drop buffered `stdout` bytes. |
| `win/arm64` `puts()` / `stdout` output ordering & UCRT `exit` | `v0.5.103` | `v0.5.101`..`v0.5.102` | Fixed 6 `ternary_fnptr_*` empty-stdout diffs on `win/arm64` (`runtime_diff=0`). |
| PE64 IAT cross-page layout | `v0.5.103` | `v0.5.101`..`v0.5.102` | Fixed IAT page calculation when wrapper functions cross a 4 KiB page boundary. |
| 2D pointer array stride in `x86_64` codegen | `v0.5.103` | `v0.5.103` dev | Fixed `is_ptr_arr` stride calculation caught by `gen-sha256-header.cx`. |

## Verification Matrix (Wave 1Q `c5425e870aa0`, Run `48706531621` — 6/6 Native Targets SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | Status |
|---|---|---|---|---|
| `linux-x86_64` | `149719015291` | `total=112 same=110 refuse=0 expected_refuse=2 runtime_diff=0` | `same=144 diff=0 refused=0` (19/19 CI gates PASS) | SUCCESS |
| `linux-arm64` | `149719015226` | `total=111 same=107 refuse=2 expected_refuse=2 runtime_diff=0` (`expected=2 actual=2`) | `same=130 diff=0 refused=14` (`refuse expected=14 actual=14, diff expected=0 actual=0`) | SUCCESS |
| `macos-x86_64` | `149719015172` | `total=111 same=109 refuse=0 expected_refuse=2 runtime_diff=0` (`expected=0 actual=0`) | `same=135 diff=7 refused=0 skipped=2` (`refuse expected=0 actual=0, diff expected=7 actual=7`) | SUCCESS |
| `macos-arm64` | `149719015579` | `total=111 same=107 refuse=2 expected_refuse=2 runtime_diff=0` (`expected=2 actual=2`) | `same=126 diff=2 refused=14 skipped=2` (`refuse expected=14 actual=14, diff expected=2 actual=2`) | SUCCESS |
| `windows-x86_64` | `149719015171` | `total=111 same=106 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` (`expected=2 actual=2`) | `same=105 diff=18 refused=6 ref_error=4 skipped=11` (`refuse expected=6 actual=6, diff expected=18 actual=18`) | SUCCESS |
| `windows-arm64` | `149719014874` | `total=111 same=106 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` (`expected=2 actual=2`) | `expected 17 refused` | SUCCESS |

## Known Limitations
- `long double` (`x87` 80-bit) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.
- `tools/check-workspace.cx` enforces clean worktree hygiene (`main` or `.claude/worktrees/v*`).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
