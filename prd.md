# cx — product requirements and project map

## Status

| Field | Value |
|---|---|
| Active | `v0.5.137` |
| Latest released | `v0.5.136` |
| Logic arm (`cx.com`) | Active default (`~/.local/share/cx-lgc/<tag>/cx.com`) |
| NN arm (`cx-nn.com`) | Paused (no active release target) |
| Spec version | Current (`v0.5.137`; history lives in `release/` and `git log`) |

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

- Compiler and runtime: `plans/asm-and-builtins.md`, `plans/check-native-entry.md`, `plans/indirect-call-abi.md`,
  `plans/g6-embed-blob.md`, `plans/p5-aot-block-cache.md`, `plans/p5-tape-ir-design.md`,
  `plans/p9-libc-bridge.md`,
  `plans/runtime-single-source.md`, `plans/tape-bench-metric.md`, `plans/threads-design.md`,
  `plans/track-l-thin-slices.md`, `plans/wasm32-design.md`.
- Interfaces and platforms: `plans/p2-cli-design.md`, `plans/p3-workspace-design.md`,
  `plans/p4-spec-design.md`, `plans/p7-borrow-design.md`, `plans/p7-safedel-under.md`, `plans/p7-safety-design.md`,
  `plans/p8-cxc-container.md`, `plans/win-pe-unwind.md`, `plans/win-utf8-argv.md`.
- Quality and tooling: `plans/devsvc-eval.md`, `plans/north-star.md`, `plans/quality-next.md`,
  `plans/reuse-design.md`, `plans/test-strategy.md`, `plans/unisacc-tools-triage.md`.

## 3. Roadmap

Historical releases through `v0.5.135` are archived in `release/notes-v*.md` and `git log`.

| Version | Scope | Exit gate |
|---|---|---|
| v0.5.136 | Released: per-unit `static` linkage isolation (`CXM-static-cross-unit`), POSIX `cx_runv_timeout`, C99 `&a[N]` one-past-the-end (G25), older Windows `kernel32` floor, arena 128 KiB + `mremap`, per-unit preprocessor reset, base-surface derived `#include` refusal, `std.lock` -> `e4e3fd3d` | Signed 6-target release; 6/6 native CI green |
| v0.5.137 | Active: `facts/target-envelope.tsv`, legacy backend bugfix-only freeze (`check-legacy-freeze.cx`), doc-state enforcement (`check-doc-state.cx` + `prd.md` + `plans/p9-libc-bridge.md`), `base/` skeleton + prelude macro gate, Tape OOB dereference `a[n]` trap (T3a hard gate), x86_64 `&s.a[i]` bounds check, `windows-signing.yml` m4pro-first routing | All v0.5.137 freeze gates green; 6/6 native CI green |
| v0.5.138 | Planned: per-cell native probes for `facts/target-envelope.tsv`, wasm M1 (part 1) | Native envelope probes + wasm M1 stage-1 green |
| v0.5.139 | Planned: ARM64 T3a (Tape default on ARM64) + TLS 1.2 | ARM64 T3a & TLS 1.2 native gates green |
| v0.5.140 | Planned: wasm M1 (complete) + base sealing (F5/F6/F8/F9 freeze) | wasm M1 end-to-end acceptance + 6-target probe suite green |
| v0.5.141-v0.5.142 | Planned: post-M1 stabilization and Track L M1/M2 progression | 6/6 native CI green |
| v0.5.143 | Planned: M3 review gate (including Linux dynamic libc S3 review) | M3 readiness review signed off |
