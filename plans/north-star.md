# North star: the strongest C99 + POSIX compiler, including `-run`

Owner direction 2026-12-11. Commit as `plans/north-star.md`; replace the goal list in `prd.md`
section 1 with section 1 of this file. Every P-plan states which dimension below it advances.

## 1. Definition of "strongest" (each dimension measured against named competitors)

| # | Dimension | Competitors | cx target | Plan |
|---|---|---|---|---|
| D1 | C99 language conformance, proven per clause on six targets | gcc, clang, tcc | every C99 clause 6 row `supported` with tagged tests on all six targets | P4, test strategy |
| D2 | POSIX + C library conformance on Linux, macOS and Windows from one binary | glibc/musl, Apple libc, MinGW/UCRT | every C99 clause 7 header and the POSIX subset we claim: same results as the native libc on each OS | P4 ch.7, conform |
| D3 | Correctness evidence | gcc/clang test suites | differential vs cc, generated programs, mutation gate, third-party suites; zero known silent wrong values in a release | test strategy |
| D4 | `-run` speed (cold and warm) | tcc -run, bun, python, node | warm start and edit-run loop faster than tcc -run and bun on `bench/` and real tools | P5 T4, P6 |
| D5 | Compile speed | tcc, gcc -O0, clang -O0 | at least tcc-class compile speed for whole programs | P5 |
| D6 | Generated code speed | gcc -O2, clang -O2 | within 1.5x of gcc -O2 on `bench/` by T5; never slower than tcc | P5 T4/T5 |
| D7 | Safety | Rust, gcc/clang sanitizers | P7: safe modules statically, check mode dynamically, better design than Rust (section 1a/1b) | P7 |
| D8 | Portability and packaging | cross toolchains, zig cc | one APE, six native targets, no system toolchain, no network in builds | done, keep |
| D9 | Reproducibility | gcc/clang reproducible builds | byte-identical outputs, self-host g2==g3, cx-pkgs hash locks | done, keep |
| D10 | Developer experience | cargo, go, bun | `cx run/build/check/test`, cx.toml workspaces, diagnostics with stable codes and fixes | P2, P3 |
| D11 | Agent friendliness | all | machine-readable diagnostics, `--fix`, deterministic outputs, fast feedback | P2, P7 |

## 2. Honest position today (v0.5.103)

- Ahead or level: D8, D9; D3 process is strong and growing.
- Behind: D1 (TCC 104/137, refusal baselines still non-empty on arm64), D2 (partial libc, POSIX subset
  not yet listed), D4/D5/D6 (no measurement yet; no IR, no optimisation), D7 (two static checks,
  x86_64-only bounds checks).
- Not started: published comparison table.

## 3. Scoreboard (generated each release)

`tools/scoreboard.cx` produces `release/scoreboard-vX.Y.Z.md` and a short section in the notes:
- D1/D2: feature-map counts per status and target (from P4).
- D3: suite sizes, mutants killed/total, generated-program runs, known wrong values (must be 0).
- D4/D5/D6: `bench/` timings for cx, tcc, gcc -O0/-O2, clang -O0/-O2, bun, python, node on the same
  machine, cold and warm, with the machine and versions recorded. Competitor runs happen on the local
  machine only, from installed tools; missing tools are reported as missing, never estimated.
- D7: bug classes caught statically / by check mode, false-refusal rate, annotation density.

"Strongest" is claimed for a dimension only when the scoreboard shows it, with the evidence linked.

## 4. Priority order (unchanged principle: logic-arm stability and tests first)

1. D3 and D1 (tests, conformance) - every release.
2. D2 (libc/POSIX) - with P4 chapter 7.
3. D10/D11 (P2, P3).
4. D5/D4/D6 via P5 (tape), then P6 speed work.
5. D7 via P7.
