# `compiler/` — Clean Compiler, Encoders & Runtime Snapshot (`v0.2.0` Slot)

Populated automatically at `v0.2.0` cutover via parameterized snapshot export from `partnernetsoftware/unisacc`:

- Frontend, module planner (`cx0`), and model-driven compilation stages (`e2`, `e1`, `e3`, `prune`, `lower`).
- Direct native binary encoders for `{lnx, osx, win} × {x86_64, arm64}` (ELF, Mach-O, PE).
- Tape execution runtime, `run-cache`, and `.tlib` tape-library linker.

**Boundary rule:** Internal R&D artifacts (`plans/`, `archive/`, `opt-ledger.tsv`, `devsvc` lane state, and 1,000+ internal regression batches) remain in `partnernetsoftware/unisacc` and are never exported here.

## GCC and Clang host drivers

`tools/gcc_cx.cx` and `tools/clang_cx.cx` share a driver and the generated module-planner projection `src/cxmod.c`. The projection comes from `unisacc`; do not edit it independently.

From this checkout root, build both APE drivers using an existing `unisacc.com` and the matching upstream APE packer:

```sh
mkdir -p .cx-cache
sh "$BOOTSTRAP" tools/build-cxcc-ape.cx -- "$BOOTSTRAP" "$APE_PACK" gcc_cx .cx-cache/host-ape-gcc
sh "$BOOTSTRAP" tools/build-cxcc-ape.cx -- "$BOOTSTRAP" "$APE_PACK" clang_cx .cx-cache/host-ape-clang
```

Both variables must be absolute paths. The commands may run in parallel with separate staging directories, neither of which may already exist. They write `gcc_cx.com` and `clang_cx.com` at the checkout root. Each has five slices; there is no native Windows ARM64 slice.

The built drivers do not need `unisacc.com`. They do need the matching system `gcc` or `clang` on `PATH` and this checkout's `include/` tree. For calls from another checkout, set `CX_ROOT` to this repository root.
