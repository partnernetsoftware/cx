# `compiler/` — Clean Compiler, Encoders & Runtime Snapshot (`v0.2.0` Slot)

Populated automatically at `v0.2.0` cutover via parameterized snapshot export from `partnernetsoftware/unisacc`:

- Frontend, module planner (`cx0`), and model-driven compilation stages (`e2`, `e1`, `e3`, `prune`, `lower`).
- Direct native binary encoders for `{lnx, osx, win} × {x86_64, arm64}` (ELF, Mach-O, PE).
- Tape execution runtime, `run-cache`, and `.tlib` tape-library linker.

**Boundary rule:** Internal R&D artifacts (`plans/`, `archive/`, `opt-ledger.tsv`, `devsvc` lane state, and 1,000+ internal regression batches) remain in `partnernetsoftware/unisacc` and are never exported here.
