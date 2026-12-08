# `cx` Product Storefront & Ecosystem Blueprint (`v0.2.0` Baseline)

[中文版 (Chinese)](BLUEPRINT_zh.md) | [Back to README](../README.md)

> **Context (2026-12-01):** Active compiler R&D (`v0.1.16` / `v0.1.17`) and standard-library extraction (`STD-1`..`STD-8` into `cx-pkgs/std/`) run in [partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) and `partnernetsoftware/cx-pkgs`. This document defines **what `partnernetsoftware/cx` contains**, **why it is a clean product storefront rather than a wholesale `unisacc` dump**, and **how `cx` + `cx-pkgs` form a self-owned industrial stack** once `v0.2.0` ships.

---

## 1. Core Architectural Answer: Prefix-Allowlist Migration into `partnernetsoftware/cx`

**Verdict (updated 2026-12-08): Migrate `unisacc` into `partnernetsoftware/cx` via a prefix-allowlist import (NOT a facade snapshot, and NOT a wholesale dump of internal ledgers/archives).**

In `v0.1.17+`, `std/` (`sys`, `mem`, `stream`, `text`, `core`, and in-closure packages via `STD-1`..`STD-8`) and `pkgs/` (37+ L1 extension packages) already live in **`partnernetsoftware/cx-pkgs`**. Meanwhile, `unisacc` carries both the core compiler/runtime/facts/tools and heavy internal R&D history (`plans/`, `archive/`, `out/`, multi-agent ledgers).

Rather than maintaining `partnernetsoftware/cx` as a read-only facade snapshot, `partnernetsoftware/cx` becomes the live compiler repository populated by an explicit **prefix-allowlist import** from `unisacc` (importing only approved source/fact/tool/test prefixes while excluding internal R&D archives and ledgers). Public visibility and public `cx` releases wait until that migration has started.

| Pillar | Repository | Role Analogy | Core Responsibility |
|---|---|---|---|
| **1. Legacy Foundry (Migrating)** | `partnernetsoftware/unisacc` | Bootstrap Mill & Migration Source | Source of the prefix-allowlist import into `cx`; retains historical R&D archives, internal ledgers, and legacy harness during cutover. |
| **2. Live Compiler & Product Home** | **`partnernetsoftware/cx`** | `rust-lang/rust` + `deno` UX | **Live prefix-allowlist migrated compiler tree**: `cx.com` single-file binary, unified `cx` CLI (`run/build/test/pkg/fmt/check`), compiler/driver/runtime/fact tables, formal `.cx` language spec, bilingual docs, examples, and public conformance tests. |
| **3. Unified Library & Package Home** | **`partnernetsoftware/cx-pkgs`** | `std` + Curated `crates.io` | **`std/`** (L0/in-closure core libraries pinned into `cx.com` builds) + **`pkgs/`** (L1 standard extensions & L2 vertical packages), governed by `index.tsv` SHA256 locks, `.tlib` precompiled caches, and offline `check-<pkg>.cx` gates. |

---

## 2. Exact Directory & Content Design of `partnernetsoftware/cx` (`v0.2.0+`)

Because `std/` and `pkgs/` reside in `cx-pkgs` and R&D scaffolding stays in `unisacc`, `partnernetsoftware/cx` remains lean, readable, and 100% user-facing:

```text
partnernetsoftware/cx/
├── README.md / README_zh.md       # 60-second value proposition, install one-liner, quickstart
├── LICENSE                        # Explicit open-source license for the public toolchain
├── install.sh / install.ps1       # Zero-dep verified installer (fetches cx.com + verifies SHA256/signature)
├── std.lock.tsv                   # Exact commit/OID + per-module SHA256 pin of cx-pkgs/std/ bundled in cx.com
├── cli/                           # Productized CLI surface: cx run | build | test | pkg | fmt | check | self-update
├── compiler/                      # Clean snapshot of compiler, driver, native encoders (ELF/Mach-O/PE), and tape runtime
├── include/                       # Minimal implicit cx.h prelude & embedded C99/POSIX headers
├── spec/                          # Formal .cx language specification (#pragma cx module/use/dock, ABI, safety model)
├── docs/                          # Bilingual user guides: 5-min quickstart, C99->cx migration, CLI & cx.toml reference
├── examples/                      # Runnable 1-file & multi-module examples (HTTPS client, SQLite, CLI tool, cross-compile)
├── tests/conform/                 # Fast public language & 6-target smoke tests (<30s run)
└── release/                       # Public release notes, SHA256SUMS, and reproducible build verification receipts
```

### Resolving the Four Pre-Cutover Design Contracts (Aligned with `unisacc` `version-roadmap.md`)

1. **Content Boundary:** Only clean product sources (`cli/`, `compiler/`, `include/`), `std.lock.tsv`, `spec/`, user `docs/`, `examples/`, and `tests/conform/` cross into `partnernetsoftware/cx`. Zero `plans/`, `archive/`, `out/`, `waivers`, or `devsvc` state ever enter this repo.
2. **Snapshot Publishing Pipeline:** Parameterize `unisacc`'s proven 7-step `release-exec` tool with `--target-repo partnernetsoftware/cx` so each qualified `v0.2.x` release exports a deterministic, path-scrubbed source snapshot + signed `cx.com` asset to `partnernetsoftware/cx` with one auditable receipt.
3. **Single Source of Version & Tag Truth:** `v0.2.0`+ version slots are cut once at freeze in the foundry, tagged identically as `v0.2.x` in `partnernetsoftware/cx`, and recorded against exact `cx-pkgs` `std.lock.tsv` SHA256 pins.
4. **Embedded Repo & Pragma String Cutover:** `#pragma cx` is the sole documented spelling in `partnernetsoftware/cx`. `--version`, help text, User-Agent/update URLs, and diagnostic messages emit `cx` (`partnernetsoftware/cx`), while accepting legacy `UNISACC_*` environment variables for one transition cycle (`v0.2.x`).

---

## 3. Product Brand Positioning: What Kind of Brand Is `cx`?

`cx` should be branded as **"The Zero-Dependency Native Toolchain for Systems & AI Agents"** (`One file · C99 speed · Rust-inspired modules · 7 ms script startup`).

| Dimension | `cx` (`cx.com v0.2.0`) | Rust | Node.js / Bun | QuickJS | Python |
|---|---|---|---|---|---|
| **mental Model** | "Script like Bun/Python, ship like static C/Rust, install as one 10 MB file" | Industrial systems compiler with heavy static guarantees | Full-stack JS/TS runtime with massive npm graph | Tiny embeddable JS interpreter | Universal glue & ML scripting interpreter |
| **Distribution** | Single APE file (`cx.com`, ~10 MB) with built-in libc + 6-target encoders | `rustup` + `cargo` + LLVM + target linkers (hundreds of MB+) | Runtime binary + `node_modules` | ~1 MB interpreter binary | Interpreter + `venv` / `pip` / OS shared libs |
| **Startup & Output** | ~7 ms warm script run; `cx build` emits zero-dep native ELF/Mach-O/PE | Fast binaries; no native script runner; slow cold builds | 20–80 ms startup; single-file bundles pack entire runtime | ~2 ms startup; interpreted bytecode | 20–50 ms startup; slow execution |
| **Modularity & Safety** | `#pragma cx` acyclic modules; runtime handle/bounds checks (`v0.2`) → static subset (`v0.3`) | Compile-time borrow checker + Cargo crates | GC memory safety; ESM/CJS complexity | GC memory safety; manual C glue for OS/net | GC memory safety; dynamic typing |
| **AI Agent Fit** | Unambiguous C99 body + SHA256-locked `cx-pkgs` + offline `check-*.cx` gates | Great diagnostics, but borrow-checker loops burn agent turns | Dependency drift & breaking transitive updates | Missing batteries-included TLS/HTTP/SQLite | Easy to draft, brittle to deploy across hosts |

### Key UX Upgrades that Make `cx v0.2.0` Feel Like a Modern Product

- **Subcommand CLI (`cx run / build / test / pkg / fmt / check`):** Eliminates the `sh ./unisacc.com file.cx -- args` footgun where forgetting `--` busts the 7 ms run-cache or silently overwrites files via `-o`.
- **Zero-Symlink Workspaces (`cx.toml` + `cx.lock`):** Replaces manual `ln -s` symlinks and hand-crafted `cxroot.tsv` files with declarative dependency management backed by `~/.cache/cx/pkgs` (compiling down to `cxroot` mappings automatically under the hood).
- **Standalone Single-File Scripts:** Allows a single `.cx` script outside any workspace to resolve `std.*` (bundled/pinned) and cached `cx-pkgs` L1 modules cleanly without directory boilerplate.

---

## 4. How `cx-pkgs` (`std/` + `pkgs/`) Powers the Ecosystem

With `v0.1.17` `STD-1`..`STD-8` landing alongside the 37 existing L1 packages, `partnernetsoftware/cx-pkgs` operates on two cleanly governed tiers:

1. **`std/` (Core & In-Closure Standard Library):**
   - Houses `std/sys`, `std/mem`, `std/stream`, `std/text`, `std/core`, and verified in-closure modules.
   - Only `std/` L0 docking units are permitted `#pragma cx dock`.
   - Mirrored and pinned into `cx.com` releases via `std.lock.tsv` so every `cx.com` binary is self-contained out of the box, while keeping library evolution auditable and modular in `cx-pkgs`.
2. **`pkgs/` (Out-of-Closure L1 Official Extensions & L2 Vertical Packages):**
   - **37 L1 packages already landed:** `crypto.*` (16 modules: AES-GCM, ChaCha20-Poly1305, 4096-bit RSA, P-256, X25519, SHA-256/384/512, X.509, TLS 1.3), `http.*` (8 modules: URL, SSE, TLS conn, HTTP/1.1 client, page classifier), `mail.smtp`, `net.ws`, `sqlite.db`, `tsvx.*` (3), `proc.*` (2), `argx.args`, `sec.redact`, `workspace.cxrootwalk`, `fmt.numfmt`, `log.errormon`—with `net.httpd` and `textx` joining in `v0.1.17`.
   - **Three Non-Negotiable Gates:** (1) Offline `check-<pkg>.cx` passing with zero failures; (2) Zero raw `#include` or direct libc/POSIX calls; (3) Exact SHA256 registration in `index.tsv`.
   - **Precompiled `.tlib` Acceleration:** `cx pkg` caches content-addressed `.tlib` archives (`__.S.receipt` + `__.S.api`) so heavy TLS/crypto/HTTP stacks link in sub-seconds.
   - **Public L1 vs. Private L2 Split:** Open-source `std/` and L1 `pkgs/` with `cx v0.2.0` to grow external trust, while keeping proprietary FinTech connectors and internal fleet governance in a private L2 registry (`pn.*`).

---

## 5. Rebuilding the PartnerNet Software Industrial Stack

Together, `cx` (`cx.com v0.2.0`) and `cx-pkgs` unify [PARTNERNET SOFTWARE](https://partnernetsoftware.com/)'s entire product and infrastructure chain:

- **Zero-Runtime Infrastructure (`moltbaby` & DevOps):** Replace Python, Node, and shell/curl glue across SMTP alerting, security monitors, SQLite ledgers, and doc/repo auditors with single-file `.cx` tools that never suffer from virtualenv or OS library drift.
- **Agent-Native Desktop & Terminal ([MiniCon](https://github.com/partnernetsoftware/minicon) & AgenTerm):** Pair MiniCon (~660 KB signed terminal with `--control`) and AgenTerm with `cx.com` as the built-in extension, hook, and MCP sidecar engine—giving human developers and AI agents a 7 ms native scripting runtime with explicit L0/L1 capability boundaries.
- **Deterministic FinTech Pipelines:** Run market-data parsers (WebSocket/HTTPS/TSV), backtest audit gates, and risk probes in `.cx` with C99 zero-GC latency and SHA256-verifiable supply-chain provenance.

---

## 6. Three-Stage Cutover Roadmap

| Stage | Milestone | `unisacc` (Foundry) | `cx-pkgs` (Library Home) | `partnernetsoftware/cx` (Product Storefront) |
|---|---|---|---|---|
| **Stage 1: Prep & Extraction** | `v0.1.16` – `v0.1.17` | Pass `check-v01x-exit`; finish `STD-1`..`STD-8`, `net.httpd`, `textx`, and L0/L1 byte audit | Populate `std/` (byte-identical mirror + pins) and expand L1 `pkgs/`; keep cross-target gates green | **Placeholder active (Now):** Hold bilingual architecture & brand docs; zero interference with active agent lanes |
| **Stage 2: Brand Launch** | **`cx.com v0.2.0`** | Complete `v0.2.0` NN/tape milestone; run parameterized `release-exec` snapshot export | Tag public `std/` + L1 `pkgs/` release matching `cx v0.2.0`; enable `.tlib` package cache | **Official Launch:** Publish first clean source snapshot, signed `cx.com v0.2.0`, `cx run/build/test/pkg` CLI, `cx.toml`/`cx.lock`, and flip repo public |
| **Stage 3: Scale & Safety** | `cx v0.2.x` – `v0.3.0+` | Continuous asm hot-slice & NN optimization (`opt-ledger`) feeding periodic snapshots | Launch L2 package index portal & multi-registry (`public L1` + `private pn.*`) support | Add opt-in static ownership/lifetime subset (`v0.3.0`); bundle tightly with MiniCon & AgenTerm 1.0 |
