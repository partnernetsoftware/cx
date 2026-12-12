# cx v0.5.111

Release date: 2026-12-11
Commit: `a038887ddc24dd428dd9b71e86c7b8cb8be26bd5` (Wave 4b FINAL FREEZE CANDIDATE -> `<TBD_FINAL_MAIN_SHA>`)
`cx-pkgs` lock (`std.lock.tsv`): `5945374720d3`

## Highlights
- **`tools/verify-public-release.cx` Alphabetical JSON & Cleanup Hardening**: Fixed `PUBLIC_RELEASE_WORKFLOWS` JSON parsing and explicit `rmtree` cleanup so `tools/post-release.cx` runs end-to-end with zero manual workarounds.
- **C99 Coverage `60/4/8` (`#404-r3`/`#417-r2`/`#420`)**: Upgraded `C99-6.2.7` (`compatible/composite type`) to `supported` (`60` supported, `4` partial, `8` refused) and expanded `tests/c99-conform/` with Batch 6 (`123` cases).
- **Silent Wrong-Value Fixes (`#413-r3`/`#418-r2`)**: Fixed x86_64 global `signed char` negative initializer, ARM64 global `_Bool` increment, and x86_64 `sizeof(((T *)0)->arr)` array-member size (plus `win/arm64` IAT thunk table fix).
- **P6 N1 (`#416`) & P5 T2 Slice 2 (`#415`)**: Added 272-case `nn-tape-cross` verification and expanded P5 T2 ARM64 QEMU parity (`7 -> 14`, `14/14` PASS).
- **D2 POSIX Features (`#414`), `gen-cprog` v5 (`#419`), and `pkgs/json`**: Added 22-row `facts/posix-features.tsv`, `gen-cprog` v5, and `pkgs/json` updates.

## North Star Scoreboard Highlights (Self-Hosted `v0.5.111 g3`, Linux x86_64, median-of-3)
Full table in `release/scoreboard-v0.5.111.md` (`tcc` is `MISSING`):
- **D4 Script Startup (`-run` cold / warm)**: `cx -run` **2.7 ms / 0.8 ms** vs `bun` **0.9 / 1.1 ms**, `python3` **24.9 / 20.0 ms**, `node` **98.6 / 65.9 ms**.
- **D5 Compile Speed (`bench/fib.c`)**: `cx` **7.0 ms** vs `gcc -O0` **79.2 ms** (11.3x faster), `gcc -O2` **115.8 ms** (16.5x faster), `clang -O2` **122.4 ms** (17.5x faster).
- **D6 Benchmark Runtime**: `fib` **255.1 ms** (vs `gcc -O2` 88.2 ms), `sieve` **2596.3 ms** (vs 1274.2 ms), `hash` **2202.9 ms** (vs 678.7 ms), `matmul` **852.3 ms** (vs 199.7 ms), `qsort` **4980.0 ms** (vs 945.1 ms).
- **D12 Self-Compile & Binary Size**: `cx` self-compile `-O2` median-of-3 **919.3 ms**; `v0.5.111 g3` ELF size **2,349,065 bytes**.
- **C99 Coverage (`facts/c99-features.tsv`)**: 72 subclauses (**`supported=60`**, `partial=4`, `refused=8`).

## Verification Matrix (Wave 4b `a038887ddc24`, Run `48746708358` — 6/6 Native Targets SUCCESS + `modsys-p0-bootstrap` `48746708287` SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149852061337` | `total=114 same=112 refuse=0 expected_refuse=2 runtime_diff=0` | `same=171 diff=0 refused=0` | All 31 CI gates PASS (`gen-cprog PASS`, `c99-conform PASS` `123=120+3+0`) | SUCCESS |
| `linux-arm64` | `149852061512` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=165 diff=0 refused=6 ref_error=0 skipped=0` | `ORACLE_DIFF_RATCHET 0==0`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-x86_64` | `149852061438` | `total=113 same=111 refuse=0 expected_refuse=2 runtime_diff=0` | `same=162 diff=7 refused=0 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 7==7`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-arm64` | `149852061049` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=159 diff=4 refused=6 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 4==4`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-x86_64` | `149852061349` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=136 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-arm64` | `149852061506` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=136 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |

## Known Limitations
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
