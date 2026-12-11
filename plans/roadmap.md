# cx Release Roadmap (v0.5.112 -> v0.5.116)

Maintained by: `2:agy-pm` (updated after every release; aligned with `plans/north-star.md` D1-D12, `plans/p5-tape-ir-design.md`, `plans/p7-safety-design.md`, and `plans/test-strategy.md`).

Last updated: 2026-12-11 (post-v0.5.111 release).

## 1. Current Verified Baseline (v0.5.111)

| Dimension | Verified baseline (v0.5.111, `a8b60f813670`) | Key gap to North Star |
|---|---|---|
| D1 C99 language | `C99 60/4/8` (`+7.20 <stdlib.h>`, `+7.12 <math.h>`, `+6.7.2.1`, `+6.2.7`); `C99_CONFORM 123 = 120 SAME + 3 REFUSED + 0 DIFF`; `TCC_ORACLE 137/104/17/1` | 4 partial + 8 refused C99 clauses; Batches 7/8 uncovered 5 new silent wrong values (2 already fixed in `#429`, 3 in Batch 8 queued for v0.5.112) |
| D2 libc / POSIX | `STD_API 68/72 exports=512`; `facts/posix-features.tsv` (22 rows/6 targets) + `check-posix-features.cx`; `tools/cxroot.tsv` + `#pragma cx use json.json` | 18 Windows + 7 macOS x64 + 4 macOS ARM64 oracle diffs; `memchr`/`strlen`/`strcmp`/`memcmp` currently emitted as inline byte loops in legacy codegen |
| D3 Correctness evidence | `DIFF_ORACLE 171/0/0` (6/6 native green); `SYNTAX_MATRIX 114/112/0/2`; `gen-cprog` v5 25/25 on all 6 targets; `check-mutation` 45/45 -> 55/55 in v0.5.112 Wave 1; `ALL_31_CI_GATES_HARD_PASS` | Continue C99 Conformance Batches 7-10 (`123 -> 160+`); shrink cross-OS diff baselines |
| D4 `-run` speed | `cx -run` 2.7ms cold / 0.8ms warm (`bench/fib`, vs bun 0.9/1.1, python3 24.9/20.0, node 98.6/65.9) | Maintain `< 1ms` warm across all 5 `bench/*.c` |
| D5 Compile speed | `cx` 7.0ms (`bench/fib`, vs gcc -O0 79.2, gcc -O2 115.8, clang -O2 122.4) | Track whole-program compile speed across all 5 `bench/*.c` |
| D6 Generated code speed | Legacy x64 D6 frozen per 2:cc ruling; `fib 255.1ms`, `sieve 2596.3ms`, `hash 2202.9ms`, `matmul 852.3ms`, `qsort 4980.0ms` | Future D6 lives in P5 Tape lower (T1/T2) + T4 SSA regalloc (and calling `cx-pkgs` ASM `std/` instead of legacy inline byte loops) |
| D7 Safety (P7) | `spec/safety-model.md` (8 lemmas + `S3-BORROW` + 2 §1b theorems + 11 `Dependencies`); S2 `cx --via-tape --check` (`#427`, 11/11 traps + 12/12 valid x64+ARM64) & S3 `#pragma cx safe` (`#430`, 54 refusals) ready for v0.5.112 | Land S2 + S3 (`S3-SWITCH`/`S3-NULL`/`S3-INIT`) in v0.5.112; S3-SLICE/HANDLE/MOVE/BORROW in v0.5.113-114 |
| D8/D9 Portability & Repro | 1 APE, 6 native targets, `g2==g3`, `std.lock.tsv`, `facts/seed-build.tsv` + `check-seed-build.cx`, `tools/post-release.cx` end-to-end (upgrading download to `curl -C -` `<=85s x5`) | 100% automated `tools/post-release.cx` closeout on every release |
| D10/D11 DX & Agent | `cx run/build/check/test`, `cx.toml`/`cx.lock`, `CXM-*` codes | Machine-readable `--fix`, full diagnostic code table |
| D12 Binary Size & Self-Compile | `tools/size-breakdown.cx` + Gate #30 `<=1%` budget; v0.5.111 g3 ELF 2,349,065 B; self-compile `-O2` median-of-3 `919.3ms` | Annotate transition growth with reclamation milestone (P5 T3 legacy removal); `#pragma cx module` split pilot |

## 2. Five-Release Plan (v0.5.112 -> v0.5.116)

### v0.5.112 (In Flight)
- **Theme**: C99 61/4/7 + `126 -> 156` Conformance + P5 T2 Octal Fix & Expansion + P6 N2 15-Row Attribution + P7 S2 (`--via-tape --check`) & S3 (`#pragma cx safe`) + T5 Mutation 55/55
- **North Star**: D1, D3, D5/D6 (P5 T2), D7 (P7 S2/S3), D8/D9 (`post-release.cx` `curl -C -` `<=85s x5`), D12
- **Key Slices**:
  1. **Wave 1**: `#425` `C99-7.9 <iso646.h>` (`C99 61/4/7`), `#403-r3` (`C99_CONFORM 126/126 ZERO BASELINE`), `#423-r2` (`CHECK_MUTATION 55/55 KILLED` in 16.9s), parallel `tools/scoreboard.cx` (35s limit unchanged), `tools/post-release.cx` `curl -C -` chunked resume (`<=85s`, max 5 chunks, byte-growth check).
  2. **Wave 2**: `#428`+`#429` C99 Batch 7 + dual-backend fix for `sizeof(0x1p0F)` & unary `+d` + Batch 7 2 REFUSED fixes (`141/141`), `#431` P6 N2 (`tools/check-nn-lower-parity.cx` + 15 `BOTH_DIFF` behavioral attribution: 28 `BEHAV_BOTH_SAME_STRUCT_DIFF`, 2 `LOGIC_BUG` `radix-case-octal.c`, 0 `NN_BUG`), P5 T2 Slice 5 (`19 -> 50+` `DIFF_ORACLE` + octal `:478`/`:1135` P0 fix + whole radix family).
  3. **Wave 3**: `#427-r2` P7 S2 (`cx --via-tape --check`, 11/11 traps + 12/12 valid x64+ARM64), `#430` P7 S3 (`#pragma cx safe` + `S3-SWITCH`/`S3-NULL` + `A64_MAX_STRUCTS 64->128`) + `S3-INIT` (`CXM-E293`), C99 Batch 8 (+15 -> 156) + root-cause fixes for its 3 silent wrong values (mixed-float compound assignment, narrow signed `switch`, unsigned `switch` middle `default`).

### v0.5.113
- **Theme**: P5 T2 `>= 50%` `DIFF_ORACLE` + 6-Target Emitter Tables (Mach-O/PE) + P7 `S3-SLICE`/`S3-HANDLE` + C99 `62+/2/8`
- **Key Slices**: P5 T2 `--via-tape` crossing `>= 85/171` `DIFF_ORACLE` on x64+ARM64 + Mach-O/PE Tape lowering; P7 `S3-SLICE`/`S3-HANDLE` static checks; C99 `6.4.4.2` floating constants (`partial -> supported`) + C99 Batch 9 (`156 -> 171`); Windows/macOS diff baseline shrink (`win 18 -> <=14`).

### v0.5.114
- **Theme**: P5 T2 `>= 80%` `DIFF_ORACLE` + P5 T4 SSA Register Allocator Pilot + P7 `S3-MOVE`/`S3-BORROW` + `cx-pkgs` ASM Batch 1
- **Key Slices**: Tape SSA regalloc pilot targeting `<= 10%` of legacy `bench/` medians (prerequisite for T3 default switch per 2:cc ruling); `cx-pkgs` SSE2/NEON `memchr`/`strlen`/`strcmp`/`memcmp` called from Tape lower; P7 `S3-MOVE` + `S3-BORROW` (Rust `E0499` parity).

### v0.5.115
- **Theme**: P5 T3 Default Backend Switch Gate + P6 `cx-nn.com` Experimental Packaging + D12 Size Reclamation
- **Key Slices**: Prove `--via-tape` `100%` `DIFF_ORACLE`/`SYNTAX_MATRIX`/`C99_CONFORM`/`REAL_CORPUS` + `<= 10%` `bench/` medians across all 6 native targets; retire legacy x64/ARM64 codegen to reclaim D12 binary size; P6 N3 `cx-nn.com` experimental build in `~/.local/share/cx-nn/vX/`.

### v0.5.116
- **Theme**: P7 `S3-REGION`/`S3-CLEANUP` + P8 CXC Container (S1) + Compiler Self-Dogfooding (`--check`) + Full C99/POSIX Scoreboard Push
- **Key Slices**: Complete P7 S3 static safety suite; P8 CXC Container (S1 v0.5.116, see `plans/p8-cxc-container.md`); run `cx --via-tape --check` on `cx` compiler self-host build; D12 `#pragma cx module` compiler modularization.
