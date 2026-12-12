# cx v0.5.106

Release date: 2026-12-11
Commit: `f46d63f77f161da7552245cee622ef492a00cda2` (Wave 8 FREEZE CANDIDATE -> `<TBD_FINAL_MAIN_SHA>`)
`cx-pkgs` lock (`std.lock.tsv`): `fc7d028d710c` (P7 S1 `std/safe/`)

## Highlights
- **6-Target Native `gen-cprog` CI Gate (Gate #21, `#355`)**: Wired fixed-seed generative C99 differential fuzzing (`tools/gen-cprog.cx`, `seed=1 count=25`) across all 6 native CI targets (`linux-x86_64`, `linux-arm64`, `macos-x86_64`, `macos-arm64`, `windows-x86_64`, `windows-arm64`) — **6/6 targets PASS** (`same=25 diff=0 refuse=0`).
- **North Star Scoreboard & Timing Regression Guard (`#350`)**: Added `tools/scoreboard.cx` (measuring only locally installed tools, reporting missing tools honestly as `MISSING`), `release/scoreboard-v0.5.106.md`, and `tools/check-bench-timing.cx` (>5% regression guard).
- **P5 Tape IR T1 (`#342`/`#343`/`#353`)**: Implemented Tapebin v1 prototype lowering to both **x86_64 ELF64** and **ARM64 ELF64** (**12/12** checks PASS).
- **P7 Safety S1 (`cx-pkgs` `std/safe/`, `#351-r2`)**: Added `std/safe/` (`slice`, `opt`, `handle`, `vec`) in `partnernetsoftware/cx-pkgs` with 22 P4 S5 contract checks.
- **C99 Conformance Suite (`#359` + `#361` + `#364`)**: Added 35-case C99 conformance suite (`tests/c99-conform/`, 32+3 = 35/35, 0 DIFF), fixed all 3 x86_64 C99 silent wrong values (`#361`), and fixed 64-bit function-pointer ternary promotion (`#364`).

## Fixed Silent Wrong Values & Known Issue Retrofits

Fixes an x86_64 float silent wrong-value bug present in earlier public releases (v0.5.96-v0.5.105; see Known Issues on those releases).

| Item | Caught By | Retrofitted Public Releases | Status (`v0.5.106`) |
|---|---|---|---|
| `x86_64` `float` object size & layout (4B vs 8B) | `gen-cprog` v3 | `v0.5.96`, `v0.5.97`, `v0.5.102` (`x86_64` + `arm64`); `v0.5.98`..`v0.5.101`, `v0.5.103`..`v0.5.105` (`x86_64` only) | **FIXED** (Wave 7, `#363`; `DIFF_ORACLE` `149/0/0`, `500/500` `gen-cprog` v3) |
| `conditional-common-type.c` | `#359` C99 suite | `v0.5.101`..`v0.5.105` (`x86_64` only; `arm64` unaffected) | **FIXED** (Wave 6, `#361`) |
| `signed-wide-rank.c` | `#359` C99 suite | `v0.5.101`..`v0.5.105` (`x86_64` only; `arm64` unaffected) | **FIXED** (Wave 6, `#361`) |
| `vla-bound-captured.c` | `#359` C99 suite | `v0.5.101`..`v0.5.105` (`x86_64` only; `arm64` unaffected) | **FIXED** (Wave 6, `#361`) |

## North Star Scoreboard Highlights (Self-Hosted `v0.5.106 g3`, Linux x86_64)
Measured with self-hosted `v0.5.106 g3` (full table in `release/scoreboard-v0.5.106.md`; only installed tools measured; `tcc` is `MISSING`):
- **D4 Script Startup (`-run` cold / warm)**: `cx -run` **5.8 ms / 0.6 ms** vs `bun` **0.9 / 0.7 ms**, `python3` **19.3 / 17.0 ms**, `node` **35.6 / 35.9 ms**.
- **D5 Compile Speed (`bench/fib.c`)**: `cx` **10.4 ms** vs `gcc -O0` **48.2 ms** (4.6x faster), `gcc -O2` **85.3 ms** (8.2x faster), `clang -O2` **110.4 ms** (10.6x faster), `tcc` `MISSING`.
- **D6 Benchmark Runtime**: `bench/fib.c` `cx` **227.1 ms** vs `gcc -O2` **35.6 ms**; `bench/sieve.c` `cx` **1819.6 ms** vs `gcc -O2` **1126.2 ms** (baseline ahead of P5 optimizer work).
- **C99 Coverage (`facts/c99-features.tsv`)**: 72 subclauses (`supported=51`, `partial=13`, `refused=8`).

## Verification Matrix (Wave 8 `f46d63f77f161da7552245cee622ef492a00cda2`, Run `48720873508` — 6/6 Native Targets SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149766707313` | `total=114 same=112 refuse=0 expected_refuse=2 runtime_diff=0` | `same=149 diff=0 refused=0` | `PREPUSH_GATE id=c99-conform status=PASS`, `id=gen-cprog status=PASS` | SUCCESS |
| `linux-arm64` | `149766707703` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=143 diff=0 refused=6` | `GEN_CPROG PASS target=lnx/arm64 seed=1 count=25 same=25 diff=0 refuse=0` | SUCCESS |
| `macos-x86_64` | `149766707761` | `total=113 same=111 refuse=0 expected_refuse=2 runtime_diff=0` | `same=140 diff=7 refused=0 skipped=2` | `GEN_CPROG PASS target=osx/x86_64 seed=1 count=25 same=25 diff=0 refuse=0` | SUCCESS |
| `macos-arm64` | `149766707710` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=137 diff=4 refused=6 skipped=2` | `GEN_CPROG PASS target=osx/arm64 seed=1 count=25 same=25 diff=0 refuse=0` | SUCCESS |
| `windows-x86_64` | `149766707741` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=110 diff=18 refused=6 ref_error=4 skipped=11` | `GEN_CPROG PASS target=win/x86_64 seed=1 count=25 same=25 diff=0 refuse=0` | SUCCESS |
| `windows-arm64` | `149766707838` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=110 diff=18 refused=6 ref_error=4 skipped=11` (advisory) | `GEN_CPROG PASS target=win/arm64 seed=1 count=25 same=25 diff=0 refuse=0` | SUCCESS |

## Test Suite
- **6-Target Native `gen-cprog` (Gate #21)**: `seed=1 count=25 same=25 diff=0 refuse=0` on all 6 native targets (`linux-x86_64`, `linux-arm64`, `macos-x86_64`, `macos-arm64`, `windows-x86_64`, `windows-arm64`).
- **P5 T1 Tapebin v1**: **12/12** x86_64 + ARM64 ELF64 checks PASS.
- **P7 S1 `std/safe/`**: **22** P4 S5 contract checks in `cx-pkgs`.
- **Mutation Testing**: **30/30** active non-equivalent mutants killed (`0` survived).
- **Benchmark Timing Guard**: `tools/check-bench-timing.cx` (>5% regression guard).

## Known Limitations
- `tcc` is not installed in the local benchmark environment (`MISSING` in scoreboard).
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
