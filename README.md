English | [Chinese](README_zh.md)

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
-->

<a id="what"></a>
# cx

**`partnernetsoftware/cx` is the source and distribution repository for `cx`, the single-file native C99 and `.cx` toolchain.**

Source version: [`v0.5.102`](VERSION). See the [release notes](release/notes-v0.5.102.md) for changes and known issues, and [GitHub Releases](https://github.com/partnernetsoftware/cx/releases) for published downloads.

Use `cx run examples/hello.cx a b`, `cx build examples/hello.cx -o hello`, or
`cx check examples/hello.cx`. `cx test [PATH]` runs files ending in `_test.cx`
or `_test.c` without arguments (default: `tests/`). Run `cx help` for usage.

Arm distribution: download `cx.com` and run `./cx.com --install` (extracts and SHA256-verifies the native binary into `~/.local/share/cx-lgc/v<VER>/cx` and symlinks `~/.local/bin/cx`, keeping previous versions for rollback; zero external interpreters). `cx-nn.com` is the experimental NN arm (`~/.local/share/cx-nn/<tag>/cx-nn.com`).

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
| [`std.lock.tsv`](std.lock.tsv) | Single commit for the external `cx-pkgs` checkout | Set `CX_PKGS` or use `~/repos/cx-pkgs`; development gates require an exact, clean checkout |
| [`cli/`](cli/) / [`compiler/`](compiler/) / [`include/`](include/) / [`spec/`](spec/) | Product CLI, clean compiler/encoder snapshot, headers, and `.cx` spec | Slot boundaries defined for automated `release-exec` export |
| [`examples/`](examples/) / [`tests/conform/`](tests/conform/) | Runnable `.cx` samples (`hello.cx`, `cx.toml.example`) & `<30s` smoke suite | Starter examples & conformance scope ready |
| [`release/`](release/) | Public release notes, `SHA256SUMS`, and build receipts | Ready for `v0.2.0` |

<a id="docs"></a>
## Documentation & Handshake Specs

- **Architecture & Brand Blueprint:** [English (`docs/BLUEPRINT.md`)](docs/BLUEPRINT.md) · [Chinese (`docs/BLUEPRINT_zh.md`)](docs/BLUEPRINT_zh.md)
- **GCC and Clang host drivers:** [English (`docs/HOST-DRIVERS.md`)](docs/HOST-DRIVERS.md) · [Chinese (`docs/HOST-DRIVERS_zh.md`)](docs/HOST-DRIVERS_zh.md)
- **`cx` CLI & `cx.toml` / `cx.lock` Spec:** [English (`docs/CLI-AND-PKG-SPEC.md`)](docs/CLI-AND-PKG-SPEC.md) · [Chinese (`docs/CLI-AND-PKG-SPEC_zh.md`)](docs/CLI-AND-PKG-SPEC_zh.md)
- **`v0.2.0` Cutover Handshake Checklist:** [English (`docs/CUTOVER-CHECKLIST.md`)](docs/CUTOVER-CHECKLIST.md) · [Chinese (`docs/CUTOVER-CHECKLIST_zh.md`)](docs/CUTOVER-CHECKLIST_zh.md)

<a id="license"></a>
## License

Dual-licensed under [MIT](LICENSE-MIT) or [Apache-2.0](LICENSE-APACHE), at your option.
