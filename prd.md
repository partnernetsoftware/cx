# cx — product requirements and project map

Single source for what cx is, where things are, what is done and what is next. Rules for agents
are in `AGENTS.md`. Product vision and positioning: `docs/BLUEPRINT.md` (this file wins on
conflicts about current state). Update the "Status" and "Roadmap" sections in place; never append
history here (history lives in git and `release/`).

## 1. What cx is

- `cx.com`: one Actually Portable Executable that compiles and runs C99 and the `.cx`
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
| `std.lock.tsv` | single cx-pkgs commit pin | build and CI use that exact revision |
| external `~/repos/cx-pkgs` | `std/` and `pkgs/` | the only place libraries change |

## 3. Workflow

- Branches: `main` (integration and release) and one `vX.Y.Z` per version, worked in
  `.claude/worktrees/vX.Y.Z`. No other branches, worktrees or clones.
- Flow: design (cc) -> tasks (agy-pm) -> change in the version worktree -> prepush gates ->
  integrator pushes -> native CI -> verifier sign-off -> freeze -> release -> next branch.
- Libraries: cx-pkgs commit -> cx pin bump -> gates.

## 4. Test suite

Counts below are the inventory at `766b9329e57d` unless a published release is named. Inventory
counts do not imply a runtime pass. The [gate table](facts/prepush-gates.tsv) defines what runs.

| Suite | Size | Evidence |
|---|---:|---|
| Differential oracle | 226 programs | Top-level `tests/oracle/*.c`; outcomes use target-specific baselines |
| Syntax matrix | Generated per target | `SYNTAX_MATRIX_PARITY` accounts for every generated case |
| TCC oracle | 137 programs | Top-level `tests/tcc-oracle/*.c` |
| C99 conformance | 262 programs | `tests/c99-conform`; v0.5.115 published 259 SAME, 3 refusals and no differences |
| Runtime conformance | 49 on macOS ARM64 | v0.5.115 native receipt in [release notes](release/notes-v0.5.115.md); suite comes from locked cx-pkgs |
| Pointer matrix | 70 programs, 280 lanes | `tools/check-pointer-matrix.cx` and `tests/pointer-matrix-refuse.tsv`; 22 listed x86_64 refusals at this revision |
| Real-user corpus | 28 programs | `REAL_CORPUS_PARITY`; v0.5.116 Wave 2e (`71d52df`) |
| Self-host, C-bootstrap, cross-gen | Six cross-gen targets | Byte identity and stage agreement; cross-gen is not native CI |

### Test-suite targets (see `plans/test-strategy.md`)

| Layer | What it proves | Today | Target |
|---|---|---|---|
| Differential oracle vs cc | behaviour equals cc on defined C | 226 programs | every fixed wrong value adds a regression family |
| Syntax matrix (generated families) | construct x context x target | generated with a parity receipt | expand underrepresented contexts |
| Feature map (P4) | which C99/CX parts are proven where | fact tables and native receipts | chapters 6 and 7 complete, no supported row without tests |
| Third-party suites | independent tests | 137 TCC programs | increase SAME coverage and add another independent suite |
| Conform (libc/syscalls/errno/signals) | runtime library per OS | per-target receipts | every std API row (P4 S5) has a conform case |
| Generated programs (fuzz) | finds bugs nobody wrote a test for | `tools/gen-cprog.cx`, including the pointer matrix | every finding becomes a regression family |
| Metamorphic | consistency inside cx | native and Tape lanes in the pointer matrix | same program via `-run`, `build`, and `--via-tape` agrees per target |
| Real users (sandboxed) | what production relies on | 28 programs | compile and run offline self-tests with an empty HOME and no network |
| Shadow before switch | production behaviour | per release | every agy2 upgrade gated by byte-identical shadow cycles |
| Self-host and bootstrap | compiler identity | g2==g3, C bootstrap, 6-target cross gen | unchanged |
| Mutation | the tests can fail | `tools/check-mutation.cx` | grow coverage across parser, typing, codegen, ABI and libc |
| Performance | no speed regressions | `perf-ratchet` and published benchmark receipts | measure against the same workload and host before claiming a gain |

## 5. Status (update in place)

- Latest public: [v0.5.115](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.115).
  The published `cx.com` is 4,883,200 B (asset length and re-downloaded file); the
  [release notes](release/notes-v0.5.115.md) record six native cells, 202/202 Linux x86_64
  differential-oracle cases and 259/262 C99 conform cases. The APE size is not the native ELF budget.
- In flight: v0.5.116. Its freeze candidate includes Wave 2 pointer and oracle work, native spec
  receipts, and the first x64 Tape T4 lowering slice. See section 4 for the branch inventory; do
  not report candidate counts as public release results.
- cx-pkgs is already pinned by `std.lock.tsv`. `tools/check-workspace.cx` exists for patrols;
  adding a prepush gate entry is a separate decision.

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
| P8 | CXC executable container, see `plans/p8-cxc-container.md` | design only at the v0.5.116 freeze base; S1 remains pending |
| P9 | System libc bridge, see `plans/p9-libc-bridge.md` | S1 Linux and macOS held for v0.5.117; not in v0.5.116 |
