# cx v0.5.109

Release date: 2026-12-11
Commit: `021d9a597d4adf16ebc3b2bb80f2df9b8b936c6b` (Wave 4 FINAL FREEZE CANDIDATE -> `<TBD_FINAL_MAIN_SHA>`)
`cx-pkgs` lock (`std.lock.tsv`): `5945374720d3`

## Highlights
- **P0 C-Seed Bootstrap Fix (`facts/seed-build.tsv`)**: Resolved the `unisa_sha256_hex` link failure in C-seed builds (`modsys-p0-bootstrap.yml` GREEN), closing the `v0.5.105..v0.5.108` C-seed bootstrap Known Issue.
- **Release Gate Hardening (`PUBLIC_RELEASE_WORKFLOWS` + `PUBLIC_RELEASE_BODY`)**: Fixed `gh release view --jq .body` trailing-newline comparison in `tools/verify-public-release.cx` and wired `PUBLIC_RELEASE_WORKFLOWS` verification.
- **Negative-Zero Boolean Fix (`-0.0f` / `-0.0`)**: Fixed x86_64 logical negation (`!`, `!!`) and boolean conditions (`if`) on negative floating-point zero (closing the `v0.5.101..v0.5.108` Known Issue).
- **C99 Coverage (`57/7/8`) & Conformance (`93=90+3+0`)**: Upgraded `C99-7.20` (`<stdlib.h>`), added `__func__` and `<math.h>` improvements, and expanded `tests/c99-conform/` to **93** cases (`90` SAME, `3` expected REFUSED, `0` DIFF).
- **Mutation Testing (`T5`, 45/45)**: Expanded active non-equivalent mutation suite to **45/45** killed (`0` survived).
- **P5 `--via-tape` Vertical Slice & Roadmap**: Landed initial `--via-tape` end-to-end vertical slice, `plans/roadmap.md`, and median-of-3 `release/scoreboard-v0.5.109.md`.

## North Star Scoreboard Highlights (Self-Hosted `v0.5.109 g3`, Linux x86_64, median-of-3)
Full table in `release/scoreboard-v0.5.109.md` (`tcc` is `MISSING`):
- **D4 Script Startup (`-run` cold / warm)**: `cx -run` **3.3 ms / 0.6 ms** vs `bun` **1.0 / 0.8 ms**, `python3` **18.1 / 21.2 ms**, `node` **39.9 / 35.3 ms**.
- **D5 Compile Speed (`bench/fib.c`)**: `cx` **7.1 ms** vs `gcc -O0` **46.3 ms** (6.5x faster), `gcc -O2` **93.8 ms** (13.2x faster), `clang -O2` **111.9 ms** (15.8x faster).
- **D6 Benchmark Runtime**: `fib` **167.6 ms** (vs `gcc -O2` 63.2 ms), `sieve` **1714.3 ms** (vs 1185.6 ms), `hash` **1299.3 ms** (vs 389.5 ms), `matmul` **643.0 ms** (vs 101.7 ms), `qsort` **3532.5 ms** (vs 857.9 ms).

## Verification Matrix (Wave 4 `021d9a597d4a`, Run `48737021370` — 6/6 Native Targets SUCCESS + `modsys-p0-bootstrap` `48737021385` SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149819827719` | `total=114 same=112 refuse=0 expected_refuse=2 runtime_diff=0` | `same=161 diff=0 refused=0` | All 29 CI gates PASS (incl. `seed-build`, `post-release`, `tape-e2e`, `gen-cprog`, `c99-conform` `93=90+3+0`) | SUCCESS |
| `linux-arm64` | `149819827898` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=155 diff=0 refused=6 ref_error=0 skipped=0` | `ORACLE_DIFF_RATCHET 0==0`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-x86_64` | `149819827591` | `total=113 same=111 refuse=0 expected_refuse=2 runtime_diff=0` | `same=152 diff=7 refused=0 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 7==7`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-arm64` | `149819827096` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=149 diff=4 refused=6 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 4==4`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-x86_64` | `149819827879` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=126 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-arm64` | `149819827647` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=126 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |

## Known Limitations
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.
- Build workflow definition sourced from `v0.5.110` (`4e748027cb73`) reading `src/selfhost-sources.txt` against frozen tag `v0.5.109` (`fb62d6c2e482`).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
