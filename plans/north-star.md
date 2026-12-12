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
| D7 | Safety | Rust, gcc/clang sanitizers | P7: safe modules statically, check mode dynamically, including on the compiler itself; better design than Rust (P7 sections 1a/1b) | P7 |
| D8 | Portability and packaging | cross toolchains, zig cc | one APE, six native targets, no system toolchain, no network in builds | done, keep |
| D9 | Reproducibility | gcc/clang reproducible builds | byte-identical outputs, self-host g2==g3, cx-pkgs hash locks | done, keep |
| D10 | Developer experience | cargo, go, bun | `cx run/build/check/test`, cx.toml workspaces, diagnostics with stable codes and fixes | P2, P3 |
| D11 | Agent friendliness | all | machine-readable diagnostics, `--fix`, deterministic outputs, fast feedback | P2, P7 |
| D12 | Compiler binary size | tcc, zig cc | measure first; no more than 1% unjustified file-size growth per release | release size budget, P5 |

## 2. Honest position today (v0.5.115)

The [published receipts](../release/notes-v0.5.115.md) are the baseline; the v0.5.116
branch inventory is not a public result.

- D1/D3: C99 conformance is 259/262 SAME, with 3 explicit refusals and no differences.
  The Linux x86_64 differential oracle is 202/202. The
  [Windows oracle baseline](../tests/oracle-diff-baseline.tsv) lists two differences per target:
  both retain `pF_double_format.c` (UCRT NaN formatting); x86_64 also retains
  `pT_unsigned_format_perror.c` (UCRT error text), while ARM64 retains `pT_alignof.c`
  (MinGW long double alignment versus cx binary64 alignment). These results do not prove
  full C99 or POSIX conformance (D2).
- D4/D5/D6: the release reports 0.6 ms native ELF cold `-run`, a 7.9% faster self-compile,
  and an 11.6% faster `matmul` than its previous baseline. These are measured workloads,
  not a general ranking against other compilers.
- D7: keep the static and runtime safety gates; complete dogfooding and module-boundary
  coverage before claiming Rust-level safety.
- D8/D9: the release records six native cells and byte-identical self-hosting from independent
  C seeds. D10/D11 remain ongoing.
- D12: the [published APE](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.115)
  measures 4,883,200 B. Its size is separate from the native ELF cap in the release notes;
  neither measurement attributes bytes to particular compiler components.

## 3. Scoreboard (generated each release)

`tools/scoreboard.cx` produces `release/scoreboard-vX.Y.Z.md` and a short section in the notes:
- D1/D2: feature-map counts per status and target (from P4).
- D3: suite sizes, mutants killed/total, generated-program runs, known wrong values (must be 0).
- D4/D5/D6: `bench/` timings for cx, tcc, gcc -O0/-O2, clang -O0/-O2, bun, python, node on the same
  machine, cold and warm, with the machine and versions recorded. Competitor runs happen on the local
  machine only, from installed tools; missing tools are reported as missing, never estimated.
- D5 also reports cx self-compile wall time: the median of three successful compiles of the same
  compiler inputs with the candidate cx, on the same host, with the target and build command
  recorded. A missing or failed run is not a timing result. This measures a single self-compile,
  not the full self-host fixed-point check.
- D7: bug classes caught statically / by check mode, false-refusal rate, annotation density.
- D12: total file bytes, byte breakdown, and change against the checked-in like-for-like baseline.
  Report the release APE and distinguish any separately measured ELF. Compare with competitors
  only where target, packaging, and build profile are comparable.

"Strongest" is claimed for a dimension only when the scoreboard shows it, with the evidence linked.

## 4. Priority order (unchanged principle: logic-arm stability and tests first)

1. D3 and D1 (tests, conformance) - every release.
2. D2 (libc/POSIX) - with P4 chapter 7.
3. D10/D11 (P2, P3).
4. D5/D4/D6 via P5 (tape), then P6 speed work.
5. D7 via P7.
6. D12 is a release gate from the first measured baseline, not a reason to trade away correctness,
   portability, or safety. Measure before optimizing size or moving code to assembly.

## 5. D12 measurement and release budget

- Run `tools/size-breakdown.cx` on the built compiler artifact before changing it, then measure
  the same artifact kind, target and build profile after the change. Use measured deltas to pick
  work and attribute the result.
- Account for exactly 100% of the on-disk bytes of each ELF or APE input, without double counting
  overlapping section and segment ranges. Report `.text`, `.rodata`, `.data`, embedded std,
  tables, debug, and `unaccounted`. Count embedded std and tables separately only when metadata
  identifies their byte ranges; otherwise leave those bytes unclassified rather than guessing
  their purpose. Put bytes with no auditable classification, including opaque payloads, in
  `unaccounted`. Include `.bss` as zero file bytes and report its memory footprint separately.
- Run `size-breakdown BINARY --check-budget facts/size-baseline.tsv` for the release budget. Reject
  total file-size growth above 1.0% against the comparable baseline unless the baseline is
  explicitly updated with the measured delta and a justification in release review. Do not
  rebase the budget silently. Report changes to `unaccounted` even when total growth is within
  budget; an unexplained shift is not evidence of a component saving.

## 6. Constraints on P5, P7, and assembly

- P5: as tape work separates preprocessing, parsing and typing, IR, and target lowering, make
  those boundaries explicit with `#pragma cx module` and narrow interfaces. Move existing logic
  without changing behavior; keep the C99 oracle usable and the six-target and real-corpus gates
  intact. Do not switch the default ahead of T3.
- P7: once check-mode instrumentation is available, dogfood runtime `--check` on the compiler
  itself. Build an instrumented compiler and run it on compiler inputs, including self-compile,
  rather than only running checked user programs. Keep the normal release build and self-host
  checks separate. Report which native targets were exercised and any check failures or gaps.
- Assembly is permitted only in `cx-pkgs` under `std/`, and only for measured hotspots.
  Demonstrate a reproducible gain over portable C and report its size cost. Retain an independent
  portable C implementation as the reference oracle and test against it with a host C compiler.
  Cover all six native targets with assembly or an explicit C fallback per target, and run the
  same behavioral checks on every target. Require red-first cases and mutation-gate evidence
  that the tests detect broken implementations on both the assembly and fallback paths used.
