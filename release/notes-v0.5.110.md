# cx v0.5.110

Release date: 2026-12-11
Commit: `02a0fdb87772bfc74f347a78d065884bf958b237` (Wave 4b FINAL FREEZE CANDIDATE -> `<TBD_FINAL_MAIN_SHA>`)
`cx-pkgs` lock (`std.lock.tsv`): `5945374720d3`

## Highlights
- **Single-Source Self-Host List (`src/selfhost-sources.txt`) & `check-seed-build` All-Workflow Guard**: Unified compiler source lists across all workflows and added negative controls in `check-seed-build` so missing compiler units can never break `cx-ape-matrix.yml` again.
- **`tools/post-release.cx` Real Sub-Exec Fix**: Fixed `tools/post-release.cx` to invoke the verified downloaded `cx.com` (`bin_src`) directly with `--notes-file` instead of bare `cx` from `PATH`.
- **P6 N0 Neural Network Baseline (`#410`, Gate #31 `nn-regen`)**: Landed 417 `nn/` sources with a 4.7s `nn-regen` reproducibility gate.
- **P5 T2 Tape Parity Ratchet (`#405`/`#411`)**: Added 161-case 1:1 `check-tape-parity` ratchet, raised `A64_MAX_INSN=1M`, and shrunk tape parity gaps `161 -> 154`.
- **Owner D12 Binary Size Breakdown (`#409`, Gate #30)**: Added `tools/size-breakdown.cx` with <=1% size-regression gate, scoreboard self-compile metrics, and `plans/north-star.md` D12 tracking.
- **Safety Model (`#412`)**: Added `S3-BORROW` and 2 §1b theorems to `spec/safety-model.md`.
- **C99 Coverage (`59/5/8`) & Conformance (`108 = 101 SAME + 7 REFUSED + 0 DIFF`, `#402-r2`/`#406`/`#407`/`#408`)**: Upgraded `C99-7.12` (`<math.h>`, 29 binary64 entries x64+ARM64) and `C99-6.7.2.1` (struct/union specifiers) to `supported`, added C99 Conformance Batch 5 (+15 cases), and fixed narrow unsigned pre/post `++`/`--` wraparound (`--uchar`, `++ushort`) plus ARM64 local `_Bool` `++`/`--` (Known Issues retrofitted on `v0.5.101..v0.5.108`).

## North Star Scoreboard Highlights (Self-Hosted `v0.5.110 g3`, Linux x86_64, median-of-3)
Full table in `release/scoreboard-v0.5.110.md` (`tcc` is `MISSING`):
- **D4 Script Startup (`-run` cold / warm)**: `cx -run` **2.8 ms / 0.6 ms** vs `bun` **0.9 / 1.0 ms**, `python3` **14.8 / 14.5 ms**, `node` **31.5 / 36.7 ms**.
- **D5 Compile Speed (`bench/fib.c`)**: `cx` **7.9 ms** vs `gcc -O0` **49.7 ms** (6.3x faster), `gcc -O2` **81.4 ms** (10.3x faster), `clang -O2` **114.2 ms** (14.5x faster).
- **D6 Benchmark Runtime**: `fib` **192.0 ms** (vs `gcc -O2` 55.6 ms), `sieve` **1736.8 ms** (vs 1139.2 ms), `hash` **1422.2 ms** (vs 406.0 ms), `matmul` **463.1 ms** (vs 104.7 ms), `qsort` **3521.0 ms** (vs 888.7 ms).
- **D12 Self-Compile & Binary Size**: `cx` self-compile `-O2` median-of-3 **943.4 ms**; `v0.5.110 g3` ELF size **2,321,211 bytes**.
- **C99 Coverage (`facts/c99-features.tsv`)**: 72 subclauses (**`supported=59`**, `partial=5`, `refused=8`).

## Verification Matrix (Wave 4b `02a0fdb87772`, Run `48740645833` — 6/6 Native Targets SUCCESS + `modsys-p0-bootstrap` `48740645761` SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149831793532` | `total=114 same=112 refuse=0 expected_refuse=2 runtime_diff=0` | `same=164 diff=0 refused=0` | `ALL_31_CI_GATES_HARD_PASS`, `C99_CONFORM 108=101+7+0`, `C99_FEATURES 59/5/8`, `gen-cprog PASS` | SUCCESS |
| `linux-arm64` | `149831793507` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=158 diff=0 refused=6 ref_error=0 skipped=0` | `ORACLE_DIFF_RATCHET 0==0`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-x86_64` | `149831793498` | `total=113 same=111 refuse=0 expected_refuse=2 runtime_diff=0` | `same=155 diff=7 refused=0 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 7==7`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-arm64` | `149831793599` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=152 diff=4 refused=6 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 4==4`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-x86_64` | `149831793448` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=129 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-arm64` | `149831793183` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=129 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |

## Known Limitations
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
