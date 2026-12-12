# cx v0.5.113

Release date: 2026-12-11
Commit: `c5b9df10782d57b82dc907a857129a6515ca5cb3` -> `<TBD_FINAL_MAIN_SHA>`
Frozen `g3_sha256`: `40c349f1663ee17f2fd4ddd2f76862cbbf67195a8233ade0d8bf4d89a96236f8`
`cx-pkgs` lock (`std.lock.tsv`): `256ec5075a2ec2107fcd8f4c475774bfe529188f`

## Highlights
- **Owner Gate #32 (`check-no-include.cx`, `NO_INCLUDE PASS` + 2 neg controls)**: Enforces zero `#include` directives in `.cx` sources, verified with 2 negative controls and read-only external corpus audit (`INCLUDE_AUDIT`).
- **Bootstrap Pin Gate (`#453` `check-bootstrap-pin.cx`)**: Verified `BOOTSTRAP_PIN_CHECK PASS v0.5.112` with 2 negative controls.
- **Size & Deduplication**:
  - Gate #30 (`tools/size-breakdown.cx`): Enforced APE +6% cumulative ceiling with `APE_SLICES` breakdown.
  - `#439`: ARM64 `MOVN` encoding (-48.8 KB).
  - `#446-r2`: Shared `src/cx_asm_x86_64.cx` (-64.8 KB).
- **Tape Backend & Safety**:
  - `#443`: Pure `tape -> src/` migration plus `src-no-tools` gate.
  - P5 T2: `--via-tape` parity expanded `33 -> 40/179`.
  - P7 S3-INIT (`CXM-E293`): Safety initialization enforcement.
- **C99 Conformance (`156 -> 171 = 170 SAME + 1 REFUSED + 0 STDOUT_DIFF`) & `DIFF_ORACLE 184/0/0`**:
  - Fixed preprocessor `#` stringification whitespace (`macro-indirect-recursion-inhibition.c`), brace-elided unsized struct array `sizeof`, and Batch 8/9 refusals (with 12/12 public releases `v0.5.101..v0.5.112` Known Issues retrofitted).
  - `facts/c99-features.tsv`: 72 subclauses = 61 supported, 4 partial, 7 refused.

## Verification Matrix (`c5b9df10782d57b82dc907a857129a6515ca5cb3`, Run `48761520691` — 6/6 Native Targets + `modsys-p0-bootstrap` `48761520470`)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149902392420` | `ALL_32_CI_GATES_HARD_PASS` | `184/0/0` (`g3_sha256=40c349f1663e`) | `C99_CONFORM 171=170+1+0`, `ALL_32_CI_GATES_HARD_PASS` | PASS |
| `linux-arm64` | `149902392545` | `113 = 109+2+2` (0 diff/crash) | `184 = 178+0+6` (0 diff/skip) | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 0==0` | PASS |
| `macos-x86_64` | `149902392372` | `113 = 111+0+2` (0 diff/crash) | `184 = 175+7+0+2(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 7==7` | PASS |
| `macos-arm64` | `149902392521` | `113 = 109+2+2` (0 diff/crash) | `184 = 172+4+6+2(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 4==4` | PASS |
| `windows-x86_64` | `149902392002` | `113 = 108+2+2+1(skip)` | `184 = 149+18+6+11(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP 11==11` | PASS |
| `windows-arm64` | `149902392502` | `113 = 108+2+2+1(skip)` | `184 = 149+18+6+11(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP 11==11` | PASS |

- `modsys-p0-bootstrap` (`48761520470`, job `149902390864`): `success` (`gcc` & `clang` C-seed -> `g1` -> `g2 == g3`).

## North Star Scoreboard (`release/scoreboard-v0.5.113.md`, median-of-3)
- **D4 Startup (`-run`)**: `cx` 14.9ms cold / 6.8ms warm vs `python3` 20.5/15.6ms, `node` 45.6/42.4ms, `bun` 1.3/0.9ms.
- **D5 Compile (`bench/fib.c`)**: `cx` 17.3ms vs `gcc -O0` 53.5ms, `gcc -O2` 94.4ms, `clang -O2` 125.8ms (`tcc` MISSING).
- **D6 Runtime (`cx` vs `gcc -O2`)**: `fib` 301.6ms vs 67.6ms, `sieve` 1834.6ms vs 1241.1ms, `hash` 1445.7ms vs 392.9ms, `matmul` 696.8ms vs 101.6ms, `qsort` 3713.5ms vs 891.0ms.
- **D12 Self-Compile & Size**: `cx -O2` self-compile 1115.5ms, last self-compiled binary 2,441,370 bytes, installed APE 12,244,112 bytes (`SIZE_BREAKDOWN format=ape text=2413568 data=1536 packed_unaccounted=9822329`).
- **External Corpus `#include` Audit**: `bbt-zgrid` `NOT_PRESENT` (read-only), `moltbaby` `scanned=0 hit_files=0 hit_lines=0`.

## Known Limitations
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
