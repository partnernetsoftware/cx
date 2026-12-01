# `unisacc` → `partnernetsoftware/cx` (`v0.2.0`) Cutover Handshake Checklist

[中文版 (Chinese)](CUTOVER-CHECKLIST_zh.md) | [Blueprint](BLUEPRINT.md) | [CLI & Pkg Spec](CLI-AND-PKG-SPEC.md)

> **Audience:** For the project owner and the AI agent fleet (`cc`, `cdx*`, `agy*`, `fable*`) when `partnernetsoftware/unisacc` completes `v0.1.16` / `v0.1.17` and reaches the **`v0.2.0`** baseline.
>
> Run through every gate below in order before flipping `partnernetsoftware/cx` from private scaffold to public flagship storefront.

---

## Gate 1: Upstream Readiness (`unisacc` & `cx-pkgs`)

- [ ] **`v0.1.x` Exit Gate Green:** `check-v01x-exit` passes across all six targets (`{lnx, osx, win} × {x86_64, arm64}`), `cxsa_valid == 0`, fork roots converged.
- [ ] **`cx-pkgs/std/` Extraction Complete (`STD-1`..`STD-8`):** `std/sys`, `std/mem`, `std/stream`, `std/text`, `std/core`, and verified in-closure modules are byte-identical in `partnernetsoftware/cx-pkgs` with green offline `check-*.cx` suites and `std.lock.tsv` digests recorded.
- [ ] **`cx-pkgs/pkgs/` L1 Baseline Complete:** All 37+ L1 packages (plus `net.httpd` and `textx` from `v0.1.17`) pass `tools/verify-index.cx` with zero `#pragma cx dock` violations in L1.
- [ ] **Windows L0 Parity Verified:** Windows L0 path calls use UTF-8 ↔ UTF-16 (`*W` APIs) tested on non-ASCII paths, and `sy_poll` / deadline readiness primitives are implemented or explicitly gated per `std-surface.tsv`.
- [ ] **`v0.2.0` Optimization Milestone Qualified:** Qualified candidate APE meets the `v0.2.0` exit criteria on `unisacc` with six-target CI green.

---

## Gate 2: Brand & CLI Surface Readiness (`cx.com v0.2.0`)

- [ ] **Subcommand Dispatcher Wired:** `cx run`, `cx build`, `cx test`, `cx check`, `cx pkg`, and `cx self-update` work natively on `cx.com` while keeping legacy driver flags compatible.
- [ ] **Terminology & Diagnostic Sweep:**
  - `#pragma cx` is the sole documented directive spelling.
  - Compiler diagnostics emit `unknown cx pragma` / `cx pragma after first declaration` (retiring `unisa pragma` strings in user-facing output).
  - `cx --version` prints `cx 0.2.0` (with optional build/commit stamp).
  - Environment variables accept `CX_*` first and fall back to `UNISACC_*` during the `v0.2.x` transition window.
- [ ] **Code Signing & Notarization:** macOS payload signed/notarized and Windows PE slice Authenticode-signed under **PARTNERNET SOFTWARE PTY LTD** (matching MiniCon's `CODE_SIGNING_POLICY.md`).

---

## Gate 3: Automated Snapshot Export (`unisacc` → `partnernetsoftware/cx`)

- [ ] **Parameterized Exporter (`release-exec --target-repo partnernetsoftware/cx`):**
  - Populates `cli/`, `compiler/`, `include/`, `spec/`, `std.lock.tsv`, `tests/conform/`, and `release/notes-v0.2.0.md`.
  - Runs `scrub-home-paths` so zero internal host paths, agent window names, or private URLs appear in exported files.
  - Enforces the exclusion denylist: **zero** files from `plans/`, `archive/`, `out/`, `weights/gold` scratchpads, `opt-ledger.tsv`, or `devsvc` state.
- [ ] **Byte-Exact Reproducibility Check:** Building `cx.com` from the exported `partnernetsoftware/cx` tree + pinned `cx-pkgs` (`std.lock.tsv`) reproduces the published release receipt.
- [ ] **Public Conformance Smoke Green:** `cx test tests/conform` completes in `<30s` with zero failures across Linux, macOS, and Windows runners.

---

## Gate 4: Public Launch Sequence

1. Flip `partnernetsoftware/cx-pkgs` (L1 `std/` + `pkgs/`) visibility to **Public** (after ensuring proprietary `pn.*` L2 packages live in a separate private repo).
2. Export `v0.2.0` snapshot commit, tag `v0.2.0`, and upload `cx.com` + `SHA256SUMS` to `partnernetsoftware/cx` Releases.
3. Verify `sh install.sh` and `install.ps1` end-to-end on clean Linux, macOS, and Windows hosts.
4. Flip `partnernetsoftware/cx` visibility to **Public**.
5. Add a banner at the top of `partnernetsoftware/unisacc/README.md` pointing users to `partnernetsoftware/cx` for `v0.2.0+` releases while keeping `unisacc` as the compiler foundry.
