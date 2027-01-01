# Test strategy and TDD for cx

Status: owner direction 2026-12-11 ("the test suite plus TDD is what makes cx.com evolve"), written by
cc. Commit as `plans/test-strategy.md`; add the TDD rules to `AGENTS.md` section 3 and the suite
targets to `prd.md` section 4 in the same commit. This plan has priority over feature work whenever
they compete for the same person.

## 1. TDD rules (enforced, not advice)

- T1 Every compiler change starts with a test that fails on the current compiler. The commit (or the
  wave manifest) records the red run (case, compiler hash, observed vs expected) and the green run.
- T2 Every bug fix adds the whole family, not one case: the construct crossed with its contexts
  (local/global/static/member/pointer/array, sizes, signedness, targets). Families live in the
  syntax-matrix generator or an oracle generator, not as hand-copied files.
- T3 Every new feature lands with its P4 feature-map row (C99 or CX clause) moving status only when
  tagged tests prove it on all six targets.
- T4 No test is weakened to get green. A failing test is changed only when the test itself is wrong,
  and the commit shows the reference compiler output that proves it.
- T5 A test that cannot fail is not a test: the mutation gate must keep killing every live mutant;
  each new suite adds at least one mutant that only it kills.

## 2. Suite architecture

| Layer | What it proves | Today | Target |
|---|---|---|---|
| Differential oracle vs cc | behaviour equals cc on defined C | 146 cases | 400 by v0.5.108 (unisacc imports, every fixed bug) |
| Syntax matrix (generated families) | construct x context x target | 111 per target | 300 per target by v0.5.108 |
| Feature map (P4) | which C99/CX parts are proven where | ch.6 48 rows | ch.6 and ch.7 complete, 0 rows without tests |
| Third-party suites | independent tests | TCC 137 (104 same) | TCC same rising each release; add one more C suite (e.g. c-testsuite) |
| Conform (libc/syscalls/errno/signals) | runtime library per OS | 49 | every std API row (P4 S5) has a conform case |
| Generated programs (fuzz) | finds bugs nobody wrote a test for | none | `tools/gen-cprog.cx`: random well-defined C programs (no UB by construction), compared vs cc on six targets; every finding becomes a matrix family |
| Metamorphic | consistency inside cx | none | same program via `-run`, `build`, `--via-tape` (P5), and per target must agree |
| Real users (sandboxed) | what production relies on | 28 | all agy2 and moltbaby programs compile; offline self-tests run; empty HOME, no network |
| Shadow before switch | production behaviour | per release | every agy2 upgrade gated by byte-identical shadow cycles |
| Self-host and bootstrap | compiler identity | g2==g3, two old releases against each other, 6-target cross gen | unchanged |
| Mutation | the tests can fail | 6 mutants | 30 mutants spread over parser, typing, codegen, ABI, libc; all killed |
| Performance | no speed regressions | none | `bench/` timed every release; a slowdown over 5 percent blocks unless justified |

## 3. Process

- Every wave report lists: new red-first cases (count), families added, feature-map rows moved,
  mutants killed/total, generated-program runs and findings.
- Every release note carries a generated "Test suite" section with those numbers and the delta from
  the previous release. A release whose suite did not grow needs a sentence explaining why.
- Fuzz runs continuously on the local machine within the 90 s per command limit (batches), and each
  native CI run executes a fixed seed range so findings are reproducible by seed.
- The verifier role (agy0) owns suite health: parity lines, baseline tables shrinking, no skip or
  refuse added without a row and a reason.

## 4. First steps (v0.5.104 to v0.5.106)

1. Write `plans/test-strategy.md`, add T1-T5 to AGENTS.md, add the table above to prd.md (v0.5.104).
2. Wave manifest gains columns: red-run evidence, family id, feature-map ids (v0.5.104).
3. `tools/gen-cprog.cx` first version: integer expressions, control flow, structs, arrays; seeds in
   CI; findings feed the matrix (v0.5.105).
4. Mutation set to 30 mutants with a kill matrix per suite (v0.5.105).
5. `bench/` timing gate with recorded baselines per target (v0.5.106).
6. Import c-testsuite or a comparable public C suite into `tests/` with a refuse/skip table (v0.5.106).
