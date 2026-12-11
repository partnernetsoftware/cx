# cx Release Roadmap (v0.5.109 -> v0.5.113)

Maintained by: `2:agy-pm` (updated after every release; aligned with `plans/north-star.md` D1-D11, `plans/p5-tape-ir-design.md`, `plans/p7-safety-design.md`, and `plans/test-strategy.md`).

Last updated: 2026-12-11 (post-v0.5.108 release).

## 1. Current Baseline (v0.5.108)

| Dimension | Current verified baseline (v0.5.108) | Key gap to North Star |
|---|---|---|
| D1 C99 language | `C99 56/8/8` (56 supported, 8 partial, 8 refused); `C99_CONFORM 75 = 69 SAME + 6 REFUSED + 0 DIFF`; `TCC_ORACLE 137/104/17/1` | 8 partial + 8 refused C99 clauses; `c99-conform` growing to 100+; ARM64/Windows oracle diffs |
| D2 libc / POSIX | `STD_API 68/72 exports=512`; `win/x86_64` real UCRT `_putenv_s` (`18==18`), `win/arm64` (`18==18`) | 18 Windows + 7 macOS x64 + 4 macOS ARM64 oracle diffs; POSIX subset map not yet published |
| D3 Correctness evidence | `DIFF_ORACLE 157/0/0`; `SYNTAX_MATRIX 114/112/0/2`; `gen-cprog` v4 6/6 native; `check-mutation` 30/30 -> 45/45 in v0.5.109; strict 1:1 diff ratchets on all 6 targets | `Modsys P0 Bootstrap` failed on v0.5.105-v0.5.108 (fixing in v0.5.109); new `-0.0f` boolean conversion bug (`!!(-0.0f)==1`) |
| D4 `-run` speed | Warm `0.6ms` (`bench/fib`) | Measure cold & warm across all 5 `bench/*.c` vs `tcc -run`/bun/python/node |
| D5 Compile speed | `9.8ms` (`bench/fib`) | Track whole-program compile speed across all 5 `bench/*.c` |
| D6 Generated code speed | `bench/fib 163.2ms` (-26.8%); `bench/sieve 1676.0ms` (`1.47x gcc -O2`, under 1.5x!) | Legacy x64 D6 frozen per 2:cc ruling; future D6 moves to P5 Tape lower (T1) and T4 SSA regalloc |
| D7 Safety (P7) | S0/S1 std safe types in `cx-pkgs`; S2 shadow-memory prototype (`5/5 traps + 10/10 valid`) | `spec/safety-model.md` lemmas; S2 wired into `cx run --check`; S3 `#pragma cx safe` |
| D8/D9 Portability & Repro | 1 APE, 6 native targets, `g2==g3`, `std.lock.tsv` hash pin, byte-identical release body check | Add single-source `facts/seed-build.tsv` + all-workflows release gate |
| D10/D11 DX & Agent | `cx run/build/check/test`, `cx.toml`/`cx.lock`, `CXM-*` codes | Machine-readable `--fix`, full diagnostic code table |
| D12 Binary Size (new) | ~11MB APE (`cx.com`), unmeasured breakdown | `v0.5.110` `tools/size-breakdown.cx` (segments/runtime/std/tables/debug) into scoreboard + `<=1%` unjustified growth gate |

## 2. Five-Release Plan (v0.5.109 -> v0.5.113)

### v0.5.109 (In Flight, Target Freeze: 2026-12-11 15:40)
- **Theme**: P0 Seed-Bootstrap Unification + T5 Mutation 45/45 + C99 Batch 4 & `-0.0` Fix + P5 `--via-tape` Vertical Slice
- **North Star**: D1, D3, D5/D6 (P5 T1/T2 foundation), D8/D9
- **Slices & Owners**:
  1. **P0 Seed-Build Single Source of Truth** (`2:agy1`): `facts/seed-build.tsv` + `tools/check-seed-build.cx` (in `facts/prepush-gates.tsv`), delete hand-written `p0_rt_stub.c` in `.github/workflows/modsys-p0-bootstrap.yml`, trigger on `[main, "v0.5.*"]`, plus `PUBLIC_RELEASE_WORKFLOWS` all-workflow gate in `tools/verify-public-release.cx`.
  2. **T5 Mutation Gate 30 -> 45** (`2:ompcdx3` -> `2:agy1`, landed `f22a57a9`): `45/45` killed in 11.3s (`x86_64` 25 + `ARM64` 20).
  3. **C99 Language & Libc** (`2:omp-ultra` + `2:ompcdx3`): `#389` `C99-7.20 <stdlib.h>` (`C99 57/7/8`, landed), `#392-r3` C99 `__func__` + `<math.h>` `NAN`/`INFINITY`/`isnan`/`isinf` (`DIFF_ORACLE 159/0/0`), `#394` `scoreboard.cx` median-of-3 across all 5 `bench/*.c`, `#395` C99 Batch 4 (`75 -> 90` cases), `#391-r2` Batch 3 refused fixes (`90 -> 93` cases), and `-0.0`/`-0.0f` boolean conversion family fix (`!`/`!!`/`(_Bool)`/`if`/`while`/`for`/`?:`/`&&`/`||`, x64+ARM64 + §4 outward push).
  4. **P5 T1/T2 Vertical Slice** (`2:omp-ultra`): `--via-tape` CLI flag (loud `CXM-tape-unsupported` refusal, zero silent fallback) + `src/cx_tape_{front,lower_x64,lower_a64}.cx` + `tools/check-tape-e2e.cx` (10/10 4-way oracle on x64+ARM64 + neg control; default path untouched).
  5. **Production Rollout** (`2:agy2`): `bbt-zgrid` shadow evaluation & gradual rollover `v0.5.103 -> v0.5.108` (keeping `v0.5.101` 24h shadow untouched).
- **Acceptance Targets**: All workflows on freeze commit GREEN (`cx-behav-gate` 6/6 + `modsys-p0-bootstrap` gcc & clang `g2==g3`), `C99 57/7/8`, `C99_CONFORM >= 90` with `0 STDOUT_DIFF`, `CHECK_MUTATION 45/45`, `check-tape-e2e` PASS, `check-seed-build` PASS, `PUBLIC_RELEASE_BODY` + `PUBLIC_RELEASE_WORKFLOWS` PASS.

### v0.5.110 (Next, Target Freeze: +45-60 min after v0.5.109)
- **Theme**: P5 T1/T2 `--via-tape` Coverage Ratchet + C99 `partial -> supported` Push (57 -> 60+) + `spec/safety-model.md`
- **North Star**: D1, D2, D3, D5/D6 (P5 T1/T2), D7 (P7 S2/S3 prep)
- **Slices & Owners**:
  1. **P5 T1/T2 Expansion** (`2:omp-ultra`): Add `facts/tape-refuse-baseline.tsv` 1:1 parity ratchet in CI + runtime `abort()` guard if `--via-tape` ever enters legacy codegen (per `2:cc` ruling #2); expand `cx_tape_front.cx` + `cx_tape_lower_{x64,a64}.cx` (ISA-level code only, reusing existing ELF/Mach-O/PE writers) to pass `>= 50%` of `DIFF_ORACLE` under `--via-tape` on Linux x64+ARM64.
  2. **P7 S2 + `spec/safety-model.md` Review Follow-up** (`2:ompcdx2` / `2:ompcdx3`): Add `2:cc`'s 3 review items to `spec/safety-model.md` (standalone `S3-BORROW` lemma with `MOVE`/`REGION` dependencies, the two §1b theorem statements & proof sketches for Gradual Boundary blame + Rust acceptance-set containment `A_R`, and a `Dependencies:` line on every lemma; implementation order: `SLICE`/`HANDLE`/`NULL`/`INIT` -> `MOVE`+`BORROW` -> `REGION`+`CLEANUP`); merge `--check` shadow-memory into `cx --via-tape --check` (converting prototype `check-tape-safety.cx` into its test suite) and run all 5 trap classes on 6 native CI targets.
  3. **D1/D2 C99 & Windows/macOS Diff Shrink** (`2:ompcdx3` + `2:agy0`): Clear remaining Batch 3/4 `c99-conform` `REFUSED` cases (compound literal file storage, 2D row-pointer param diff, global struct designated init); shrink `win/x86_64` & `win/arm64` diff baselines (`18 -> <= 14`); upgrade 2-3 `C99` `partial -> supported` (`6.7.5.2`, `7.12 <math.h>`).
  4. **D3 Mutation & Fuzzing** (`2:agy0`): Expand `gen-cprog` v5 with floating-point `-0.0`/ternary/union/bitfield generators; `check-mutation` `45 -> 55` killed (covering P5 `--via-tape` & seed-build gates).
  5. **D12 Size & Self-Compile Scoreboard + North Star Sync** (`2:agy1` / `2:ompcdx1`): Update `plans/north-star.md` (add D12 + self-compile time + P5 `#pragma cx module` modularity + P7 compiler `--check` dogfooding + measured-hotspot ASM rules); build `tools/size-breakdown.cx` (breaking down `cx.com` by target segments, runtime, embedded `std`, tables, debug info) + `<=1%` unjustified size-growth ratchet + add `cx self-compile time` to `tools/scoreboard.cx`.
- **Acceptance Targets**: `C99 >= 59/5/8`, `C99_CONFORM >= 93` (`0 DIFF`), `win` diff `<= 14`, `--via-tape` `DIFF_ORACLE >= 80/159` with 0 silent wrong values, `spec/safety-model.md` merged, all workflows GREEN.

### v0.5.111 (Target: Next Release Cycle)
- **Theme**: P5 T1/T2 6-Target Emitter Tables (Mach-O & PE) + `DIFF_ORACLE` / `SYNTAX_MATRIX` Full Parity under `--via-tape`
- **North Star**: D1, D2, D3, D5/D6 (P5 T1/T2), D7 (P7 S2)
- **Slices & Owners**:
  1. **P5 T1/T2 6-Target Lowering** (`2:omp-ultra`): Table-driven Mach-O (`osx/x86_64`, `osx/arm64`) and PE (`win/x86_64`, `win/arm64`) support in `cx_tape_lower_*`; `--via-tape` reaches `>= 90%` `DIFF_ORACLE` + `SYNTAX_MATRIX` + `C99_CONFORM` parity with 0 diffs.
  2. **P7 S2 6-Target `cx run --check`** (`2:ompcdx3`): Run shadow-memory trap tests across all 6 native CI cells; publish `tools/safety-report.cx` baseline over `cx-pkgs` std.
  3. **D1/D2 Conformance** (`2:ompcdx3`): C99 Batch 5 (`93 -> 110` cases); POSIX subset fact table (`facts/posix-features.tsv`); shrink macOS (`7`/`4`) & Windows (`<= 14 -> <= 10`) diff baselines.
  4. **Measured-Hotspot ASM Batch 1 (`cx-pkgs` `std/` + `v0.5.111`, parallel)** (`2:omp-ultra` / `2:ompcdx2`): Profile with `bench` + `perf` first; implement `memcpy`/`memset`/`strlen` ASM in `cx-pkgs` `std/` (strictly per `AGENTS.md §2`: C reference oracle, 6-target coverage or explicit C fallback, mutation-gate coverage; later candidates `memcmp`/`sha256`/`inflate`/`printf` number formatting & hot lower sequences), without crowding out tests or P5.
  5. **Modularity & Dogfooding**: Enforce `#pragma cx module` boundaries across P5 split front-end/lower files (checked by P4 spec checks) and progressively run `cx --via-tape --check` on `cx` compiler's own sources.
- **Acceptance Targets**: `--via-tape` passes `>= 90%` of `DIFF_ORACLE` & `SYNTAX_MATRIX` on 6 targets; `C99 >= 61/3/8`; `cx run --check` green on 6 targets.

### v0.5.112 (Target: T3 Readiness & Soak Gate)
- **Theme**: P5 T2 Exit (`--via-tape` 100% Gate Parity + `REAL_CORPUS` Byte-Identical) -> T3 Soak Candidate
- **North Star**: D3, D5/D6 (P5 T2 -> T3), D7 (P7 S3 prep)
- **Slices & Owners**:
  1. **P5 T2 Exit** (`2:omp-ultra` + `2:ompcdx3`): `facts/tape-refuse-baseline.tsv` reaches `0`; `--via-tape` passes 100% of `DIFF_ORACLE`, `SYNTAX_MATRIX`, `C99_CONFORM`, `TCC_ORACLE`, `REAL_CORPUS` (byte-identical outputs vs default path), and self-host `g2==g3` via `--via-tape`.
  2. **T3 Shadow Soak on `bbt-zgrid`** (`2:agy2`): Compile and run `bbt-zgrid` shadow with `cx --via-tape` against default-path `cx`, verifying byte-identical behavior over 24h soak.
  3. **P4/P7 Prep** (`2:ompcdx3`): Complete `spec/safety-model.md` lemmas for S3 intra-procedural checker; design review with `2:cc` for T4 opset 2 (SSA unbounded vregs) & T5 L2 IR.
- **Acceptance Targets**: `--via-tape` 100% 6-target CI parity (`0` tape refusals, `0` diffs), `REAL_CORPUS` byte-identical, `2:agy2` `--via-tape` shadow running clean.

### v0.5.113 (Target: T3 Default Switch + T4 Start)
- **Theme**: P5 T3 Default Switch (`--via-tape` default, `--legacy-codegen` fallback, gated by `<= 10%` bench median regression vs legacy) + T4 Opset 2 Regalloc
- **North Star**: D4/D5/D6 (P5 T3 -> T4), D7 (P7 S3/S4/S5/S6 foundation)
- **Slices & Owners**:
  1. **P5 T3 Switch (or T4 First if D6 > 10% slower)** (`2:omp-ultra` + `2:agy1`): Per `2:cc` ruling #3, default-switch requires EVERY `bench/*.c` median to be within `10%` of legacy backend (if opset 1 is >10% slower, land T4 opset 2 regalloc BEFORE flipping default!). Once met, flip default compile path to tape (keeping `--legacy-codegen` for 1 full production release); all 6-target CI + `modsys-p0-bootstrap` + `agy2` shadow green.
  2. **P5 T4 Opset 2 Kickoff** (`2:omp-ultra`): Append-only opset 2 (unbounded SSA virtual registers + 8/16/32/64 operand widths) and linear-scan register allocator in tape lower — bringing BOTH x86_64 and ARM64 `bench/*.c` toward `< 1.5x gcc -O2` without duplicating optimizations per backend.
  3. **P7 S3/S4/S5/S6 Staged Rollout (post-T4/T5 L2)**: S3 `#pragma cx safe` intra-procedural checks (moves/borrows/init/null/bounds/exhaustive switch/cleanup) -> S4 CXIF inter-procedural summaries -> S5 threads Send/Sync -> S6 module-by-module migration of `cx-pkgs` std & `agy2`.
- **Acceptance Targets**: Default path is Tape IR with 0 regressions across all 6 native targets + `modsys` + `agy2` production soak; T4 regalloc benchmark baseline published on `release/scoreboard-v0.5.113.md`.

## 2a. P6 Parallel Track: `nn/` Arm Migration & Dual-Product Packaging (`cx.com` / `cx-nn.com`, `cx` symlink)

Product naming rule (owner & 2:cc ruling 2026-12-11):
- **`cx.com`**: Logic arm APE binary (stays `cx.com` with install layout `~/.local/share/cx-lgc/vX/cx.com` for now; rename `cx.com -> cx-lgc.com` is deferred to TBD after `cx-nn.com` ships and both arms stabilize, decided by `2:cc`).
- **`cx-nn.com`**: NN arm APE binary (published as `experimental` asset after N0 `nn-regen` green + N1 tape cross-check, installed at `~/.local/share/cx-nn/vX/cx-nn.com`; never becomes default until passing all hard gates).
- **Default entry (`cx` symlink)**: `~/.local/bin/cx` symlink decides the default arm; `tools/post-release.cx` manages symlink switching under the same quality gates.

Dedicated 1-person track (`2:ompcdx3`) running in parallel with P5 (zero edits to `src/` or default compile path):

| Phase | Target | Owner | Content & Exit Criterion |
|---|---|---|---|
| **N0** | `v0.5.110`-`v0.5.111` (start 15:30, Gate ETA 16:15) | `2:ompcdx3` | Migrate authoritative `nn` arm sources (`exec/facts`, `seed`, `flownet`, generators per `unisacc-nn-arm-inventory.md`) from `~/repos/unisacc` via `git archive` into `cx/nn/` (no weight binaries in git); deterministically regenerate `weights`/`kernel` byte-identical to existing `unisacc` artifacts; add CI gate `nn-regen` (`tools/check-nn-regen.cx`). |
| **N1** | `v0.5.111`-`v0.5.112` | `2:ompcdx3` | `nn` front-end (`e2`/`e1`/`e3`) emits tape on `tests/oracle` & `tests/c99-conform` inputs, cross-checked against logic-arm T2 canonical tape text; every diff tracked 1:1 in a shrinking baseline table. |
| **N2** | Post-T3 (`v0.5.113`+) | `2:ompcdx3` + `2:omp-ultra` | Same canonical tape lowered by BOTH logic lower and `nn` lower -> 6-target behavioral oracle parity. |
| **N3** | Post-T4 | `2:agy-pm` + `2:cc` | Compare logic arm vs `nn` arm on `scoreboard` D4/D6 — faster arm becomes default ("two parallel products, best one wins"). |

## 3. Risks & Mitigations

| Risk | Severity | Early Signal | Mitigation |
|---|---|---|---|
| **Slow lane on P5 T2 front-end extraction** (15k-line single-pass `cx_codegen_x86_64.cx`) | High | `--via-tape` `DIFF_ORACLE` coverage stalls below 50% in v0.5.110 | Build incrementally with strict `facts/tape-refuse-baseline.tsv` 1:1 ratchet; never rewrite blindly; cross-check tape output against existing `cx` oracle on every slice. |
| **Temporary D6 slowdown during P5 T3 soak** (opset 1 has 8 virtual regs, 64-bit) | Medium | `bench/sieve` or `bench/fib` regresses > 1.5x gcc -O2 under `--via-tape` | Measure both paths on `scoreboard.cx` (median-of-3); get `2:cc` ruling in advance; accelerate T4 opset 2 regalloc immediately after T3. |
| **GitHub Actions CI queue / CDN download latency** (observed `cx.com` Step-4 download taking 7-8 min; macOS runner queue) | Medium | Step-4 approaches 10-min SLA or macOS runner queues > 10 min | Start Step-4 download immediately on `cx-ape-matrix` completion; verify all workflows via `gh run list --commit <SHA>` before Freeze GO; keep `PUBLIC_RELEASE_WORKFLOWS` automated. |
| **Hidden workflow drift** (lesson from `modsys-p0-bootstrap` failing 4x on `main` only) | High | A workflow triggers only on `main` or duplicates a build recipe | Single source of truth `facts/seed-build.tsv` + `tools/check-seed-build.cx`; trigger all gating workflows on `[main, "v0.5.*"]`; enforce all-workflows-green in Freeze GO and `verify-public-release.cx`. |
| **P7 S3 false refusals blocking adoption** | Medium | False-refusal count > 0 on `cx-pkgs` std or `agy2` corpus | Follow `plans/p7-safety-design.md §1a/1b` strictly: lemma in `spec/safety-model.md` first, red-first tests, corpus false-refusal count == 0 before promoting warning -> refusal. |
| **Worker bandwidth / 2 paused slots (`ompcdx1`/`ompcdx2`)** | Low | Queue depth > 3 waves waiting on `omp-ultra` or `ompcdx3` | Maintain 2 pre-scoped ready tasks per active worker on `/tmp/agy-pm-board.tsv`; keep patches disjoint by file path so `2:agy1` folds with 0 `.rej`. |
