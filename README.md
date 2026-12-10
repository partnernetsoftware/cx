English | [中文](README_zh.md)

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
-->

<a id="what"></a>
# cx

**`partnernetsoftware/cx` is the public product storefront, distribution hub, and curated source release home for the `cx` toolchain (`cx.com`), launching at the `v0.2.0` baseline.**

> **Status (Pre-v0.2.0 Product Scaffold):** Active compiler/kernel incubation (`v0.1.16` / `v0.1.17`) and standard-library extraction (`STD-1`..`STD-8` into `cx-pkgs/std/`) are currently underway in [partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) and `partnernetsoftware/cx-pkgs`. Once `check-v01x-exit` passes and **`v0.2.0`** is qualified, `cx.com` will ship here via automated clean snapshot releases—without importing internal R&D ledgers, multi-agent worktree locks, or historical archives.

<a id="products"></a>
## Two Products: `cx-lgc.com` and `cx-nn.com`

Starting on the `v0.5.95` migration line, this repository hosts two self-contained APE compiler products side by side:

| Product | Arm | Entry Builder | Sources | Notes |
|---|---|---|---|---|
| `cx-lgc.com` | Logic arm | [`tools/build-cx-ape.cx`](tools/build-cx-ape.cx) | `src/`, `compiler/` | Self-hosting 5-target C99/`.cx` compiler (`gen2 == gen3` fixed point); byte-identical rename of the previous `cx.com` |
| `cx-nn.com` | NN arm | `tools/build-cx-nn.cx` | `nn/` | Neural/table-driven compiler arm migrated from `unisacc` freeze point `00a32678`; built and verified on `lnx/x86_64` first via [`cx-nn.yml`](.github/workflows/cx-nn.yml) |

<a id="positioning"></a>
## Brand Positioning: Why `cx` (Not a Raw `unisacc` Dump)

`cx` is a single-file native C99/`.cx` toolchain and script runner for `{Linux, macOS, Windows} × {x86_64, arm64}`, built by [PARTNERNET SOFTWARE](https://partnernetsoftware.com/):

- **One ~10 MB file, six native targets, zero external toolchain:** `cx.com` compiles and executes `.cx` directly in memory (~7 ms warm run-cache startup) or emits standalone ELF, Mach-O, and PE binaries with built-in C99/POSIX libraries.
- **Rust-inspired modularity without the toolchain tax:** `#pragma cx module / use / dock` enforces acyclic module graphs, symbol-level imports, and strict host-docking boundaries—paired with runtime handle/bounds checks in `v0.2.0` and staged `CXIF` static ownership contracts in `v0.3.0+`.
- **Three-Pillar Architecture:**
  1. **[partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) (Compiler Foundry):** Self-hosting bootstrap trains, NN/tape compiler tables, `opt-ledger` optimization loops, and 1,000+ internal verification batches.
  2. **`partnernetsoftware/cx` (This Repo — Flagship Storefront):** Signed `cx.com` releases, unified `cx` CLI (`run`, `build`, `test`, `pkg`, `check`, `self-update`), curated source snapshots, formal `.cx` spec, bilingual docs, and runnable examples.
  3. **`partnernetsoftware/cx-pkgs` (Library & Package Registry):** Unified home for `std/` (`STD-1`..`STD-8` core libraries pinned via [`std.lock.tsv`](std.lock.tsv)) and `pkgs/` (37+ SHA256-locked, offline-verified L1 standard extension packages).

<a id="layout"></a>
## Repository Scaffold Layout

| Path | Role | Pre-v0.2.0 State |
|---|---|---|
| [`install.sh`](install.sh) / [`install.ps1`](install.ps1) | One-line verified installers (`SHA256SUMS` checked) | Ready (guards cleanly until `v0.2.0` release is published) |
| [`std.lock.tsv`](std.lock.tsv) | Exact `cx-pkgs/std/` commit & per-module SHA-256 lock embedded in `cx.com` | Schema ready for `v0.2.0` snapshot exporter |
| [`cli/`](cli/) / [`compiler/`](compiler/) / [`include/`](include/) / [`spec/`](spec/) | Product CLI, clean compiler/encoder snapshot, headers, and `.cx` spec | Slot boundaries defined for automated `release-exec` export |
| [`examples/`](examples/) / [`tests/conform/`](tests/conform/) | Runnable `.cx` samples (`hello.cx`, `cx.toml.example`) & `<30s` smoke suite | Starter examples & conformance scope ready |
| [`release/`](release/) | Public release notes, `SHA256SUMS`, and build receipts | Ready for `v0.2.0` |

<a id="docs"></a>
## Documentation & Handshake Specs

- **Architecture & Brand Blueprint:** [English (`docs/BLUEPRINT.md`)](docs/BLUEPRINT.md) · [中文 (`docs/BLUEPRINT_zh.md`)](docs/BLUEPRINT_zh.md)
- **GCC and Clang host drivers:** [English (`docs/HOST-DRIVERS.md`)](docs/HOST-DRIVERS.md) · [中文 (`docs/HOST-DRIVERS_zh.md`)](docs/HOST-DRIVERS_zh.md)
- **`cx` CLI & `cx.toml` / `cx.lock` Spec:** [English (`docs/CLI-AND-PKG-SPEC.md`)](docs/CLI-AND-PKG-SPEC.md) · [中文 (`docs/CLI-AND-PKG-SPEC_zh.md`)](docs/CLI-AND-PKG-SPEC_zh.md)
- **`v0.2.0` Cutover Handshake Checklist:** [English (`docs/CUTOVER-CHECKLIST.md`)](docs/CUTOVER-CHECKLIST.md) · [中文 (`docs/CUTOVER-CHECKLIST_zh.md`)](docs/CUTOVER-CHECKLIST_zh.md)

<a id="license"></a>
## License

Dual-licensed under [MIT](LICENSE-MIT) or [Apache-2.0](LICENSE-APACHE), at your option.
