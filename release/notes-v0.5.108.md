# cx v0.5.108

Release date: 2026-12-11
Commit: `c4ae95082571cba0e033dc6a41372469e48cd6df` (Wave 6 FINAL FREEZE CANDIDATE -> `<TBD_FINAL_MAIN_SHA>`)
`cx-pkgs` lock (`std.lock.tsv`): `5945374720d3`

## Highlights
- **Windows `setenv`/`unsetenv` (`_putenv_s`) & Windows ABI Alignment (`#376-r2`)**: Implemented real `_putenv_s` support for `setenv`/`unsetenv` on Windows x86_64 (resolving the `v0.5.98..v0.5.107` no-op Known Issue) and aligned Windows bitfield/ABI handling, shrinking `win/x86_64` `DIFF_ORACLE` diff baseline `20 -> 18` and `win/arm64` `19 -> 18` with strict `ORACLE_DIFF_RATCHET 18==18 PASS` and `WIN_SKIP_RATCHET 11==11` on both Windows targets.
- **C99 Conformance Batch 3 & 3 Silent Wrong-Value Fixes (`#377`/`#387`)**: Expanded `tests/c99-conform/` to **75** cases (`69` SAME, `6` expected REFUSED, `0` DIFF) and fixed all 3 Batch 3 silent wrong values (`file-tentative-linkage.c`, `shift-width-boundaries.c`, `sizeof-string-embedded-nul.c`; Known Issues retrofitted on `v0.5.101..v0.5.107`, 7/7 verified).
- **C99-7.23 `<time.h>` (`#375`)**: Upgraded `facts/c99-features.tsv` to **56/8/8** (`supported=56`, `partial=8`, `refused=8`).
- **D6 Runtime Speedup (`#379`/`#380`/`#386`) & x86_64 Union Packing**: x86_64 codegen optimizations + `8B -> 4B` union packing (`release/scoreboard-v0.5.108.md`, `facts/bench-baseline.tsv`), plus ARM64 union re-select fix and structural release-notes sync fix.

## Verification Matrix (Wave 6 `c4ae95082571`, Run `48731627675` — 6/6 Native Targets SUCCESS)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149802083983` | `total=114 same=112 refuse=0 expected_refuse=2 runtime_diff=0` | `same=157 diff=0 refused=0` | `gen-cprog PASS`, `c99-conform PASS` (`75=69+6+0`) | SUCCESS |
| `linux-arm64` | `149802084050` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=151 diff=0 refused=6 ref_error=0 skipped=0` | `ORACLE_DIFF_RATCHET 0==0`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-x86_64` | `149802083974` | `total=113 same=111 refuse=0 expected_refuse=2 runtime_diff=0` | `same=148 diff=7 refused=0 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 7==7`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `macos-arm64` | `149802083651` | `total=113 same=109 refuse=2 expected_refuse=2 runtime_diff=0` | `same=145 diff=4 refused=6 ref_error=0 skipped=2` | `ORACLE_DIFF_RATCHET 4==4`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-x86_64` | `149802084086` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=122 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |
| `windows-arm64` | `149802084236` | `total=113 same=108 refuse=2 expected_refuse=2 runtime_diff=0 skipped=1` | `same=122 diff=18 refused=6 ref_error=0 skipped=11` | `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP_RATCHET 11==11`, `GEN_CPROG PASS 25/0/0` | SUCCESS |

## Known Limitations
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.
- Building from the C seed with gcc/clang fails at link (`unisa_sha256_hex`); use the released APE (fixed in v0.5.109).
- On x86_64, negative floating-point zero (`-0.0f` / `-0.0`) evaluates as truthy in logical negation (`!`, `!!`) and boolean conditions (`if`); arm64 is unaffected (fixed in v0.5.109).
- On arm64, converting a negative floating-point value to `_Bool` (e.g. `(_Bool)(-1.0f)` / `(_Bool)(-1.0)`) evaluates to `0` instead of `1`; x86_64 is unaffected (fixed in v0.5.109).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
