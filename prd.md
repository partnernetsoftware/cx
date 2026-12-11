# cx — product requirements and project map

Single source for what cx is, where things are, what is done and what is next. Rules for agents
are in `AGENTS.md`. Product vision and positioning: `docs/BLUEPRINT.md` (this file wins on
conflicts about current state). Update the "Status" and "Roadmap" sections in place; never append
history here (history lives in git and `release/`).

## 1. What cx is

- `cx.com`: one Actually Portable Executable (about 10 MB) that compiles and runs C99 and the `.cx`
  dialect, emits native ELF / Mach-O / PE for six targets (linux/macos/windows x x86_64/arm64),
  carries its own libc and std. Two arms share libraries and tests: the logic arm (`cx.com`,
  current default, `~/.local/share/cx-lgc/<tag>/cx.com`, this repository's `src/`) and the nn arm
  (`cx-nn.com`, experimental after N0+N1, `~/.local/share/cx-nn/<tag>/cx-nn.com`); the
  `~/.local/bin/cx` symlink decides the default arm.
- Goals in priority order (North Star D1-D11, see `plans/north-star.md`): C99 and POSIX/libc
  conformance proven on all six targets (D1-D2), zero known silent wrong values backed by
  differential/fuzz/mutation evidence (D3), competitive `-run`/compile/codegen speed (D4-D6),
  Rust-grade safety and better design (D7), single-APE portability and byte-identical
  reproducibility (D8-D9), and cargo/go-class developer and agent experience (D10-D11).
- Real users: agy2 `bbt-zgrid` production (since v0.5.101), moltbaby tools, cx's own tools.
- Authoritative active documents (all historical plans/docs live under `archive/`):
  `prd.md`, `AGENTS.md`, `docs/BLUEPRINT.md`, `docs/CLI-AND-PKG-SPEC.md`, `docs/HOST-DRIVERS.md`,
  `plans/north-star.md`, `plans/roadmap.md`, `plans/test-strategy.md`,
  `plans/p2-cli-design.md`, `plans/p3-workspace-design.md`, `plans/p4-spec-design.md`,
  `plans/p5-tape-ir-design.md`, `plans/p6-nn-arm-design.md`, `plans/p7-safety-design.md`,
  `plans/p8-cxc-container.md`, `plans/p9-libc-bridge.md`, `plans/quality-next.md`, `plans/reuse-design.md`,
  `plans/unisacc-tools-triage.md`, `plans/devsvc-eval.md`, and `spec/`.

## 2. Repository map

| Path | What | Notes |
|---|---|---|
| `src/` | compiler (24 files, about 28k lines) | `cx_main.cx` driver, `cxmod.c` module system, `cx_codegen_x86_64.cx` (parser+sema+codegen, 15k lines), `cx_codegen_arm64.cx`, `cx_libc_gen.cx` built-in libc, `cx_elf64/macho/pe64.cx`, math runtimes |
| `cli/` | subcommand CLI (P2, in progress) | design `plans/p2-cli-design.md` |
| `spec/` | language spec clauses (P4, placeholder) | |
| `tools/` | `check-*.cx` gates, generators, build tools | every tool has a check and a gate row |
| `facts/` | fact tables, e.g. `prepush-gates.tsv` | table -> generator -> table |
| `tests/` | oracle, tcc-oracle, conform, baselines | see section 4 |
| `release/` | English release notes per version | Known issues kept current |
| `plans/` | designs from cc | one file per design |
| `std.lock.tsv` | pin to cx-pkgs | becomes a single cx-pkgs commit pin |
| external `~/repos/cx-pkgs` | `std/` and `pkgs/` | the only place libraries change |

## 3. Workflow

- Branches: `main` (integration and release) and one `vX.Y.Z` per version, worked in
  `.claude/worktrees/vX.Y.Z`. No other branches, worktrees or clones.
- Flow: design (cc) -> tasks (agy-pm) -> change in the version worktree -> prepush gates ->
  integrator pushes -> native CI -> verifier sign-off -> freeze -> release -> next branch.
- Libraries: cx-pkgs commit -> cx pin bump -> gates.

## 4. Test suite (all compare against host cc; no hand-written expected values)

| Suite | Size | Purpose |
|---|---|---|
| diff oracle `tests/oracle` | about 141 + 4 known-diff | one minimal repro per fixed bug |
| syntax matrix (generated) | about 108 per target | construct x context families |
| TCC oracle `tests/tcc-oracle` | 137 (104 same) | third-party tests2 |
| conform `tests/conform` | 49 cases, 6 suites | libc / syscall / errno / signal behaviour per target |
| real corpus | 28 programs | agy2, moltbaby, cx tools |
| moltbaby sweep | 56 files | compile only |
| self-host, C-bootstrap, cross-gen | 6 targets | compiler identity |
| ratchet tables | 4 tables | skips / refusals / expected diffs |

Known gaps: no systematic C99 conformance suite; unisacc test import in progress
(`tests/unisacc-import.tsv`); oracle not yet run on linux-arm64/macos cells; no long-run, thread
or performance tests.

### Test-suite targets (see `plans/test-strategy.md`)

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
| Self-host and bootstrap | compiler identity | g2==g3, C bootstrap, 6-target cross gen | unchanged |
| Mutation | the tests can fail | 6 mutants | 30 mutants spread over parser, typing, codegen, ABI, libc; all killed |
| Performance | no speed regressions | none | `bench/` timed every release; a slowdown over 5 percent blocks unless justified |

## 5. Status (update in place)

- Latest public: v0.5.101 (all 6 native cells green). agy2 production runs on it.
- In progress: v0.5.102 (refusal baselines down to about 5 rows, oracle ratchet on 6 targets).
- Open structural fixes: remove `vendor/` and pin cx-pkgs directly; all work back in version
  worktrees, zero `/tmp` repos; `tools/check-workspace.cx`.

## 6. Roadmap (priority order)

| P | Item | State |
|---|---|---|
| P1 | correctness on 6 targets + agy2 production | ongoing |
| P2 | subcommand CLI `cx run/build/check/test/help/version` | design done, v0.5.103 |
| P3 | workspace `cx.toml` + `cx.lock`, single-file scripts resolve std and cached cx-pkgs | design next |
| P4 | `spec/` clauses as checkable fact tables; std API spec (`api.tsv`) complete; conform cases map to clause ids | design after P2 |
| P5 | one IR on tape for both arms, phases T0-T5, see plans/p5-tape-ir-design.md | after P2/P3 |
| P6 | nn arm rejoins via tape cross-check (T1/T4), then speed vs bun/python on bench/ | needs owner priority |
| P7 | Rust-grade safety and beyond (annotations/checked subsets, static proof + runtime fallback, see plans/p7-safety-design.md) | design done, v0.5.104 |
