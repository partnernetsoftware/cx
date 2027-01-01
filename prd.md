# cx — product requirements and project map

## Status

| Field | Value |
|---|---|
| Active | `v0.5.165` (in development) |
| Latest released | `v0.5.164` ([release notes](release/notes-v0.5.164.md)) |
| Logic arm (`cx.com`) | Active default (`~/.local/share/cx-lgc/<tag>/cx.com`) |
| NN arm (`cx-nn.com`) | Paused (no active release target) |
| Spec version | Current (`v0.5.165`; history lives in `release/` and `git log`) |

Single source for what cx is, where things are, what is done and what is next. Rules for agents
are in `AGENTS.md`. Product vision and positioning: `docs/BLUEPRINT.md` (this file wins on
conflicts about current state). Update the "Status" and "Roadmap" sections in place; never append
history here.

## Direction: one back end, one language, all the way down

One file of a few megabytes compiles, runs and tests programs on six targets, without a runtime to
install and without another toolchain. Every program is to go through one representation, Tape: what
is improved there once is improved on every target. A correct result comes before everything below
(D3 in `plans/north-star.md`); the rest is in order of work.

### 1. One back end

- Tape is the only back end on all six targets since v0.5.159.
- A target gets no more repairs of the older code generators once it has switched. When all six have
  switched, those generators are archived under a tag and removed from the tree and from `cx.com`.
- Done when, on all six targets: the whole test corpus passes on Tape, the compiler built by itself
  through Tape is a fixed point, and every valid program that the older generators build and run
  correctly also builds and runs correctly on Tape.

### 2. No silent error

- The goal: every run-time memory error is refused by the compiler, proved impossible, or reported at
  run time with file, line and kind.
- Order: arrays and known sizes, pointers that carry a count, use after free, stack overflow and
  exhausted memory, null. New checks go into the Tape path only.
- Done when every case of the memory-safety test set is caught on all six targets in a normal build.
  The share of checks that is proved, and so costs nothing at run time, is published with each release.

### 3. Speed that stays

- The time of Tape code against `gcc -O2` on `bench/` is measured at the switch and published.
- Steps: cheaper calls, registers kept across blocks, loops over bytes and arrays, inlining of small
  functions, then a second, optimising tier that works on the same Tape.
- Goals, not promises: within 2 times `gcc -O2` first, then 1.5 times (D6), then 1.3 times. Each step
  needs a measured gain on real programs and the same results on all targets.

### 4. An ecosystem that is used, not counted

- Real software is the test: a shell compared with bash on thousands of scripts, a bundler compared
  file by file with an established one, a proof checker that accepts a large mathematical library,
  network protocols that talk to other implementations.
- Each package has a contract, a version, a hash and checks on every target it names. A fault found in
  an application is repaired in the layer it belongs to, not worked around.
- A newcomer, human or agent, must be able to write a correct program from the guide alone.

### 5. Then the system itself

- From v0.6 on the same language is to reach down to an operating system, first as a guest in our own
  virtual machine.

### How we work

- Measure first, and publish the number also when it is a bad one.
- A test is never weakened to become green. A fault gets a small case before it gets a repair.
- What is not supported is refused early and clearly, never answered wrongly.
- A hard item is split until its first part can be finished; the goal is not lowered.

## 1. What cx is

- `cx.com`: one Actually Portable Executable that compiles and runs C99 and the `.cx` dialect,
  emits native ELF / Mach-O / PE for six targets (linux/macos/windows x x86_64/arm64), and pins
  `std/` + `pkgs/` via `std.lock.tsv` (`partnernetsoftware/cx-pkgs`).
- Goals (North Star D1-D12, see `plans/north-star.md`): zero silent wrong values (D3) always comes
  first, followed by six-target C99/POSIX conformance (D1-D2), competitive `-run`/compile/codegen
  speed (D4-D6), memory-safety checks (D7), single-APE portability and byte-identical
  reproducibility (D8-D9), developer/agent ergonomics (D10-D11), and small compiler binary (D12).
- Design rules: small, fast, modular, memory-safe; no user-facing inline assembly, `.s` assembler,
  `-S`, or `-c`.
- **C stays behind a module.** C99 is hard to maintain because its pointers, headers and macros have no clear border. In cx, C99 code lives in `.c` modules (`#pragma cx module`, `#pragma cx export`), and `.cx` code reaches it only with `#pragma cx use`. Only exported names cross; macros and header names never do. The C library is no exception: what the implicit prelude does not have comes from a module that exports it, and the prelude does not grow to replace headers; the one exception is `jmp_buf`, `setjmp` and `longjmp` (rule A3b in `plans/c-modules.md`), which no module can hold. A `.cx` file must not contain `#include`; from v0.5.161 the compiler and `cx check` refuse it. From v0.5.162 there is no exception, also not for the library. A `.cx` file also does not declare by hand a function that is defined somewhere else, with or without `extern`: it comes from a module (rule A6 in `plans/c-modules.md`; a warning from v0.5.164, then a refusal).

### Hard rules and who guards them

| Hard rule | Guarded by |
|---|---|
| No `#include` in `.cx` files | The compiler and `cx check` in every `.cx` file, without a list of exceptions from `v0.5.162`; `tools/check-no-include.cx` (`no-include`) in our own repositories (`plans/c-modules.md`) |
| No function declared by hand in `.cx` files (rule A6 in `plans/c-modules.md`) | In part. `cx check` warns since `v0.5.164`, and since `v0.5.165` also when the module comes into the program only through another module. In our own repository the gate `declared-by-hand` lets the list `facts/declared-by-hand.tsv` only get shorter. Planned: from `v0.5.166` the compiler refuses it when the function is defined in a module of the program; the rest is refused when `cx`, `cx-pkgs` and `moltbaby` have none left |
| No `-include` CLI option | Compiler CLI (`unknown option or excess input: -include`) |
| C99 code behind `.c` modules (`#pragma cx module`, `#pragma cx export`), reached only via `#pragma cx use` | The compiler from `v0.5.161`, with `tools/check-c-modules.cx` (`plans/c-modules.md`) |
| `.cx` code is safe by default | In part. A file with `#pragma cx safe` is checked in every build. Since `v0.5.163` `cx check` looks at every `.cx` file, warns about what it proves wrong and counts what it cannot prove (`tools/check-default-safety.cx`). Since `v0.5.165` an ordinary build gives these warnings, too (`tools/check-build-safety.cx`); it can be silent behind some macros. A later release refuses (`plans/p7-safety-design.md`) |
| No user-facing inline assembly, `.s` assembler, `-S`, or `-c` | Compiler front end / CLI |
| Tape is the only back end on all six targets | Compiler build + `tools/check-backend-split.cx` |
| No silent wrong values (D3) across six targets | `tools/check-diff-oracle.cx`, `tools/check-syntax-matrix.cx`, `tools/check-tcc-oracle.cx`, native 6-target CI |
| Byte-identical self-host reproducibility (`g2 == g3`) | `tools/prepush-gates.cx` (`selfhost`, `tape-selfhost`) |
| `std/` and `pkgs/` pinned via `std.lock.tsv` (no hand-maintained copies in `cx`) | `tools/check-std-lock.cx` (`std-lock-gate`) |
| No external interpreters in product, tools, or CI | `tools/check-no-interpreter.cx` (`no-interpreter`) |
| No gcc and no clang in our own work: building, testing, measuring (`plans/own-tools-only.md`) | `tools/check-no-foreign-cc.cx`, since `v0.5.165`: it reads the whole tree and refuses a call of gcc, clang or MSVC; no exception is left. The one exception is the product `cx-gcc.com` and `cx-clang.com` |
| Documentation matches live tree | `tools/check-doc-state.cx` (`doc-state`) |

## 2. Repository map

- `src/`: compiler front-end, Tape IR/lowerers, and
  ELF/Mach-O/PE object emitters.
- `facts/`: single-source fact tables (`prepush-gates.tsv`, `base-surface.tsv`, `size-baseline.tsv`,
  `target-envelope.tsv`, `base-escapes.tsv`, `compile-ir-accepted.tsv`, ratchets, and baselines).
- `tools/`: `.cx` verification gates, builders, and generators (`prepush-gates.cx`, `prepush-guard.cx`,
  `check-doc-state.cx`, `check-freeze-exceptions.cx`, `ape-pack.cx`, etc.).
- `tests/`: differential oracle, syntax matrix, Tape parity, atomic/time families, and real corpus.
- `plans/`: current active design documents (no dated appendices or superseded history).
- `release/`: frozen release notes and signing policy (`release/notes-v*.md`).

### Design index

This index registers maintained design documents; the roadmap below tracks the release schedule. A finished or
replaced plan moves to `archive/plans/` with a row in `archive/README.md`.

- Direction: `plans/north-star.md`, `plans/quality-next.md`, `plans/test-strategy.md`; the layers of the test suite are in `tests/README.md`.
- v0.5.161, modules: `plans/c-modules.md`, `plans/pragma-use-in-if.md` (in v0.5.162).
- v0.5.162 and later, memory safety: `plans/p7-safety-design.md`, `plans/p7-borrow-design.md`, `plans/safety-reuse-design.md`, `plans/check-native-entry.md`.
- Library and threads: `plans/p9-libc-bridge.md`, `plans/threads-design.md`, `plans/cxrt-private-names.md`, `plans/p7-safedel-under.md`.
- Calls, images and systems: `plans/indirect-call-abi.md`, `plans/o1-abi-matrix.md`, `plans/win64-unannotated-fnptr-abi-design.md`,
  `plans/linux-strict-host-interop.md`, `plans/darwin-declared-libsystem-imports.md`, `plans/win-pe-unwind.md`, `plans/win-utf8-argv.md`,
  `plans/g6-embed-blob.md`, `plans/asm-and-builtins.md`.
- Compiler structure: `plans/track-l-thin-slices.md`, `plans/host-interface-v2.md`, `plans/fe-cache-design.md`, `plans/p5-aot-block-cache.md`.
- Scope of a version, item by item: `plans/scope/`.
- Interfaces: `plans/p2-cli-design.md`, `plans/p3-workspace-design.md`, `plans/p4-spec-design.md`.
- Not scheduled: `plans/p8-cxc-container.md`, `plans/wasm32-design.md`, `plans/nightly-audit-artifacts.md`.

## 3. Roadmap

A plan holds when it stands here or in `plans/` on the version branch. A message or a draft elsewhere is not a plan.

Historical releases through `v0.5.155` are archived in `release/notes-v*.md` and `git log`.

| Version | Scope | Exit gate |
|---|---|---|
| v0.5.164 | Released: a function that a module keeps to itself is out of reach for `.c` files, too, and is never exchanged for one of the same name in another file; C modules share a structure of a header; `cx check` warns about functions declared by hand | Signed public assets verified |
| v0.5.165 | Active, theme "do each thing once": every file is read and scanned once in a run; ordinary builds warn about proved faults, where the front end marks a function and the checker confirms it (`plans/p7-safety-design.md`, section 10). After that the time is measured again and decides which parts of the cache for library modules are built (section "Later", first item). Side work without a change of the source: the counts for the shared compiler | The same program bytes, messages and exit codes as before over `std/`, `pkgs/` and the self build on all six targets; for each cache that is built, the same with and without it, a stale and a damaged entry are both ignored, and a run without entries takes at most 1.05 times as long as before |
| v0.5.166 | Planned, theme "the compiler as one shared Tape", first step: every call of the system goes through one interface with a version; the two Linux slices come from one Tape, as a side file that is not shipped (section "Later", One compiler). With it, as the tool to look at that Tape: `cx` prints the canonical Tape text of a file or of one function | The shared part has no branch on the system it runs on; both slices build the compiler with the same bytes as the shipped one. The printed text of every file of `std/` and of the self build is read back and gives the same machine code; a dense `switch`, a long string and a `section(".text")` object are cases |
| v0.5.167 | Planned, theme "Tape as a checked contract": a checker for Tape text and `tapebin` (gap G3 of `spec/tape-v1.md`): labels, registers, balance of the expression stack, shape of calls; the calling convention in writing (G1, G2); one defined result for division by zero and conversion of NaN (G4, G5) | Everything that the front end writes for `std/`, `pkgs/` and the self build passes; each class of fault has a case that is refused with its line; the same results on both processors |
| v0.5.168 | Planned: the shared compiler on macOS and Windows, and faster code from Tape, measured on the compiler itself and on the Lean checker of `cx-pkgs`, which needs 25 to 30 minutes for mathlib where the same source built with `gcc -O2` needs 12 | The rules of `plans/track-l-thin-slices.md`, section 1, on all five slices |
| v0.6 | Aim: `cx.com` ships with one shared compiler and runs a delivered `.tape` file; start parts in machine code follow routine by routine | The checker, the contract and the shared compiler above are done |

A version has one theme. Beside it each version closes lines of memory safety and of modules; which ones stands in `plans/p7-safety-design.md`, section 11, and
`plans/c-modules.md`, section E. The refusal of functions declared by hand (rule A6) comes in two parts: v0.5.166 refuses a function that is
defined in a module of the program; the rest has no fixed version and comes with the first
release after `cx`, `cx-pkgs` and `moltbaby` have none left, together with modules for the six names that `.cx` files reach on
macOS without one (`gettimeofday`, `statfs`, `sysctl`, `sysctlbyname`, `sysctlnametomib`, `malloc_zone_from_ptr`). A repair of a
wrong value goes into the next version, whatever its theme.

### Later, without a version yet

Work that is wanted but waits for free hands. An item moves into the table above when a version takes it.

- **Lint (`cx check`) in an instant.** A check that takes no time is run before every commit, so its speed is part of the
  quality of the software. Measured on 2026-12-30 with v0.5.160 on a 16-core x86_64 Linux machine: 595 files take
  25 s with 6 processes (131 s of processor time). A file without modules takes 11 ms. A file that uses `sys.proc`
  takes about 190 ms, however short it is: each run reads the same standard modules again. Two steps are missing:
  `cx check` takes several files as one program, so a repository needs one process for each file; and nothing keeps
  the checked interface of a module for the next file. Goal: the same 595 files in less than 1 s, with the same
  messages and exit codes as one run for each file.
  The same cache serves `cx build` and is planned for v0.5.165. Measured on 2026-12-31 with v0.5.162 on the same
  machine, median after a one-line edit: hello 16 ms, `cxgrep` 361 ms, `cxsh` 906 ms, `cxemu` 1770 ms, `cx` itself
  2225 ms. Nine library modules with an empty `main` take 440 ms, 315 ms of them for reading and parsing, so the cache
  is expected to bring `cxsh` to about 630 ms. An edit of `cxsh` in less than 100 ms needs reuse of single functions
  and has no version; it is decided after the cache is measured.
- **Faster compiler through better code.** The same compiler source built by gcc -O2 compiles `cxsh` in about 450 ms,
  built by itself in about 950 ms (2026-12-31, one run). The time is spread over many functions, no single one is the
  cause. Better code from Tape makes every build faster, without a cache.
- **Tape opset 3** (`spec/tape-v1.md` has opsets 1 and 2): not scheduled. A prototype has to show a measured gain
  first, and the memory safety releases come before it. Work on GPU programs need not wait for it: `gpu.kern` in
  `cx-pkgs` already has types, loops and branches.
- **One compiler in `cx.com` instead of five** (`plans/track-l-thin-slices.md`, direction approved by the owner on
  2026-12-21). `cx.com` of v0.5.162 has 7.1 MB: each of its five slices holds a complete compiler, and 0.11 MB are shared. The
  common logic moves into one shared Tape, and each slice keeps a small start part, first in C, then routine by routine in
  machine code from our own encoders. It waited for the old back ends to go, which v0.5.159 did; that also removes two
  obstacles of the plan, about 41 % of the code to move and the comparison with a faster old back end. Steps: v0.5.165 measures
  size, start and speed again with the compiler of today; v0.5.166 builds the two Linux slices from one Tape as a side file
  that is not shipped; macOS and Windows follow, then the machine code. The first start after an install gets slower, because the
  Tape is lowered then (estimate of the plan: 1.2 to 1.6 s); that is decided with the measured value before it ships.
  The purpose is one place for each thing, not a smaller file; the size only follows. It is judged by these: the shared part
  has no branch on the system it runs on; every call of the system goes through one interface with a version; a correction or a
  faster code pattern is made once and reaches every slice; a new platform needs a start part and a code generator, not a
  change in the shared part. Each step reports these counts first and the bytes last, and a step that only saves bytes is not
  taken.
- **Proofs for what the checker cannot prove** (agreed with the cx project on 2026-12-31; from v0.5.165 on each version
  proves at least one more real module). Two parts exist in `cx-pkgs`, and neither is
  connected to the compiler. `pkgs/lean` checks proofs written for Lean 4 and accepts its large mathematical library.
  `pkgs/proof` is a small proof kernel with a translator for a part of C; in its integer model of today it has proved small
  functions of base64 and hexadecimal text. Results of its first model do not count until they are proved again.
  - First step, v0.5.165: three small functions where a wrong number becomes a wrong memory access: in `std/` a check of a length
    before
    a copy and a narrowing conversion, and in `cxsshd` the check of a length that comes from the other side. The cx project proves them.
  - A proof runs as a gate: it is checked again on every change of the function, names each assumption that it uses, and fails when
    the function changed and the proof did not.
  - Then `cx check --unproven` leaves out a place that such a proof covers. A proof shows that the code meets the contract as
    written, not that the contract is right, so the tests stay.
- **Large data stays on the disk** (asked for by the owner on 2026-12-31). A program that reads more data than fits in memory maps the
  files, so that the operating system decides what stays in memory. The first user is the Lean checker of `cx-pkgs`: 11.7 GB
  for mathlib today, the goal is a box with 4 GB; its steps are in `pkgs/lean/README.md` there. What it lacks in `sys.mem` or
  in the compiler goes to the front of the next version.
- **Tape as an interface** (proposed on 2026-12-31): export in v0.5.166, a checker in v0.5.167, and then Tape as input
  (a delivered `.tape` file is run or built), which is the aim for v0.6. Input waits for the checker, for a written calling
  convention (gaps G1 and G2 of `spec/tape-v1.md`), and for one defined result where the targets differ today (division by
  zero, conversion of NaN: G4 and G5). Tape has no types (G12), so none of the safety checks of `.cx` hold for it: a program
  reaches Tape input through a module, as it does with C.
  A file made today belongs to one target. One file for all six is possible only in the hosted profile of
  `plans/track-l-thin-slices.md`, the two Linux processors first. A newer `cx` promises to read old files from the first
  opset made for delivery, not from opsets 1 and 2: the file then names its opset, its profile, the versions of the runtime
  contract and of the host table, and what it imports. A delivered file is trusted like an executable.
