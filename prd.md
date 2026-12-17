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
  (`cx-nn.com`, **paused**; no active development or release target until explicitly resumed); the
  `~/.local/bin/cx` symlink decides the default arm.
- Goals (North Star D1-D12, see `plans/north-star.md`). Zero silent wrong values (D3) always
  comes first. Then C99 and POSIX/libc conformance proven on all six targets (D1-D2),
  competitive `-run`/compile/codegen speed (D4-D6), strong memory-safety checks and better design (D7),
  single-APE portability and byte-identical reproducibility (D8-D9), cargo/go-class developer and
  agent experience (D10-D11), and a small compiler binary (D12).
- Design rules: small, fast, modular, memory-safe; no user-facing inline assembly, `.s` assembler,
  `-S`, or `-c` — compatibility uses explicit builtins, asm symbol labels, and empty compiler
  memory barriers, while measured hot spots (`memcpy`/`memset`/`memcmp`/SHA-256) use Tape lowerer
  intrinsics with runtime CPU dispatch verified byte-for-byte against a portable C twin
  (`plans/asm-and-builtins.md`); no `#include` outside std; libc reaches the system libc through a
  thin forwarding layer (P9); every script is written in cx.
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
  `plans/p5-tape-ir-design.md`, `plans/p7-safety-design.md`, `plans/p7-safedel-under.md`,
  `plans/p8-cxc-container.md`, `plans/p9-libc-bridge.md`, `plans/quality-next.md`, `plans/reuse-design.md`,
  `plans/unisacc-tools-triage.md`, `plans/devsvc-eval.md`, `plans/win-pe-unwind.md`,
  `plans/tape-bench-metric.md`, `plans/win-utf8-argv.md`, and `spec/`.

## 2. Repository map

| Path | What | Notes |
|---|---|---|
| `src/` | compiler: 48 files (39 `.cx` and `cxmod.c`, together about 48.5k lines; plus 6 `.src`, 1 `.tape`, 1 `.txt` data files) | `cx_main.cx` driver and Windows in-process run, `cxmod.c` module system, `cx_codegen_x86_64.cx` (parser+sema+codegen), `cx_codegen_arm64.cx`, `cx_libc_gen.cx` built-in libc, `cx_elf64/macho/pe64.cx`, Tape front end and codec `cx_tape*.cx` with runtime `cx_tape_runtime.src`, lowerers `cx_lower_x64.cx` and `cx_lower_a64.cx`, math runtimes |
| `cli/` | command line in `.cx`: cc-compatible options plus subcommands `run/build/check/test/pkg` (P2) | design `plans/p2-cli-design.md` |
| `include/` | `cx.h` prelude and seed headers for host drivers and the MinGW bootstrap | headers and a README |
| `build/` | bootstrap inputs: `bootstrap-pin.tsv` (fixed signed seed), `libc-support.tsv`, seed interfaces | `max_behind=2` is enforced by the `bootstrap-pin` checker |
| `tools/` | 178 `.cx` tools: `check-*.cx` gates, generators, build, size, PE shape, Tape, release and signing helpers | every `check-*.cx` is wired to a gate row |
| `facts/` | fact tables: `prepush-gates.tsv` (gate ids), `size-baseline.tsv`, `pe-shape-baseline.tsv`, Tape baselines, CLI commands | table -> generator -> table |
| `tests/` | oracle, tcc-oracle, conform, c99-conform, pp-oracle, Tape, CLI, platform ABI probes and refuse/skip baselines (about 1,080 files, mostly `.c`) | see section 4; `tests/RATCHETS.md` |
| `bench/` | five C benchmarks (fib, hash, matmul, qsort, sieve) | used by `tape-bench` and `facts/bench-baseline.tsv`; the `tape-bench` time-ratio ratchet is being added in v0.5.125 |
| `nn/` | NN source tree imported from unisacc (driver, exec, flownet, seed) | **paused** (P6 paused until explicitly resumed) |
| `spec/` | language spec clauses (P4) | |
| `examples/` | `hello.cx` and a `cx.toml` example | first-run material |
| `docs/` | blueprint, CLI and package spec, host drivers (EN/ZH) | the CLI spec mixes current and designed commands; see the command table in `facts/cli-commands.tsv` |
| `release/` | English release notes per version, `signing-policy.json` | Known issues kept current |
| `plans/` | designs from cc | one file per design |
| `archive/` | retired plans, docs and checks | history only |
| `devtools/std/` | std API gap and rename tables used during migration | |
| `compiler/` | placeholder README for the planned clean-compiler snapshot | no code |
| `.github/workflows/` | product CI, Modsys bootstrap, instruction budget, Nightly, APE matrix, history probe, Windows host, signing controller | four runs per `main` push; five per `v0.5.*` branch push (adds Nightly); the history probe runs when its paths change; `tape-selfhost` is a job inside the APE run |
| `std.lock.tsv`, `conform.lock.tsv`, `cxroot.tsv` | `std.lock.tsv` pins the cx-pkgs commit; `conform.lock.tsv` pins imported conform suites; `cxroot.tsv` maps module roots | build and CI use the pinned revisions |
| `install.sh`, `install.ps1` | installers for the published `cx.com` | |
| external `~/repos/cx-pkgs` | `std/` (built into `cx.com`), `pkgs/` (extension libraries), `ports/` (`.cx` rewrites of established tools with compatibility notes), `apps/` (original applications) | libraries change only there; registries `index.tsv` and `tools/ports.tsv` |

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

## 5. Status (auto-aligned with `VERSION`, `facts/`, and `release/notes-v*.md`)

- Latest public: [v0.5.133](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.133) (signed).
  Active development branch: `v0.5.134` (`VERSION=0.5.134`, `bootstrap-pin=v0.5.132`).
- Package: five native slices in `cx.com` (four Unix slices plus `win/x86_64`; `win/arm64` is built
  separately as a PE replay input, not shipped as a standalone release asset). Six compiler targets
  remain full self-host fixed-point (`g2 == g3`).
- Track L (`plans/track-l-thin-slices.md`): M0 design approved; RFC 1951 BTYPE=2 dynamic Huffman
  decode (`src/cx_inflate.cx`) and `ape-pack` dynamic Huffman + lazy matching landed in `v0.5.133`
  as ordinary improvements. No new byte-target or size-thin gates are added; existing
  `facts/size-baseline.tsv` keeps its current attribution/baseline role.
- Performance gates (`v0.5.133+`): Valgrind Callgrind Ir geomean (`<= 1.0351`, monotonic ratchet
  in `facts/tape-bench-ir-ratchet.tsv`, with per-case start `<= 1.795000` and T3a switch target `<= 1.15`, plus `hash <= 1.03`) is the primary blocking metric on Linux x86_64; wall-clock
  `tape-bench` is report-only on normal pushes and blocks at freeze on the 6-round combined median
  across both freeze runs (`<= 1.06`).
- CI: Mac ARM runs on self-hosted `m4pro` for `v*` and `lane/*` pushes (`mac_arm_runner=hosted`
  fallback available; PRs locked to hosted `macos-15`).
- Earlier signed releases `v0.5.118`–`v0.5.131` remain public (`v0.5.116` unsigned; `v0.5.117`
  unpublished draft).
- `cx-pkgs` is pinned by `std.lock.tsv`.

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
| v0.5.125 | Tape gates & P5/D6: native stack frames (no 255-frame cap); ARM64 branch relaxation; closed the remaining 13 tracked libc gaps (4 already present, now `present=17 gaps=0`); `tape-selfhost` `t1==t2==t3` fixed point, with default-built and T3-built compilers emitting byte-identical output on the same probe; `tape-bench` (`daily` mode geomean, calibrated start `2.04x`, not every individual case `<= 1.60x`): local `1.35-1.37x` and remote CI `1.4056x` (run `49223559174`), both `<= 1.60x` (PASS); D2 self-compile measured `1.43-1.52x <= 3x` (PASS); new tape compile time ratio ~`10.5x` recorded monotone non-increasing; Linux `cx run --via-tape` whole-executable AOT cache with SHA-256 integrity. Windows in-process `cx run` hardening (4 items): `VirtualProtect` return check & disk fallback, `.pdata` `RtlAddFunctionTable` registration & non-empty TLS fallback, `_initterm` dual-constructor execution (matching disk output byte-for-byte), VEH crash diagnostics. CLI: implicit `.cx` script-mode argument pass-through (except when `-o`, `-E`, `-cx-plan`, or `-cx-interface` immediately follows `.cx`; explicit `-run` retains multi-source behavior) & execution-only security-software hint; prepush `BUDGET_EXHAUSTED` + first-failure gate log upload; `bootstrap-pin` moved to signed v0.5.123. | `tape-bench` daily geomean local `1.35-1.37x` / CI `1.4056x` (`<= 1.60x`); D2 self-compile `1.43-1.52x <= 3x`; `tape-selfhost` `t1==t2==t3` + default/T3 probe byte-identical; `present=17 gaps=0`; 6/6 native CI green |
| v0.5.126 | Linux x64 block-level AOT cache (`plans/p5-aot-block-cache.md`); `tape2` performance phase 1 (virtual registers, operand widths, register call ABI); C99 macro arguments `>= 127`; Windows `std/sys` network gaps (`sy_random`, non-blocking socket, `WSAPoll`) | block-level AOT cache on Linux x64; `tape2` phase 1 bench & compile-time reduction |
| v0.5.127 | macOS and Windows lowering + block-cache sinks; Windows in-process `cx run` takes its image from the tape lowerer; D8 dynamic library / FFI gaps | `tape-tri-parity` on all six targets; bench `<= 1.3x`, self-compile `<= 1.6x` |
| v0.5.128 | `tape2` performance phase 2; P3-S1 offline `lock`/`verify`/`vendor`; Tape heap safety (UAF/double-free) + `cx run --check` (`design-final` approved); Track L design (`plans/track-l-thin-slices.md`) + L0/L0b kickoff (slice assembly tightening + Tape AOT shared cache + intrinsics); `plans/asm-and-builtins.md` A1/A2/A3a/A4 | bench `<= 1.05x` (single case `<= 1.15x`), self-compile `<= 1.25x`; G2-d..G2-g |
| v0.5.129-v0.5.132 | T3a/Tape stabilization, Darwin arm64 embedded ad-hoc `LC_CODE_SIGNATURE`, `m4pro` self-hosted verification, release-chain attempt/tag hardening, Valgrind Ir shadow gate | signed public releases through `v0.5.132` |
| v0.5.133 | Released: CI concurrency cancel-in-progress + `lane/freeze-vN` rehearsal; `px-sign` `gh api`; Mac ARM switched to `m4pro` (`hosted` fallback); Valgrind Ir geomean (`<= 1.0351`) promoted to primary blocking gate + freeze 6-round combined wall-clock median (`<= 1.06`); Track L M0 (`plans/track-l-thin-slices.md`, no new size-thin gates) + `cx_inflate` BTYPE=2 + `ape-pack` dynamic Huffman | 6/6 native CI green; Ir geomean `<= 1.0351`; freeze 6-round wall-clock median `<= 1.06` |
| v0.5.134 | Active: hardening release (CI job/download timeouts, local `/Users/Shared/cx-ci-cache` for pinned downloads, `conformance.yml` `build/bootstrap-pin.tsv`, `prd.md` roadmap & status cleanup) | 6/6 native CI green; job-timeout static gate green |
| v0.5.135 | Planned: x86_64 T3a (Tape promoted to default backend on x86_64) | D2 self-compile & bench gates green; 6/6 native CI green |
| v0.5.136 | Planned: hardening + ARM64 Valgrind/Ir primary blocking gate | ARM64 Ir ratchet green; 6/6 native CI green |
| v0.5.137 | Planned: Tape optimizer pass wave | Ir ratchet tightened; 6/6 native CI green |
| v0.5.138 | Planned: wasm M1 (part 1) | wasm M1 stage-1 tests green; 6/6 native CI green |
| v0.5.139 | Planned: ARM64 T3a (Tape default on ARM64) + TLS 1.2 | ARM64 T3a & TLS 1.2 native gates green |
| v0.5.140 | Planned: wasm M1 (complete) | wasm M1 end-to-end acceptance green |
| v0.5.141-v0.5.142 | Planned: post-M1 stabilization and Track L M1/M2 progression | 6/6 native CI green |
| v0.5.143 | Planned: M3 review gate | M3 readiness review signed off |

For the T3a performance decision, D2 supersedes the old plan's G2-b/c/d; the extra 1.10x compiler ratio, replay and image-size targets, and R7 are tracking metrics, not switch gates.

- **Layered freeze spec (`company-dev-hub/docs/products/cx-freeze-spec.md` v1.5)**:
  - **Base-completeness sealing criterion (F3/F4)**: the base layer is sealed once the 8-capability
    complete basis (trap, symbol binding, foreign callout, callback, machine-code/intrinsics,
    language primitives, process state, async entry) passes its 6-target probe suite (target
    `v0.5.138`–`v0.5.140`); `F5` (`std`), `F6` (`pkgs` L1), `F8` (file formats), and `F9` (CLI)
    reach their stable/append-only freeze in `v0.5.140`.
  - **Breaking-change window**: prior to `v0.5.140` freeze, only `agy2` (`bbt-zgrid`) is
    protected against breaking changes.
  - **T3a Darwin prerequisite**: until the Tape front-end resolves Darwin `__syscall*` refusal,
    `osx` targets (`osx/x86_64`, `osx/arm64`) retain the legacy backend as default.

### 6.2 Product tracks (priority order)

| P | Track | State |
|---|---|---|
| P1 | correctness on 6 targets + agy2 production | ongoing |
| R | signed releases on the two-stage controller | since v0.5.120 (v0.5.121 to v0.5.124 first-round green) |
| P5 | one IR on tape as the default backend; plan `company-dev-hub/docs/products/cx-tape-default-backend-plan.md` (merged in company-dev-hub PR #4; decisions D1-D9) | Tape self-host `t1==t2==t3` green on 6 targets; Valgrind Ir geomean (`<= 1.0351`) primary blocking gate since v0.5.133; x86_64 T3a scheduled for v0.5.135, ARM64 T3a for v0.5.139 |
| S | codegen speed, measured by assembly and benchmarks; size follows | from v0.5.122 the speed work moves to the tape lowerers (`src/cx_lower_*.cx`, D1); the legacy code generator gets wrong-value and safety fixes only |
| A | Tape block AOT cache: each tape module (user, std, pkgs) is lowered once into a machine-code data file and mapped into memory to run; position-independent `.text` with a per-block GOT so the file maps RX and processes share pages; copy fallback where file-backed execution is refused. Design `plans/p5-aot-block-cache.md` | Linux x64 in v0.5.126; Windows and macOS sinks in v0.5.127 |
| E | ecosystem in cx-pkgs: `ports/` (.cx rewrites of established tools, clean-room from POSIX specs and manuals, never from GPL sources) and `apps/` (original applications); each port has compatibility notes, offline checks and the six-target native matrix, and joins the cx real-corpus gate once stable | jq and tar first (agy-pm plan), then gzip, sed, find, a static HTTP server app |
| L | primary optimization direction: `cx.com` ships one compiler tape plus tight per-target bootstrap slices (loader, host lowerer, minimal runtime); the compiler's own blocks are AOT-lowered on first run into the shared Tape block cache, with no regression in bench, self-compile ratio, or warm-start latency (no new size-thin gates) | design `plans/track-l-thin-slices.md` + `cx_inflate` BTYPE=2 + `ape-pack` dynamic Huffman landed in v0.5.133; builds on Tape AOT block cache (A) and Tape as default (T3a) |
| W | Windows: PE shape convergence, in-process run, Win64 function pointers | PE shape done in v0.5.121; function pointers done in v0.5.123; in-process run (x64) done in v0.5.124; image from the tape lowerer in v0.5.126 |
| N | network: DNS (N1) -> TLS (N2) -> HTTP/SMTP (N3) -> ports/curl (N4) -> replace curl call sites (N5) | DNS, TLS 1.3, and HTTP/HTTPS live in cx-pkgs with in-tree TLS peer (R1); TLS 1.2 scheduled for v0.5.139 |
| P2 | command line: cc-compatible options with `-run` as default, subcommands `cx run/build/check/test/pkg` | done (`fmt` is not implemented; `pkg` is `fetch/check/update`, see `facts/cli-commands.tsv`); `-S` and `-c` stay refused until real assembler input and object output exist |
| P3 | workspace `cx.toml` + `cx.lock`, single-file scripts resolve std and cached cx-pkgs | design next |
| P4 | `spec/` clauses as checkable fact tables; std API spec (`api.tsv`) complete; conform cases map to clause ids | after P2; `tape-libc-surface` (v0.5.122) uses `api.tsv` |
| P6 | nn arm rejoin (**paused**) | **paused**; no active schedule until explicitly resumed |
| P7 | Memory-safety checks (annotations/checked subsets, static proof + runtime fallback), `plans/p7-safety-design.md` | partially implemented: compile-time rejection of constant-index array overruns and three lexical patterns; Tape shadow-memory traps (NULL, OOB, UNINIT, stack-frame UAF, DIV0) in test runs only; no borrow checker, no heap use-after-free or double-free check; cx run --check planned |
| P8 | CXC executable container, `plans/p8-cxc-container.md` | design only |
| P9 | system libc bridge, `plans/p9-libc-bridge.md` | S1 native on four Unix targets passed (run 49005377325); FFI to OS libraries follows D7/D8 |
| RT | Runtime single source across backends (`plans/runtime-single-source.md`, `plans/indirect-call-abi.md`): unified C arena allocator, `facts/rt-primitives.tsv` L0 shim allowlist, `src/cx_safety.cx` (P7), `src/cx_limits.cx`, and `src/cx_abi_*.cx` | v0.5.135 allocator unification landed (`lnx/arm64` -> `osx/x86_64` -> `osx/arm64` -> Tape); v0.5.136 Wave 1 ABI/limits tables & `cx_safety.cx` + `rt-behaviour-diff`; v0.5.137-v0.5.139 platform-ABI indirect calls & Plan B (`plans/indirect-call-abi.md`) |
| Wasm32 | WebAssembly 1.0 (`wasm32-freestanding`, ILP32) Tape lowerer and `docsearch.wasm`, `plans/wasm32-design.md` | M0 in v0.5.133 (binary emitter spike + ILP32 `sizeof`/`offsetof` gate); M1 in v0.5.134-v0.5.135; M2 in v0.5.136-v0.5.137 |
| RW | Real-World Software: long-term compatibility and clean-room challenge targeting large real-world systems, ordered **B -> A -> C** (minimal rootless OCI container runner, BusyBox, QEMU user-mode) | long-term; Path 1 runs as non-blocking CI jobs in `cx` (SHA-256-pinned upstream tarballs, only `.cx` driver scripts and `facts/` scoreboards committed); Step B and Step A can start before threads; Step C is gated on the dedicated threads design (`v0.5.129`) and `plans/asm-and-builtins.md` A3b |
| FR | Formal reasoning in the cx universe: machine-checked specifications and proofs, with a small trusted kernel written in cx (zero dependencies, no Lean/Coq/Isabelle in the toolchain). Details below | future; not scheduled. Starts after the base surface seals (`v0.5.140` target); F1 may start earlier only as specification text with no checker |

#### Track RW: Real-World Software (Paths, Order B -> A -> C, and Prerequisites)

- **Two distinct paths (strict licensing and boundary separation)**:
  1. **Path 1 -- Non-blocking `cx` CI jobs compiling upstream C sources (compatibility benchmark only)**: targets **BusyBox** (GPLv2) and **QEMU** (GPLv2). Non-blocking CI jobs in `cx` download SHA-256-pinned upstream release tarballs on the runner, compile them with `cx`, and run upstream test suites. Upstream GPL sources and their compiled artifacts never enter `cx` or `cx-pkgs`; only `.cx` orchestration scripts and numeric result scoreboards under `facts/` are committed.
  2. **Path 2 -- Clean-room `.cx` rewrites into `cx-pkgs/apps/`**: target is a **minimal rootless OCI container runner** (inspired by Podman/runc), written strictly from the public OCI Runtime Specification (Apache-2.0) and Linux kernel interfaces, never from GPL sources.
- **Execution order (B -> A -> C) and measurable scoreboards (`facts/rw-scoreboard.tsv`, record-only, non-blocking)**:
  - **Step B (first) -- Minimal rootless OCI container runner (Path 2, `cx-pkgs/apps/`)**: clean-room rootless OCI runtime (`create` -> `start` -> `state` -> `kill` -> `delete`) reading `config.json` and launching isolated Linux containers using user namespaces. Requires no `pthread` (`clone`/`fork` + `exec` lifecycle), though rootless execution requires a Linux environment with unprivileged user namespaces and delegated cgroups v2 enabled. Prerequisites: Linux container syscall wrappers in `std/sys/` (`clone`/`unshare`/`setns`, `mount`/`umount2`, `pivot_root`, `prctl`, `setresuid`/`setresgid`, `capset`, explicitly refusing with `-ENOSYS` on non-Linux targets), cgroups v2 via `std/sys/fs`, seccomp-BPF (`prctl(PR_SET_NO_NEW_PRIVS)` + `seccomp(SECCOMP_SET_MODE_FILTER)`), and existing `cx-pkgs` (`json.json`, `fsxplus.fsxplus`, `sysx.process`, `cli.cli`). Exit metric: end-to-end rootless OCI lifecycle (exit code and stdout verified in isolated Linux container) plus `config.json` test-case pass count (`oci_config_pass / oci_config_total`).
  - **Step A (second) -- BusyBox (single applet -> first 10 applets -> full multi-call binary, Path 1)**: compiles a single BusyBox applet, then the first 10 common applets (`echo`, `cat`, `grep`, `ls`, `cp`, `mv`, `rm`, `mkdir`, `sed`, `sh`), then the full multi-call binary; does not require `pthread`. Prerequisites: GNU extension coverage (`typeof`, statement expressions, common `__attribute__`, zero-length arrays, `plans/asm-and-builtins.md` A1-A4), complete POSIX headers (`<termios.h>`, `<sys/ioctl.h>`, `<sys/wait.h>`, `<sys/mount.h>`, `<grp.h>`, `<pwd.h>`, `<fnmatch.h>`, `<regex.h>`), and a pinned `defconfig` pre-generated `include/autoconf.h` with a `.cx` CI driver feeding selected translation units without `-c`. Exit metric: `applets_built / applets_total` and `applets_tested_pass / applets_total`.
  - **Step C (third) -- QEMU user-mode emulation (`linux-user`, Path 1)**: compiles and runs `qemu-x86_64` / `qemu-aarch64`. Prerequisites: (1) dedicated threads design (`plans/threads-design.md`, targeted ~v0.5.129, covering thread-safe `malloc`/`stdio`, per-thread `errno`/TLS, Tape `CXTB` block-cache concurrency, `--check` single-thread vs multi-thread semantics, and six-target `pthread`/Win32 implementation) paired with `plans/asm-and-builtins.md` A3b (`__atomic_*` + common `__sync_*` `seq_cst` aliases); (2) compile pinned upstream `GLib2` (LGPL) tarball with `cx` first inside the non-blocking CI job (external only, never checked into `cx` or `cx-pkgs`); (3) JIT executable memory (`MAP_JIT` / W^X) building on Tape's v0.5.127 foundation; (4) million-line compilation scalability and an external `.cx` driver bridging Meson/Ninja without `-c`. Exit metric: `qemu-x86_64` / `qemu-aarch64` executing a static `hello` guest binary (exit `0` + exact stdout) followed by the upstream `linux-user` test subset (`linux_user_pass / linux_user_total`).

#### Track FR: Formal reasoning (future)

- **Why**: the base freeze showed that completeness claimed by argument does not hold; the base
  needs falsifiable contracts. A proof checker gives the strongest form of that, and in agent-written
  code the split "agent proposes, kernel checks" is a product selling point.
- **Boundary**: everything is self-hosted in cx; no third-party prover in the build or at run time.
  External systems (Lean, Coq) are reference reading only. The trusted kernel stays small (target:
  a few thousand lines of `.cx`) and is the only part that must be trusted; tactics, automation and
  agents sit outside it and only produce terms the kernel re-checks.
- **Phases** (each gated by its exit evidence, not by version number):
  - **F1 -- specifications of cx itself**: base ABI (call shapes per target), libc semantics used by
    std, and Tape IR well-formedness written as machine-readable formal specifications next to the
    existing `facts/*.tsv` and `spec/` clauses. A small checker validates selected Tape IR
    transformations (translation validation per compile, not a one-off proof of the compiler).
    Exit: the checker runs as a gate on a named set of Tape passes on six targets, and at least one
    seeded miscompile is caught that the existing tests miss.
  - **F2 -- a small proof kernel written in cx**: dependent type theory in the style of the Lean/Coq
    kernels (universes, inductive types, definitional equality), as a cx-pkgs package with its own
    test corpus, including an adversarial set of terms the kernel must reject. Exit: the kernel
    re-checks the F1 proofs and its own rejection corpus on six targets.
  - **F3 -- general use and agents**: contracts in `.cx` code (pre/post-conditions, invariants)
    generate proof obligations; obligations discharged by agents or automation are re-checked by the
    kernel; undischarged ones fall back to the P7 runtime checks. Exit: a real consumer (std module
    or agy2 component) ships with checked contracts.
- **Relation to other tracks**: builds on P4 (spec clauses as fact tables), P5 (one Tape IR to
  validate) and P7 (runtime fallback for obligations not proved).

### 6.3 Tape default backend: decisions (summary of the plan, section 8)

| Id | Decision |
|---|---|
| D1 | From v0.5.122 the assembly-driven speed work moves to the tape lowerers. The legacy code generator gets only wrong-value and safety fixes; each optimisation landed in the legacy generator (v0.5.121 and later) records a port-to-lowerer todo, and all of them are ported before the switch. |
| D2 | T3a default-backend switch gate (must be met before Tape becomes the default backend): bench geomean <=1.05x (single case <=1.15x), self-compile <=1.25x. Per-release interim ratchets are monotone non-relaxing (only tighten, never relax; R7 image ratio remains <=1.65x): v0.5.125 <=1.60x / <=3.0x (measured: `tape-bench` `daily` mode geomean from calibrated start `2.04x`, local `1.35-1.37x` and remote CI `1.4056x` on run `49223559174`, both `<= 1.60x` PASS; D2 self-compile `1.43-1.52x <= 3x` PASS; tape compile time ratio ~`10.5x` recorded only, monotone non-increasing), v0.5.127 <=1.30x / <=1.60x, v0.5.128 <=1.20x / <=1.50x, v0.5.129 tentative <=1.12x / <=1.40x. Ratchets are not relaxed without an owner decision. On 2026-12-14 the Tape track moved two versions later in total (v0.5.123 updated Tape checks but shipped no Tape backend or libc implementation changes; v0.5.124 put the Windows in-process run first); on 2026-12-15 the owner authorized `cc` to tighten per-release interim ratchets monotonically under this rule while keeping 1.05x / 1.25x as the T3a default-backend switch gate. |
| D3 | If performance misses at v0.5.128 but all G1 gates pass, Windows may switch first; Linux and macOS keep the legacy default. |
| D4 | No DWARF or PDB in tape2 for now. |
| D5 | P6 nn rejoin is **paused** until explicitly resumed. |
| D10 | **Concurrency model (1:1 OS threads, no M:N green-thread runtime)**: `cx` targets 1:1 OS threads (`pthread` / Win32) rather than an M:N user-space scheduler. Reasons: (1) avoids embedding a large runtime scheduler and segmented/copying stack machinery in every `cx` binary and `cx.com` slice; (2) preserves direct, zero-wrapper compatibility with blocking OS syscalls, C/FFI libraries, signals, and native debuggers across all six targets; (3) keeps thread-local `errno`/TLS and `CXTB` cache locking simple and deterministic. |
| D6 | On the Tape track, v0.5.122 was gates only (done: six `tape-*` gates); the libc gap fixes started in v0.5.124 (13 remain) and close in v0.5.125. |
| D7 | AOT, JIT and FFI share one design: one tape, one lowering core that emits a code image (sections, symbols, relocations, imports), two sinks (in-memory W^X load for `cx run`; ELF, Mach-O, PE or object file for `cx build`), one FFI calling convention from `facts/tape-lower-abi.tsv`. Gate `tape-tri-parity`: JIT, AOT, FFI to the system library and own libc give equal output. |
| D8 | FFI links only OS libraries and cx.com host functions, never a third-party toolchain; `cx run` links the system libraries by default, `cx build` still embeds its own libc by default (system libraries are an explicit option). |
| D9 | AOT cache (owner direction 2026-12-14, replaces the `.so`/`.dylib` plan): every tape module is lowered once into a block data file (`CXTB`, never an executable or library on disk) and mapped into memory to run. `.text` is position-independent with no text relocations; imports, host and OS symbols go through a per-block GOT in the RW region, so Linux maps `.text` from the file as RX and processes share physical pages; the copy-and-relocate path covers `noexec` mounts, SELinux denials, macOS arm64 (`MAP_JIT`) and Windows (the v0.5.124 in-process loader). Three protections: `.text` RX, `.rodata` R, data RW. Key: tape version, opset, target, cx version and build, canonical codegen options, dependency block keys and tape bytes, hashed with SHA-256; the bytes executed are the bytes hashed; owner-only 0700 cache directory; atomic writes; size cap with eviction that never removes a mapped block. std and pkgs blocks are shared by all programs. Extension: thin artifacts reference shared std/pkgs/runtime blocks from the same cache; `cx run` thin by default, `cx build` self-contained by default (`--thin` opt in). Gates G2-d (self-contained size <=1.0x default), G2-e (thin <=15% of self-contained), G2-f (cold first run <=2x full compile, half-warm <=50%, warm <=+10 ms over today's cache hit), G2-g (thin vs self-contained bench <=1.03x), plus page sharing and fallback gates. Design `plans/p5-aot-block-cache.md`. |

### 6.4 Assembly, Intrinsics, and Builtins Policy (`plans/asm-and-builtins.md`)

- **No general inline assembly (reopened only by Chairman decision)**: `cx` does not plan to
  support GCC extended inline assembly, `.s`/`.S` assembly files, `-S`, or `-c`. Maintaining a
  text assembler and constraint solver conflicts with `cx`'s small single-APE binary, module
  boundaries, and byte-identical `G2==G3` self-host reproducibility. Starting in v0.5.128,
  unsupported inline `asm` will be rejected with an actionable diagnostic suggesting the
  replacement builtin (A4).
- **Targeted compatibility (v0.5.128+ / v0.5.129)**: Starting in v0.5.128, `cx` will support
  assembly symbol labels on file-scope `extern` variables and function declarations (A1), the
  empty compiler memory barrier `__asm__ volatile("" ::: "memory")` as a real compiler scheduling
  barrier (A2), and explicit typed builtins (`__has_builtin`, bit/overflow ops with
  `clz(0)/ctz(0)` defined as bit width, `__builtin_readcyclecounter`, and x86_64
  `__builtin_ia32_rdtsc`/`<cpuid.h>`, A3a), followed in v0.5.129 by GCC `__atomic_*` and
  `__sync_*` source families (A3b; C11 `<stdatomic.h>` and `_Atomic` follow in v0.5.130), tracked in
  `facts/builtins-support.tsv` across all six targets (`lnx`/`osx`/`win` x `x86_64`/`arm64`).
- **Performance via Tape lowerer intrinsics (Track L / L0b, v0.5.128+)**: Measured hot spots
  (`memcpy`, `memset`, `memcmp` in v0.5.128; SHA-256 in v0.5.129) will be lowered directly to
  per-target machine code inside the Tape lowerer using runtime CPU dispatch only (never
  host-CPU compile-time specialization) and differentially verified byte-for-byte against a
  portable C twin.

Still deferred, each with its entry condition: P9 S3 (system libc by default; needs D7 parity and
fallback checks green); P8 CXC replacing APE (needs native coverage and real-user evidence);
quality Q3/Q6/Q7 and reuse R5/R6/R7 (`plans/quality-next.md`, `plans/reuse-design.md`).
