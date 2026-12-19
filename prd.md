# cx — product requirements and project map

## Status

| Field | Value |
|---|---|
| Active | `v0.5.139` |
| Latest released | `v0.5.137` |
| Logic arm (`cx.com`) | Active default (`~/.local/share/cx-lgc/<tag>/cx.com`) |
| NN arm (`cx-nn.com`) | Paused (no active release target) |
| Spec version | Current (`v0.5.139`; history lives in `release/` and `git log`) |

Single source for what cx is, where things are, what is done and what is next. Rules for agents
are in `AGENTS.md`. Product vision and positioning: `docs/BLUEPRINT.md` (this file wins on
conflicts about current state). Update the "Status" and "Roadmap" sections in place; never append
history here.

## 1. What cx is

- `cx.com`: one Actually Portable Executable that compiles and runs C99 and the `.cx` dialect,
  emits native ELF / Mach-O / PE for six targets (linux/macos/windows x x86_64/arm64), and pins
  `std/` + `pkgs/` via `std.lock.tsv` (`partnernetsoftware/cx-pkgs`).
- Goals (North Star D1-D12, see `plans/north-star.md`): zero silent wrong values (D3) always comes
  first, followed by six-target C99/POSIX conformance (D1-D2), competitive `-run`/compile/codegen
  speed (D4-D6), memory-safety checks (D7), single-APE portability and byte-identical
  reproducibility (D8-D9), developer/agent ergonomics (D10-D11), and small compiler binary (D12).
- Design rules: small, fast, modular, memory-safe; no user-facing inline assembly, `.s` assembler,
  `-S`, or `-c`; no `#include` in `.cx` outside L0 `std/`.

## 2. Repository map

- `src/`: compiler front-end, Tape IR/lowerers, legacy x86_64/arm64 codegens (bugfix-only freeze),
  and ELF/Mach-O/PE object emitters.
- `facts/`: single-source fact tables (`prepush-gates.tsv`, `base-surface.tsv`, `size-baseline.tsv`,
  `target-envelope.tsv`, `base-escapes.tsv`, `compile-ir-accepted.tsv`, ratchets, and baselines).
- `tools/`: `.cx` verification gates, builders, and generators (`prepush-gates.cx`, `prepush-guard.cx`,
  `check-doc-state.cx`, `check-legacy-freeze.cx`, `ape-pack.cx`, etc.).
- `tests/`: differential oracle, syntax matrix, Tape parity, atomic/time families, and real corpus.
- `plans/`: current active design documents (no dated appendices or superseded history).
- `release/`: frozen release notes and signing policy (`release/notes-v*.md`).

### Design index

This index registers maintained design documents; the roadmap below tracks the release schedule.

- Compiler and runtime: `plans/asm-and-builtins.md`, `plans/bootstrap-pin-v0.5.139-eval.md`, `plans/check-native-entry.md`, `plans/cxrt-private-names.md`, `plans/indirect-call-abi.md`,
  `plans/g6-embed-blob.md`, `plans/p5-aot-block-cache.md`, `plans/p5-tape-ir-design.md`,
  `plans/o1-abi-matrix.md`, `plans/p9-libc-bridge.md`,
  `plans/runtime-single-source.md`, `plans/tape-bench-metric.md`, `plans/threads-design.md`,
  `plans/track-l-thin-slices.md`, `plans/wasm32-design.md`.
- Interfaces and platforms: `plans/p2-cli-design.md`, `plans/p3-workspace-design.md`,
  `plans/p4-spec-design.md`, `plans/pragma-use-in-if.md`, `plans/p7-borrow-design.md`, `plans/p7-safedel-under.md`, `plans/p7-safety-design.md`,
  `plans/p8-cxc-container.md`, `plans/win-pe-unwind.md`, `plans/win-utf8-argv.md`.
- Quality and tooling: `plans/devsvc-eval.md`, `plans/north-star.md`, `plans/quality-next.md`,
  `plans/reuse-design.md`, `plans/test-strategy.md`, `plans/unisacc-tools-triage.md`.

## 3. Roadmap

Historical releases through `v0.5.137` are archived in `release/notes-v*.md` and `git log`.

| Version | Scope | Exit gate |
|---|---|---|
| v0.5.138 | Freeze rehearsal and release verification | All v0.5.138 freeze gates green; 6/6 native CI green |
| v0.5.139 | Active (`F3`, `F11`): migrate `libc` sources into `base/libc/` (starting with `string` and `ctype`, byte-identical `cx.com`), `__cx_` full-prefix user refusal, ARM64 T3a (Tape default on ARM64), and TLS 1.2 | Byte-identical `cx.com` + ARM64 T3a & TLS 1.2 native gates green |
| v0.5.140 | Planned (`F5`, `F6`, `F8`, `F9`): channel surface freeze (`std`, `pkgs` L1, formats, CLI), wasm M1 (complete), and Track L M1 (`CXSH0001` shared tail; owners: `cc` design, `agy1` implementation, `agy0` review; slipped from `v0.5.134`) | Channel freeze gates + wasm M1 + Track L M1 report green |
| v0.5.141 | Planned (`F3`, `F4`): base consolidation and Track L M2 prep (`cx_fp_literal` priority) | 6/6 native CI green |
| v0.5.142 | Planned (`F3`, `F4`): earliest base freeze (8-capability complete basis) and Track L M2 (`cx_fp_literal` first Tape-AOT module; slipped from `v0.5.136`) | 8-capability 6-target probe suite green |
| v0.5.143 | Planned (`F3`/`F4` follow-up): M3 review gate (including Linux dynamic libc S3 review) | M3 readiness review signed off |
