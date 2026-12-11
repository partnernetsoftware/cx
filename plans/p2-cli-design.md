# cx P2 design: subcommand CLI (`cx run|build|test|check|fmt|pkg|help|version`)

North Star dimensions: D10/D11 (developer experience, agent friendliness).

Status: design, owner cc (direction), executor agy-pm team. Input: docs/BLUEPRINT.md section 3,
inventory /home/devali/.cache/cx-review/p2-p4-blueprint-inventory.md (base d1136cac7b23).
Target version: v0.5.103 (slices S1-S3), v0.5.104 (S4-S6). Not blocked by agy2 production switch.

## 1. Goal

One predictable CLI surface so a human or an agent never loses work or cache to flag mistakes:

- `cx run FILE.cx [ARGS...]`: everything after FILE is a program argument. No `--` needed.
- `cx build FILE.cx -o OUT [-b TARGET]`: native executable; never overwrites a source file.
- `cx check FILE.cx...`: parse + type + module closure only, no output file, exit 0/1/2.
- `cx test [PATH]`: run `*_test.cx` / `*_test.c` under PATH (default `tests/`), bounded, summary line.
- `cx fmt`: reserved, prints "not implemented" with exit 2 (explicit refusal, not silent).
- `cx pkg`: reserved for P3 (cx.toml/cx.lock); prints "not implemented in this version" exit 2.
- `cx help [CMD]`, `cx version` (`--help`, `--version` kept as aliases).

## 2. Non-goals

- No change to code generation, module resolution, or run-cache format.
- No cx.toml parsing (P3). No new package fetching or network access.
- No removal of legacy flags in this cycle (see section 5).

## 3. Contracts (each becomes a test case)

C1 Dispatch: argv[1] in {run, build, test, check, fmt, pkg, help, version} selects the subcommand.
   Any other argv[1] falls back to legacy parsing (section 5). A file literally named `run` is
   reachable as `./run`.
C2 `cx run F a b -x --y`: program receives argv = [F, a, b, -x, --y] exactly; cx parses no flag
   after F. cx flags go before F: `cx run -b lnx/arm64 --no-bounds-check F args`.
C3 Run-cache key: identical to today's `cx F -- args` key (args excluded), so `cx run F x` and
   `cx run F y` hit the same cache (warm about 7 ms). Verified by a cache-hit counter or timing probe.
C4 `-o` safety: `cx build` refuses (exit 2, message names the path) when OUT equals any input
   source path, ends in `.c`/`.cx`/`.h`, or is an existing directory. Writes go to OUT.tmp then rename.
C5 `cx check`: preprocess, parse and type-check the translation units and module closure, without
   linking or requiring `main`. Never write a file, including generated CXIF and renamed module
   bodies: keep these in memory for this invocation. Verify with before/after inventories, including
   a cold alias import with read-only `TMPDIR`. Planner, preprocessing, syntax and type diagnostics
   must match legacy compilation; linker-only diagnostics are not emitted. Exit 1 on source error,
   2 on usage error.
C6 `cx test [PATH]`: recursively discovers regular files ending in `_test.cx` or `_test.c`
   under PATH (default `tests/`). Runs each without program arguments (exit zero passes) using
   the recorded 88 s limit per case. Reports `CX_TEST total=N pass=P fail=F refuse=R skipped=S`;
   N must equal the number of executed cases, and empty discovery, failure, refusal or timeout
   returns nonzero. Parameterized host checks retain their names and use the separate CONFORM gate.
C7 Unknown subcommand-like input (`cx hlep`) -> exit 2 with "unknown command; did you mean help",
   never "failed to read planned units".
C8 `cx help` lists commands; `cx help run` shows run usage. Output is English, stable, tested by
   exact-match fixture.
C9 Exit codes: 0 ok, 1 program/source failure, 2 usage/refusal, 124 timeout (already used by
   WIN_TIMEOUT_PROBE). Documented in help and spec.

## 4. Structure

- New module `cli/cx_cli.cx` (product code: no libc, uses sy_/tx_ like src/), linked by cx_main.cx.
  Holds the subcommand table (name, min args, handler, help text) as data, not if-chains.
- cx_main.cx main(): first call `cx_cli_dispatch(argc, argv)`; returns -1 when argv[1] is not a
  subcommand, then the existing legacy loop runs unchanged.
- Help text and exit codes in a fact table `facts/cli-commands.tsv` with a generator check
  (`tools/check-cli-commands.cx --check`) so docs, help output and tests cannot drift.
- Platform `#if` stays only where it already is (default target); no new platform branches.

## 5. Compatibility

- Legacy forms keep working through v0.5.x: `cx F -- args`, `cx -run F`, `cx F -o OUT`, `-E`,
  `-cx-plan`, `-cx-interface`, `--arm`, `-b`.
- v0.5.103 adds a one-line stderr hint for `cx F args` without `--` when F is .cx
  ("hint: use cx run F args"); no behavior change.
- Legacy `-o` gets the same C4 guard immediately (this is a safety fix, not a UX change).
- README, README_zh.md, examples/README.md switch to subcommand form in the same slice that ships it.

## 6. Slices (each: red test first on current candidate, then green; 17 prepush gates + native CI)

S1 (v0.5.103) dispatch + help/version + C7/C8/C9. Accept: new `tests/cli/` fixtures 100% pass on
   6 native cells; `cx help` exit 0; `cx hlep` exit 2 with exact message.
S2 (v0.5.103) `cx run` C2/C3. Accept: argv echo fixture with 6 tricky args (`-o`, `--`, `-b`, empty
   string, space, unicode) matches; warm second run uses cache (probe line).
S3 (v0.5.103) `-o` guard C4 for build and legacy. Accept: 5 refusal fixtures (same path, .cx, .c,
   .h, dir) exit 2 and source bytes unchanged (sha256 before/after).
S4 (v0.5.104) `cx build` and `cx check` C4/C5. Accept: no new files for check; byte-identical
   diagnostics on 20 pre-link errors; missing `main` and unresolved externals pass check and fail build.
S5 (v0.5.104) `cx test` C6. Accept: discovery/execution parity on independent no-argument cases;
   a planted failure returns nonzero. CONFORM retains its own independent input suite and count.
S6 (v0.5.104) generates the static C command table from `facts/cli-commands.tsv`, with generator
   `--check` as its own shared `cli-commands` gate and the docs switch. The installed CLI never
   reads the repository table at runtime.

Contract revision (2026-12-11, cc): (1) pass CXIF and renamed bodies in memory, with no disk writes;
(2) compare only pre-link diagnostics because check does not link; (3) defer the offline generated
table to S6; (4) adopt `_test.cx` / `_test.c` naming because host checks require arguments and use
a separate CONFORM suite; (5) add `cli-commands` as the 17th shared gate so generation drift is
reported independently from capacity limits.

## 7. Risks and rollback

- Risk: a user file named like a subcommand. Mitigation C1 (`./run`). Test fixture covers it.
- Risk: run-cache key change slows scripts. C3 test guards; rollback = revert dispatch commit,
  legacy path untouched.
- Each slice is a separate commit on the version branch; rollback is git revert of that slice.

## 8. Team split suggestion (agy-pm decides)

S1+S2 one worker, S3 another (safety, can land first), agy0 writes tests/cli fixtures and verifies,
agy1 integrates. S4-S6 after v0.5.103 ships.
