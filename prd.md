# cx — product requirements and project map

Single source for what cx is, where things are, what is done and what is next. Rules for agents
are in `AGENTS.md`. Product vision and positioning: `docs/BLUEPRINT.md` (this file wins on
conflicts about current state). Update the "Status" and "Roadmap" sections in place; never append
history here (history lives in git and `release/`; superseded versions of this file live in
`archive/docs/`).

## 1. What cx is

- `cx.com`: one Actually Portable Executable that compiles and runs C99 and the `.cx`
  dialect, emits native ELF / Mach-O / PE for six targets (linux/macos/windows x x86_64/arm64),
  carries its own libc and std. Two arms share libraries and tests: the logic arm (`cx.com`,
  current default, `~/.local/share/cx-lgc/<tag>/cx.com`, this repository's `src/`) and the nn arm
  (`cx-nn.com`, experimental after N0+N1, `~/.local/share/cx-nn/<tag>/cx-nn.com`); the
  `~/.local/bin/cx` symlink decides the default arm.
- Goals (North Star D1-D12, see `plans/north-star.md`). Zero silent wrong values (D3) always
  comes first. Then C99 and POSIX/libc conformance proven on all six targets (D1-D2),
  competitive `-run`/compile/codegen speed (D4-D6), Rust-grade safety and better design (D7),
  single-APE portability and byte-identical reproducibility (D8-D9), cargo/go-class developer and
  agent experience (D10-D11), and a small compiler binary (D12).
- Design rules: small, fast, modular, memory-safe; asm only for measured hot spots in cx-pkgs/std
  with a portable C twin; no `#include` outside std; libc reaches the system libc through a thin
  forwarding layer (P9); every script is written in cx.
- Command line: without a command word `cx` accepts the usual C compiler options and runs the
  program by default (`plans/p2-cli-design.md`). Meaning-changing options take the gcc meaning or
  are refused with exit code 2; they are never ignored.
- Real users: agy2 `bbt-zgrid` production (since v0.5.101), moltbaby tools, cx's own tools, and
  cx-pkgs checks. A wrong value found later is written into the Known issues of every affected
  public release, with the measured versions and targets.
- Windows assets are published only when signed with the company Authenticode identity
  (Azure Artifact Signing, publisher `PARTNERNET SOFTWARE PTY LTD`). Policy:
  `release/signing-policy.json`; company procedure: `company-dev-hub`
  `skills/sign-windows-artifacts/`.
- Authoritative active documents (all historical plans/docs live under `archive/`):
  `prd.md`, `AGENTS.md`, `docs/BLUEPRINT.md`, `docs/CLI-AND-PKG-SPEC.md`, `docs/HOST-DRIVERS.md`,
  `plans/north-star.md`, `plans/test-strategy.md`,
  `plans/p2-cli-design.md`, `plans/p3-workspace-design.md`, `plans/p4-spec-design.md`,
  `plans/p5-tape-ir-design.md`, `plans/p7-safety-design.md`,
  `plans/p8-cxc-container.md`, `plans/p9-libc-bridge.md`, `plans/quality-next.md`, `plans/reuse-design.md`,
  `plans/unisacc-tools-triage.md`, `plans/devsvc-eval.md`, and `spec/`.

## 2. Repository map

| Path | What | Notes |
|---|---|---|
| `src/` | compiler (47 files, about 49.8k lines) | `cx_main.cx` driver, `cxmod.c` module system, `cx_codegen_x86_64.cx` (parser+sema+codegen, 16.3k lines), `cx_codegen_arm64.cx`, `cx_libc_gen.cx` built-in libc, `cx_elf64/macho/pe64.cx`, math runtimes |
| `cli/` | command line: cc-compatible options plus subcommands (P2) | design `plans/p2-cli-design.md` |
| `spec/` | language spec clauses (P4) | |
| `tools/` | `check-*.cx` gates, generators, build and release tools | every tool has a check and a gate row |
| `facts/` | fact tables, e.g. `prepush-gates.tsv` (104 gate ids) | table -> generator -> table |
| `tests/` | oracle, tcc-oracle, conform, baselines | see section 4 |
| `release/` | English release notes per version, `signing-policy.json` | Known issues kept current |
| `.github/workflows/` | product CI, Modsys bootstrap, instruction budget, Nightly, APE matrix, Windows signing | four runs per `main` push; five per `v0.5.*` branch push (adds `ape-branch-gate`) |
| `plans/` | designs from cc | one file per design |
| `std.lock.tsv` | single cx-pkgs commit pin | build and CI use that exact revision |
| external `~/repos/cx-pkgs` | `std/` and `pkgs/` | the only place libraries change |

## 3. Workflow

- Branches: `main` (integration and release) and one `vX.Y.Z` per version, worked in
  `.claude/worktrees/vX.Y.Z`. No other branches, worktrees or clones.
- Flow: design (cc) -> tasks (agy-pm) -> sealed patch -> independent pre-sign -> prepush gates ->
  integrator pushes -> native CI runs (four on `main`, five on a version branch) -> verifier sign-off -> freeze -> release -> next branch.
- Pre-sign rules: a change to `tools/*.cx` runs the five static gates; a change to a file
  anchored by `tools/check-mutation.cx` runs `--nightly-gate mutation` with every mutant killed;
  compiler changes are pushed one at a time; budgets, time limits and `max_behind` are never
  loosened without a recorded ruling.
- Release route (MiniCon shape, see the company signing skill): build the frozen commit on the
  version branch; a controller dispatched on `main` consumes that exact build by run id, signs the
  outer `cx.com` without rebuilding, runs Defender, six native cells and trust checks, then
  publishes and reads the assets back. The chain never runs on a tag ref. Signing needs no human
  approval (owner decision, 2026-12-13).
- Libraries: cx-pkgs commit -> cx pin bump -> gates.

## 4. Test suite

Counts below are the inventory at the v0.5.119 freeze candidate (`3dc19bd`) unless a published
release is named. Inventory counts do not imply a runtime pass. The
[gate table](facts/prepush-gates.tsv) defines what runs.

| Suite | Size | Evidence |
|---|---:|---|
| Differential oracle | 229 programs | Top-level `tests/oracle/*.c`; outcomes use target-specific baselines |
| Syntax matrix | Generated per target | `SYNTAX_MATRIX_PARITY`; Linux x86_64 runs two shards (581 cases) |
| TCC oracle | 137 programs | Top-level `tests/tcc-oracle/*.c` |
| C99 conformance | 262 programs | `tests/c99-conform` |
| Time family | 48 cases | six native cells, since v0.5.118 |
| Pointer matrix | 70 programs, 280 lanes | `tools/check-pointer-matrix.cx` and `tests/pointer-matrix-refuse.tsv` |
| Real-user corpus | 28 programs | `REAL_CORPUS_PARITY` |
| Mutation | 55 mutants | Nightly uploads every key; all must be killed |
| Self-host, C-bootstrap, cross-gen | Six cross-gen targets | Byte identity and stage agreement; cross-gen is not native CI |

### Test-suite targets (see `plans/test-strategy.md`)

| Layer | What it proves | Target |
|---|---|---|
| Differential oracle vs cc | behaviour equals cc on defined C | every fixed wrong value adds a regression family |
| Syntax matrix | construct x context x target | expand underrepresented contexts |
| Feature map (P4) | which C99/CX parts are proven where | chapters 6 and 7 complete, no supported row without tests |
| Third-party suites | independent tests | increase SAME coverage and add another independent suite |
| Conform | runtime library per OS | every std API row (P4 S5) has a conform case |
| Generated programs | bugs nobody wrote a test for | differential random r2 with replayable seeds and six-target references (v0.5.120) |
| Metamorphic | consistency inside cx | `-run`, `build` and `--via-tape` agree per target |
| Real users (sandboxed) | what production relies on | offline self-tests with an empty HOME and no network |
| Shadow before switch | production behaviour | every agy2 upgrade gated by byte-identical shadow cycles |
| Mutation | the tests can fail | grow coverage across parser, typing, codegen, ABI and libc |
| Codegen and size | correct features and speed come first; size follows from reuse and better code, never at their cost | per-function size table each build; slice budgets only go down |
| Performance | no speed regressions | measure against the same workload and host before claiming a gain |

## 5. Status (update in place)

- Latest public: [v0.5.118](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.118),
  published 2026-12-13, the first release with a Microsoft Authenticode signature
  (`O=PARTNERNET SOFTWARE PTY LTD`, RFC 3161 timestamp), signed by the `main` controller (run
  49090160262) from tag build run 49081572745. `cx.com` 5,171,840 B, SHA-256 `8573d1b9...f384f9`.
- v0.5.116 stays public (unsigned). v0.5.117 exists only as a draft Release and will never be
  published; its changes shipped in v0.5.118.
- v0.5.119: `bootstrap-pin` moved its fixed seed from v0.5.116 to the signed v0.5.118 at
  `585e5b06` (`max_behind=2` unchanged); the call-arity fix and close-out items land before the
  freeze.
- Known P0 in every released version: a call to a prototyped function with the wrong number of
  arguments compiles and runs (four engines x targets, 80/80 cases). Listed as a Known issue on
  v0.5.116 and v0.5.118; fix planned for v0.5.119.
- Size (v0.5.118, before signing; the signature adds 15,760 B): outer Windows x86_64 PE
  2,434,560 B (47%, uncompressed); five gzip slices
  about 541-548 KB each. Code per slice is about 1.63 MB (x86_64) or 2.02 MB (ARM64); the
  largest compiler function, `parse_primary`, is about 102 KB on x86_64 and 139-140 KB on ARM64.
- cx-pkgs is pinned by `std.lock.tsv` (`c1fa6696` on v0.5.119).

## 6. Roadmap

This section is the only roadmap (the earlier roadmap is kept as
`archive/plans/roadmap-v0.5.116-v0.5.120.md`). agy-pm keeps 6.1 current; cc proposes changes to 6.2 and 6.3. A milestone
depends on its acceptance evidence, not on the version number; a held draft or a successful
prototype is not a release deliverable.

### 6.1 Next releases

| Version | Scope | Exit evidence |
|---|---|---|
| v0.5.118 | first signed public release | done 2026-12-13: run 49090160262 14/14 first attempt; signature `Valid`, company `O=`, Microsoft timestamp, Defender clean, six native cells, assets read back |
| v0.5.119 | close-out only: getenv on Windows ARM64, sharded syntax matrix, APE checks on branch pushes, Windows gate tools and NetAPI bridge, Darwin netraw, replacement-existence audit; call-arity P0; `bootstrap-pin` to v0.5.118; release only through the controller (build on the branch, tag created at publication) | five branch runs green on the freeze commit; controller dry run and negative cases green; Known issues updated |
| v0.5.120 | Windows x86_64 native function pointers in both directions; differential random r2; canonical Authenticode inspectors and receipt audit; drop the unused Windows ARM64 slice; attribute the extra x86_64 static data and move zero objects to BSS; `-cx-asm` assembly listing (`-S` stays refused) | double Windows native CI; slice budgets lowered to the new sizes; `-cx-asm` output identical across two runs and matching the function size table |
| v0.5.121 and later | assembly-driven codegen: one waste pattern per change, chosen for speed first, then `-c` object output | per change: hit count, assembly diff, benchmark on the same host, six slice sizes, g2==g3, all mutants killed; size shrinks as a result, not as a target |

### 6.2 Product tracks (priority order)

| P | Track | State |
|---|---|---|
| P1 | correctness on 6 targets + agy2 production | ongoing; call-arity P0 in v0.5.119 |
| R | signed releases on the MiniCon route | v0.5.118 first signed release; v0.5.119 first full controller release |
| S | codegen quality and speed, measured by assembly and benchmarks; size follows | v0.5.120 groundwork, v0.5.121+ iteration |
| W | Windows x86_64 native function pointers | v0.5.120 (explicit `ms_abi` types and static bridges) |
| P2 | command line: cc-compatible options with `-run` as default, subcommands `cx run/build/check/test/fmt/pkg` | done; `-cx-asm` listing in v0.5.120; `-S` and `-c` stay refused until real assembler input and object output exist |
| P3 | workspace `cx.toml` + `cx.lock`, single-file scripts resolve std and cached cx-pkgs | design next |
| P4 | `spec/` clauses as checkable fact tables; std API spec (`api.tsv`) complete; conform cases map to clause ids | after P2 |
| P5 | one IR on tape for both arms, phases T0-T5, `plans/p5-tape-ir-design.md` | T4 slice landed for x64; T3 (Tape as default) not started |
| P6 | nn arm rejoins via tape cross-check (T1/T4), then speed vs bun/python on bench/ | needs owner priority |
| P7 | Rust-grade safety (annotations/checked subsets, static proof + runtime fallback), `plans/p7-safety-design.md` | design done |
| P8 | CXC executable container, `plans/p8-cxc-container.md` | design only |
| P9 | system libc bridge, `plans/p9-libc-bridge.md` | S1 native on four Unix targets passed (run 49005377325); S2/S3 not scheduled |

### 6.3 Deferred from the old roadmap (not scheduled; each needs its entry condition)

The v0.5.116 roadmap planned these for v0.5.118-v0.5.120. Signing, wrong-value fixes and Windows
work took those versions instead, so none is scheduled now.

| Item | Entry condition |
|---|---|
| P9 S2: Windows UCRT forwarding, in-process `-run` binding, D4/D5 measurements | P9 S1 native evidence on four targets |
| P9 S3: Linux uses the system libc by default; retire `cx_libc_gen.cx` | S2 accepted, cross-target behaviour and fallback checks green |
| P8 S1 Linux CXC packer and loader, then S2 macOS; S3 CXC replaces APE | each stage accepted before the next; S3 needs native coverage and real-user evidence |
| P5 T3: Tape as the default path; then retire the legacy code generator | Tape parity and performance gates pass; the codegen work in track S must not be lost in the switch |
| Quality Q3/Q6/Q7 and reuse R5/R6/R7 | `plans/quality-next.md`, `plans/reuse-design.md` |
