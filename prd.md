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

- Latest public: [v0.5.124](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.124),
  published 2026-12-14 01:28:53 UTC. `cx.com` 4,196,160 B, SHA-256 `de365457...e57a`. Two-stage
  controller: `mode=sign-only` run 49191280487, `mode=publish` run 49191880308, both first-round
  green; the published bytes are the signed candidate's bytes. New: on Windows x64, `cx run`
  executes in-process by default and writes no temporary `.exe` (`CX_NO_INPROC=1` falls back).
- v0.5.118 (first signed), v0.5.119 (call-arity fix), v0.5.120, v0.5.121 (PE shape), v0.5.122
  (five slices, Linux DNS) and v0.5.123 (Win64 function pointers) are public and signed. v0.5.116
  stays public (unsigned). v0.5.117 is a draft only and will never be published.
- `bootstrap-pin`: the first v0.5.125 commit moves the fixed seed to the signed v0.5.123
  (`649cba42...caed`); `max_behind=2` unchanged.
- Package (v0.5.122): five slices. No native Windows ARM64 slice; on Windows ARM64 the compiler
  runs under x64 emulation and still emits native `win/arm64` programs (six compiler targets).
- DNS (v0.5.122): Linux x64 and ARM64 use cx's own resolver for `getaddrinfo`; macOS and Windows
  unchanged.
- Tape: six `tape-*` gates are wired (v0.5.122). v0.5.124 added `strspn` and `strcspn` (13 libc
  gaps remain) and builds an executable compiler through `--via-tape`. A review of the public
  v0.5.123 on lnx/x86_64 (claude-project, for the owner) measured bench geomean tape/default 1.92x,
  recursion still capped at 255 frames, tape self-host still refused and macOS targets refused. The
  gates did not show this: `tape-depth` stops below the cap, `tape-bench` checks output but not
  time, `tape-selfhost` accepted a ratcheted refusal on v0.5.123 (v0.5.124 checks startup and version, not generation equality),
  `tape-conform` runs 30 of 262 cases and `tape-real-corpus` one case. v0.5.125 makes them able to
  fail (6.1).
- Windows PE shape (v0.5.121): S0-S5 landed under the `pe-shape` ratchet against the zig/lld
  reference (`company-dev-hub/docs/products/cx-windows-pe-reference-anatomy.md`): `.rdata`/`.data`
  split, UCRT API-set imports and CRT entry (x86_64), `.pdata`/`.xdata` with unwind checks
  (x86_64), DOS stub, header fields, deterministic RSDS, `0xCC` padding; no TLS directory is
  generated; uninitialised data sized to use (hello.exe writable space 33.55 MB -> 4,608 B). The
  gate enforces the import, absent-TLS and RSDS policies separately; remaining differences are
  capped at 2 for hello and 3 for cx-win-x64. 360 Security Guard: the owner's field observations are in
  `company-dev-hub/docs/assets/360-whitelist-and-false-positive.md`; the signed v0.5.123 passed on the
  owner's 360 machine with zero alerts (run, build, and the built programs). Side track, does not block
  releases; the release notes keep a Known issue.
- cx-pkgs is pinned by `std.lock.tsv`.

## 6. Roadmap

This section is the only roadmap (the earlier roadmap is kept as
`archive/plans/roadmap-v0.5.116-v0.5.120.md`). agy-pm keeps 6.1 current; cc proposes changes to
6.2 and 6.3. A milestone depends on its acceptance evidence, not on the version number; a held
draft or a successful prototype is not a release deliverable.

Product priority (owner): features and speed first; size follows from reuse and better code.

### 6.1 Next releases

| Version | Scope | Exit evidence |
|---|---|---|
| v0.5.118-v0.5.124 | signed releases; call-arity fix; PE W^X, deterministic timestamp, checksum, resources, `.reloc`/ASLR; x86_64 zero objects to BSS; assembly listing tool `tools/cx-asm.cx` (from `ape-attribution --asm-map`; the compiler option `-cx-asm` is not shipped); two-stage signing controller; v0.5.121 PE shape S0-S5 and P3 (uninitialised data sized to use); v0.5.122 five-slice package, `tape-*` gates (D6), N1 Linux DNS; v0.5.123 Win64 native function pointers, libc surface count corrected; v0.5.124 Windows x64 in-process `cx run`, `strspn`/`strcspn` | done (see section 5) |
| v0.5.125 | First, the Tape gates become able to fail (red first, each with a negative control on v0.5.123 or v0.5.124): `tape-depth` runs 100000 frames; `tape-bench` measures the tape/default time ratio per case and the geomean against a fact-table ratchet (start 1.92, only goes down); `tape-selfhost` asserts t1==t2==t3 and equal output with the default-built compiler; `tape-conform` runs all 262 cases within 90 s; `tape-real-corpus` runs the 9 bbt-zgrid entries that compile and compares with the default path. Then: native stack frames (no 255-frame cap); ARM64 branch relaxation; all libc gaps in `facts/tape-d6-baseline.tsv`; AOT cache on Linux (D9). Separate patches: `cx script.cx args` passes the arguments to the program; the security-software hint only on execution refusals; prepush reports `BUDGET_EXHAUSTED` and uploads gate logs on first failure. The first commit moves `bootstrap-pin` to the signed v0.5.123 | gate negative controls red on v0.5.123/v0.5.124; bench geomean <=1.6x, self-compile <=3x; `tape-tri-parity` on Linux incl. cached load; `tape-libc-surface` gaps closed; five branch runs green |
| v0.5.126 | macOS lowering; Windows lowering with the oracle-shaped PE sink (reuses the v0.5.121 PE writer); the Windows in-process run takes its image from the tape lowerer; AOT cache on Windows (machine-code blob as a data file, mapped RX in memory, never a DLL/EXE on disk) and macOS | `tape-tri-parity` on all six targets |
| v0.5.127-v0.5.128 | tape2 performance: virtual registers and allocation, operand widths, register call ABI; thin slices and shared AOT cache (D9 extension) | v0.5.127 bench <=1.3x, self-compile <=1.6x; v0.5.128 bench <=1.05x (single case <=1.15x), self-compile <=1.25x; G2-d..G2-g |
| v0.5.129 | T3a: Tape is the default backend, `--legacy-codegen` keeps the old path | all P5 gates green; fallback D3 is available if v0.5.128 misses performance |
| v0.5.130+ | retire the legacy code generator | default-path evidence over at least one release |

### 6.2 Product tracks (priority order)

| P | Track | State |
|---|---|---|
| P1 | correctness on 6 targets + agy2 production | ongoing |
| R | signed releases on the two-stage controller | since v0.5.120 (v0.5.121 to v0.5.124 first-round green) |
| P5 | one IR on tape as the default backend; plan `company-dev-hub/docs/products/cx-tape-default-backend-plan.md` (company-dev-hub PR #4, branch `claude/project-thread-g6m5ce` at `baa4119`; decisions D1-D9) | figures reported by the plan (sections 1-2), plan-reported figures only; the v0.5.122 gates track a subset and do not reproduce these ratios: v0.5.120 on lnx/x86_64, oracle 234/234 and conform 262/262 identical via `--via-tape`; bench geomean 1.89x slower, self-compile 4.5x slower, image 2.3x larger; tape self-host broken; recursion capped at 255 frames; only Linux lowered |
| S | codegen speed, measured by assembly and benchmarks; size follows | from v0.5.122 the speed work moves to the tape lowerers (`src/cx_lower_*.cx`, D1); the legacy code generator gets wrong-value and safety fixes only |
| W | Windows: PE shape convergence, in-process run, Win64 function pointers | PE shape done in v0.5.121; function pointers done in v0.5.123; in-process run (x64) done in v0.5.124; image from the tape lowerer in v0.5.126 |
| N | network: DNS (N1) -> TLS (N2) -> HTTP/SMTP (N3) -> ports/curl (N4) -> replace curl call sites (N5) | N1 Linux done in v0.5.122; N2 (TLS) next |
| P2 | command line: cc-compatible options with `-run` as default, subcommands `cx run/build/check/test/fmt/pkg` | done; `-S` and `-c` stay refused until real assembler input and object output exist |
| P3 | workspace `cx.toml` + `cx.lock`, single-file scripts resolve std and cached cx-pkgs | design next |
| P4 | `spec/` clauses as checkable fact tables; std API spec (`api.tsv`) complete; conform cases map to clause ids | after P2; `tape-libc-surface` (v0.5.122) uses `api.tsv` |
| P6 | nn arm rejoins via tape cross-check | starts after T3a (D5); until then tape stays changeable (version header, opset <= max, table-generated codec and lowerers, legalize fallback) |
| P7 | Rust-grade safety (annotations/checked subsets, static proof + runtime fallback), `plans/p7-safety-design.md` | design done |
| P8 | CXC executable container, `plans/p8-cxc-container.md` | design only |
| P9 | system libc bridge, `plans/p9-libc-bridge.md` | S1 native on four Unix targets passed (run 49005377325); FFI to OS libraries follows D7/D8 |

### 6.3 Tape default backend: decisions (summary of the plan, section 8)

| Id | Decision |
|---|---|
| D1 | From v0.5.122 the assembly-driven speed work moves to the tape lowerers. The legacy code generator gets only wrong-value and safety fixes; each optimisation landed in the legacy generator (v0.5.121 and later) records a port-to-lowerer todo, and all of them are ported before the switch. |
| D2 | Switch gate: bench geomean <=1.05x (single case <=1.15x), self-compile <=1.25x. Interim ratchets: v0.5.125 <=1.6x / <=3x, v0.5.127 <=1.3x / <=1.6x, v0.5.128 <=1.05x / <=1.25x. Ratchets are not relaxed without an owner decision. On 2026-12-14 the Tape track moved two versions later in total (v0.5.123 updated Tape checks but shipped no Tape backend or libc implementation changes; v0.5.124 put the Windows in-process run first); thresholds and order are unchanged (owner-delegated review by claude-project). |
| D3 | If performance misses at v0.5.128 but all G1 gates pass, Windows may switch first; Linux and macOS keep the legacy default. |
| D4 | No DWARF or PDB in tape2 for now. |
| D5 | P6 nn rejoin starts after T3a. |
| D6 | On the Tape track, v0.5.122 was gates only (done: six `tape-*` gates); the libc gap fixes started in v0.5.124 (13 remain) and close in v0.5.125. |
| D7 | AOT, JIT and FFI share one design: one tape, one lowering core that emits a code image (sections, symbols, relocations, imports), two sinks (in-memory W^X load for `cx run`; ELF, Mach-O, PE or object file for `cx build`), one FFI calling convention from `facts/tape-lower-abi.tsv`. Gate `tape-tri-parity`: JIT, AOT, FFI to the system library and own libc give equal output. |
| D8 | FFI links only OS libraries and cx.com host functions, never a third-party toolchain; `cx run` links the system libraries by default, `cx build` still embeds its own libc by default (system libraries are an explicit option). |
| D9 | AOT cache: a missing native library is lowered from tape once and cached. Linux writes a `.so` and `dlopen`s it; macOS writes an ad-hoc signed `.dylib` (native CI decides whether the in-memory sink is needed); Windows never writes a DLL or EXE, it caches the relocated machine code as a data file and maps it RX. Key: tape version, opset, target, cx version, source and dependency hash, codegen options; SHA-256 checked before load; atomic writes; run-cache directory rules; size cap. Extension: thin artifacts reference shared std/pkgs/runtime slices from the same cache; `cx run` thin by default, `cx build` self-contained by default (`--thin` opt in). Gates G2-d (self-contained size <=1.0x default), G2-e (thin <=15% of self-contained), G2-f (cold first run <=2x full compile, half-warm <=50%, warm <=+10 ms over today's cache hit), G2-g (thin vs self-contained bench <=1.03x). |

Still deferred, each with its entry condition: P9 S3 (system libc by default; needs D7 parity and
fallback checks green); P8 CXC replacing APE (needs native coverage and real-user evidence);
quality Q3/Q6/Q7 and reuse R5/R6/R7 (`plans/quality-next.md`, `plans/reuse-design.md`).
