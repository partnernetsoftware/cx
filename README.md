English | [中文](README_zh.md)

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
-->

<a id="what"></a>
# cx

**`partnernetsoftware/cx` is the public product storefront, distribution hub, and curated source release home for the `cx` toolchain (`cx.com`), launching at the `v0.2.0` baseline.**

> **Status (Pre-v0.2.0 Architecture Placeholder):** Active compiler/kernel incubation (`v0.1.16` / `v0.1.17`) and standard-library extraction (`STD-1`..`STD-8` into `cx-pkgs/std/`) are currently underway in [partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) and `partnernetsoftware/cx-pkgs`. Once `check-v01x-exit` passes and the **`v0.2.0`** baseline is reached, `cx.com` will ship here via clean snapshot releases—without importing internal R&D ledgers, multi-agent worktree state, or historical archives.

<a id="positioning"></a>
## Brand Positioning: Why `cx` (Not a Raw `unisacc` Dump)

`cx` is not a full-history mirror of `unisacc`. It is a deliberately decoupled **three-repository product architecture** built by [PARTNERNET SOFTWARE](https://partnernetsoftware.com/):

- **One file, six native targets, zero external toolchain:** `cx.com` (~10 MB APE binary) compiles and executes C99 and `.cx` directly in memory (~7 ms warm run-cache startup) or emits standalone ELF, Mach-O (ad-hoc signed), and PE binaries for `{Linux, macOS, Windows} × {x86-64, arm64}`.
- **Rust-inspired modularity without the toolchain tax:** `#pragma cx module / use / dock` enforces acyclic module graphs, symbol-level imports, and strict host-docking boundaries—paired with runtime handle/bounds checks in `v0.2.0` and staged static ownership subsets in `v0.3.0+`.
- **Clean separation of Foundry, Product, and Library Ecosystem:**
  1. **`unisacc` (The Compiler Foundry):** Internal/open R&D incubator housing self-hosting bootstrap trains, NN/tape compiler tables, `opt-ledger` optimization loops, and 1,000+ internal verification batches.
  2. **`cx` (This Repo — The Flagship Product Storefront):** Clean snapshot releases of `cx.com`, the `cx` CLI surface (`run`, `build`, `test`, `pkg`, `fmt`, `check`), the formal `.cx` language specification, user-facing documentation, curated examples, and public conformance smoke tests.
  3. **`cx-pkgs` (The Library & Package Registry):** Both `std/` (byte-identical core/in-closure libraries extracted in `v0.1.17` `STD-1`..`STD-8`) and `pkgs/` (37+ L1 standard extension packages across TLS 1.3, X.509, HTTP, WebSocket, SMTP, SQLite, TSV, and CLI parsing), governed by `index.tsv` SHA256 locks and offline `check-<pkg>.cx` gates.

<a id="contents"></a>
## What Lives Inside `partnernetsoftware/cx` (vs. What Stays Out)

| Category | Inside `partnernetsoftware/cx` (`v0.2.0+`) | Kept Out (Lives in `unisacc` or `cx-pkgs`) |
|---|---|---|
| **Binary Releases** | Signed `cx.com` (`v0.2.0+`), `SHA256SUMS`, release notes, one-line installers | Pre-`0.2.0` `unisacc.com` historical candidates, `out/b1` staging artifacts |
| **Source Snapshot** | Curated compiler/driver/runtime sources & minimal L0 docking headers matching each `v0.2.x` tag | `plans/`, `archive/`, `devsvc` multi-agent locks, `opt-ledger.tsv`, NN synthesis scratchpads |
| **Libraries** | Thin built-in L0 closure (`cx.h` prelude + pinned `cx-pkgs/std/` manifest) | `std/*` & `pkgs/*` package sources, `index.tsv`, and per-package `check-*.cx` (live in `cx-pkgs`) |
| **Developer UX** | Unified `cx` CLI (`run/build/test/pkg`), `cx.toml` / `cx.lock` spec, `docs/`, `examples/` | Internal fleet scripts (`prerun-run`, `chain-verdict`, `bg-candidate`, `procguard`) |
| **Verification** | Fast public conformance & 6-target smoke suite (`tests/conform/`) | 1,085+ internal bootstrap/mutant/regression batches in `unisacc` |

<a id="docs"></a>
## Architecture & Productization Blueprint

Detailed design covering what `partnernetsoftware/cx` contains, how snapshot publishing works from `unisacc`, the four pre-cutover design answers, competitive positioning (vs. Rust, Node.js, QuickJS, Python), and `cx-pkgs` (`std/` + `pkgs/`) governance:

- **English Blueprint:** [docs/BLUEPRINT.md](docs/BLUEPRINT.md)
- **中文规划蓝图：** [docs/BLUEPRINT_zh.md](docs/BLUEPRINT_zh.md)
