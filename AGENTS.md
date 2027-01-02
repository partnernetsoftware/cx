# AGENTS.md — rules for every agent working in this repository

> Writing cx programs or changing std/pkgs rather than the compiler? Read cx-pkgs docs/AGENT-GUIDE.md first (section 0 gets you running in 5 minutes). This file is the rules for compiler work only.

Read this file and `prd.md` before any work. Each rule exists because it was broken before.
When a rule says "checked by", that check must stay green; if the check does not exist yet,
building it is part of the next version. A rule without a check is a defect in this file.

Owner language: replies to the owner in Chinese; commit messages, release notes, README and this
file in English. No emoji, no circled numbers, arrows written as `->`.

No new commit (message, trailers, author, committer, added lines, names of new files) and no title or body of a pull
request or issue carries the word that `tools/check-wording.cx` refuses, in any letter case. Nothing new is exempt; a
tool that needs the word writes it in two parts. History, tags, `archive/` and published notes are not rewritten. Checked by: `wording`,
`tools/prepush-guard.cx` and `.github/workflows/pr-wording.yml`.

## 1. Where you may work (hard rule)

- Only two places: the shared checkout `~/repos/cx` (branch `main`) and the version worktree
  `~/repos/cx/.worktrees/vX.Y.Z` on branch `vX.Y.Z`.
- Never `git clone` or `git init` a cx copy anywhere else (`/tmp`, `~/.cache`, `~/work`, ...).
  Never create per-task branches or worktrees (`tmp-*`, `track-*`, `cx-v102-arm64-*`, ...).
  Several agents share one version worktree; split work by file paths; the integrator lands
  same-file changes one at a time. Read-only snapshots: `git archive REV | tar -x -C "$(mktemp -d)"`.
- Do not start the next version early in a scratch copy. Open `.worktrees/vX.Y.Z` when the
  branch is created. One thing may be prepared before that: a patch for an item that stands in the
  scope page of the next version and that the orchestrator gave to one seat. It is made in a
  read-only snapshot as above, without `.git`, and handed over in `~/.cache/cx-review/` with its base
  commit, SHA256SUMS and what was run. It is not pushed and does not count as done: on the version branch it is
  joined, reviewed again where it changed, and passes every gate. Work on the current version goes first.
- `main` receives only version merges at release and release-note fixes under `release/`.
- On the shared checkout never use `git stash`, `git reset`, `git clean`, `git checkout -- PATH`
  on paths you did not change.
- Patrol tool: `tools/check-workspace.cx` checks that version worktrees stay under
  `.worktrees/v*` (the former place is valid until those worktrees have moved) and detects stray cx repositories under `/tmp` and `~/.cache`.
  Run it in every orchestrator patrol; registration in the prepush gate table is separate.

## 2. Libraries live in cx-pkgs, never in cx (hard rule)

- `std/` (compiled into `cx.com`) and `pkgs/` (extensions) are owned by
  `partnernetsoftware/cx-pkgs`. A library change is a cx-pkgs commit first, with its own test,
  pushed and green there; cx then moves its single pin to that cx-pkgs commit.
- cx keeps no hand-maintained copy of library sources; generated build artifacts are derived from the pin.
  Local development tools read `$CX_PKGS` (default `~/repos/cx-pkgs`) and refuse a dirty checkout
  or a HEAD different from the pin. CI checks out cx-pkgs at that exact commit.
- Checked by: the pin check in the build tools and the CI cx-pkgs checkout step.
- Layered freeze alignment (`company-dev-hub/docs/products/cx-freeze-spec.md` v1.5): base
  sealing (F3/F4) requires the 8-capability complete basis to pass its 6-target probe suite
  (target `v0.5.140` for full F5/F6/F8/F9 freeze); during the pre-`v0.5.140` breaking window,
  only `agy2` (`bbt-zgrid`) is protected; for macOS cx refuses a raw
  `__syscall*` that a program writes itself, by design: use `std` `sys.*`.

## 3. Tests are the product's quality; do not bend them

- Never delete or weaken an assertion, never remove a time limit, never edit a test so that the
  compiler passes. A failing test is a compiler bug until proven otherwise.
- Every new regression test is red on the unfixed compiler first, then green.
- Skips and refusals live in tables (`tests/win-skip-baseline.tsv`,
  `tests/syntax-refuse-baseline.tsv`, `tests/oracle-refuse-baseline.tsv`,
  `tests/oracle-diff-baseline.tsv`). The actual set equals the table one-to-one; tables only
  shrink unless the commit message gives the reason.
  `facts/tape-refuse-baseline.tsv` and `tests/oracle-refuse-baseline.tsv` take a row only for a test that the
  previous release does not have, with one line for it in `facts/no-test-shrink-triage-v*.tsv`. Checked by:
  `no-test-shrink` (columns: `takes_new_rows` in `tools/check-no-test-shrink.cx`).
- Report counts with denominators. "All pass" requires ran == expected (parity line).
- Undefined or unspecified C behaviour is not a target; do not imitate GCC on UB.
- Untested is never PASS. arm64 and per-OS evidence comes from native CI only; QEMU is debugging
  evidence. A changed candidate is re-verified; evidence never carries over to a new commit.
- Tests running real-user programs must run in a credential-free, network-isolated sandbox (empty
  HOME, cleared proxy env, network namespace or refuse).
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

## 4. A wrong value is pushed outward in the same round

For every silent wrong value or crash, the same round also:
1. measures the public releases and adds an English Known issue to every hit release;
2. checks real users (agy2 `bbt-zgrid` and everything it links, the moltbaby corpus);
3. adds the whole family of the construct to the syntax-matrix or oracle generator;
4. checks the other targets and OSes (x86_64/arm64 x Linux/macOS/Windows).

## 5. Gates

- Before every push to `vX.Y.Z`: `tools/prepush-gates.cx` over `facts/prepush-gates.tsv` (the same
  table CI uses): self-host g2==g3, two old releases against each other (`ddc`), 6-target cross gen, diff oracle,
  syntax matrix, TCC oracle, real corpus, moltbaby compile sweep, conform, std pin, ratchets,
  tool caps. One command window is 90 s; split or parallelise, never raise the limit.
- The same gates run before every push to `lane/**`, on the joined tree: all rows of the `ci` layer that Linux x86_64 can judge, and every mutant of each
  check that the train changes, not only the new ones. A seat that waits may run them while another seat joins the train. Measured from 2026-12-31 to
  2027-01-02: 14 of 23 red lane pushes were red on Linux x86_64 as well.
- Also required before every push, outside the shared CI/full window:
  `timeout 90s sh "$BOOT" -run tools/prepush-gates.cx -- --mode=tape-selfhost "$BOOT"`
  with the absolute pinned bootstrap, locked `CX_PKGS` and `CX_SELF_RELEASE`, the absolute path of the `cx.com` in
  `facts/self-release.tsv` for DDC and self builds. Keep `CX_OLD_RELEASE` set to the absolute `cx.com` in
  `facts/old-release.tsv` for benchmarks and corpus comparisons. The bootstrap never substitutes for either.
  Require the 75 s Tape gate,
  `t1==t2==t3`, per-generation times and matching output on the same tree.
- In a separate window run `timeout 90s sh "$BOOT" -run tools/prepush-gates.cx -- --mode=tape-bench "$BOOT"`.
  The 25 s smoke check does not replace the five timed comparisons. Keep all raw samples;
  append only lower geomean ceilings to `facts/tape-bench-ratchet.tsv`.
  With `release/notes-v<VERSION>.md` present, the ceiling must also meet the version target
  in `facts/tape-bench-targets.tsv`. Rehearse with `--mode=tape-bench --freeze-target vX.Y.Z "$BOOT"`.
- Record the self-build ratios on one host: the candidate compiling cx divided by v0.5.163 compiling the same sources
  with the same flags. This reference (`facts/self-release.tsv`) does not move with the bootstrap pin.
  `tools/check-tape-d6.cx --selfhost` gives build time and
  image size (time is only reported on x86_64; on native Linux ARM64 it is judged against the parent compiler),
  `tools/check-tape-self-ir.cx --measure` gives Callgrind Ir. The accepted ceilings are the last rows of
  `facts/tape-build-ratchet.tsv`, `facts/tape-build-ratchet-arm64.tsv` and `facts/tape-self-ir-ratchet.tsv`; a ceiling is
  lowered, never raised, without a ruling. Record them separately from the five-program execution
  geomean; neither substitutes for the other.
- Lowerer / Tape Ir guard: any commit touching
  `src/cx_lower_*.cx`, or `src/cx_tape_*.cx` must first obtain green `compile-ir.yml`
  (`valgrind-3.22.0`) and `cx-ape-matrix.yml` runs on a `lane/*` branch and record both
  `Lane-Ir: <run_id>` and `Lane-APE: <run_id>` in the commit message before landing on `vX.Y.Z`
  (mechanically verified for `lane/*` branch, exact tree match, and green jobs by
  `tools/check-lowerer-ir-guard.cx`); commits touching `facts/size-baseline.tsv`,
  `tools/*size*`, `tools/ape-*`, or `src/cx_shared.cx` likewise require a green `Lane-APE: <run_id>` run on `lane/*` (which also runs `check-mini-boot`).
  Before pushing a lowerer or Tape commit, run the local absolute Callgrind Ir screen (`tools/check-lowerer-ir-guard.cx --check-local-rel`) on the parent and the
  candidate compiler: it counts the instructions of the five benchmark programs built by each, with the same options;
  any program that takes `> 0.5%` more than with the parent is refused
  (absolute ceilings remain authoritative on CI `valgrind-3.22.0`).
- Release: freeze commit on the version branch; Tape self-host and native 6-cell CI green on that exact commit
  (blocking cells as listed in the workflow); independent verifier sign-off; English notes with a
  fixed-in table and a generated platform section; tag only `vX.Y.Z` (the one exception is the archive tag of
  section 6, `archive/legacy-codegen-last`); promote; re-download and
  verify the public asset; switch the local `cx`, keeping the previous version for rollback.

## 6. Code rules
- Lint is `cx check` (the language) plus `cx-lint` (the rules of this repository). A rule for every cx program goes
  into `cx check`. Definition: `docs/CLI-AND-PKG-SPEC.md`, "Lint: one job, two parts".

- Scripts and tools are `.cx` under `tools/`, each with a `check-*.cx` and a row in the gate
  table. No new shell, Python or JS tools. Gate scripts never live only in `~/.cache`.
- Product code (`src/`, `cli/`) does not call libc directly and adds no new platform `#if`;
  platform differences go into emitter tables.
- Data model is LP64 on all six targets, Windows included.
- Fixed caps in tools have an over-cap refusal and at least 2x headroom (`tools/check-tool-caps.cx`).
- No `#include` in `.cx` (`CXM-include-in-cx`, refused directly by the compiler; see `plans/c-modules.md`): other cx code comes in via `#pragma cx use`, and C code comes in through a `.c` module (`#pragma cx module NAME`). The transition list is cleared to zero; no `.cx` file is exempt. Never pass `-include` to `cx` or paste C headers/externs into callers. Checked by: the compiler and `no-include`.
- No function of another file declared by hand in a `.cx` file: take it from a module with `#pragma cx use`. What is left stands in `facts/declared-by-hand.tsv` with its reason and the version in which the entry ends; the list only shrinks. Checked by: `declared-by-hand`.
- No raw `__syscallN` outside L0 `std/`. Checked by: `cx-lint`.
- Platform differences only in L0 emitter/`std` tables. Checked by: `cx-lint`.
- Compiler behavioral differences in fact tables -> generators, not ad-hoc special cases. Checked by: `cx-lint`.
- Single command 90 s timeout ceiling; a download step of a hosted workflow is bounded by its own `timeout-minutes` instead. Checked by: `prepush-gates`.
- Never write build/test artifacts into repo `out/`. Checked by: `cx-lint`.
- Product, tools, and CI do not invoke external interpreters (python/perl/node/bun/ruby). Checked by: `no-interpreter`.
- One backend: every target is compiled by Tape (`src/cx_tape_front.cx`, `src/cx_lower_*.cx`); no second code generator is
  added. The code generators of v0.5.158 and earlier were removed in v0.5.159; their last state is the tag
  `archive/legacy-codegen-last`, on the parent of the commit that removes them. The integrator pushes that tag before the
  removal lands. `--via-tape` and `--legacy-codegen` are refused with a message.
- Documentation describes current state only; version history lives in `release/` and `git log`, and CLI/example descriptions must match the live tree. Checked by: `doc-state`.

## 7. Roles

- Owner: sets goals; is not asked to decide routine matters.
- Direction (cc): designs in `plans/`, rulings on rule questions, deviation patrol every 15 min.
  No product-surface change starts without a design document.
- Orchestrator (agy-pm): splits designs into tasks with five-part briefs (goal, write paths,
  acceptance command with expected values, deadline, forbidden actions); keeps everyone busy;
  verifies every report by command before forwarding; runs `tools/check-workspace.cx` each patrol.
- Verifier (`2:ompcdx2`): independent sign-off on every wave and release.
- Integrator (`2:ompcdx1`): the only one who pushes to the version branch.
- Messages to the owner or cc only for rulings, release requests, P0 and hourly summaries.

Process guides: [dispatch](plans/process/orch-dispatch.md), [review](plans/process/orch-review.md), [release train](plans/process/orch-release-train.md), [supervision](plans/process/orch-supervise.md), and [pipeline lessons](plans/process/pipeline-lessons.md).
