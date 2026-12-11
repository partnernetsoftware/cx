# NN source regeneration (N0)

This is a source-only import from unisacc commit `f764afc4de3d583e5e7470e4aba8d2d6dc99c01f`. Imported paths keep their unisacc-relative names below `nn/`: `exec/facts`, `exec/kernel`, `seed`, `flownet`, `weights/gold`, `include`, and the two generators in `tools`. The old `exec/facts/nn-migration-baseline` receipts and `exec/facts/native-train/a.c` are not construction inputs for this import. The carried headers, including the flattened header text, are inputs to the historical kernel header-pack format; they are not on the cx compiler or standard-library search path. The classic constructor and kernel emitter were adapted to build with host C, without the unisacc executable or its runtime modules.

From the cx checkout root (using `cx` with `#pragma cx use`, zero `#include`):

```sh
CX_PKGS=/path/to/cx-pkgs cx tools/check-nn-regen.cx -- --cx "$(command -v cx)"
```

Alternatively, set `CX_BIN=/path/to/cx` (or `CX=/path/to/cx`) in the environment.

The CI gate rebuilds the 18 decision networks from the gold TSVs and emits all 41 kernel files in a private directory. It compiles and runs the generated kernel over the complete declared gold corpus, compares fresh raw SHA-256 digests with `regen.sha256.tsv`, and checks that replacing a valid gold label changes the model. The temporary files are removed on exit. Run the same checker with `--manifest` to print fresh digests for review after an intentional change; review the generated delta rather than treating a manifest refresh as proof. The gate does not build a cx compiler with the NN arm or exercise the carried `flownet` interfaces.

## Upstream comparison boundary

- The frozen upstream `weights/built.json` is from the 73-key `opinfo` generation. Reconstructing from that gold table at unisacc `da6f32d4494dd920b9d2bf7f9c4db2c235dac662` gives the exact tracked bytes (`919c1e91...`). Upstream `e1034f2d9` added `.hostcall12` (74th key) without updating the tracked `built.json` or `kernel/`. Current source regeneration gives `64da2883...`; it must not match the older artifact.
- The 41 regenerated kernel files agree with the original unisacc generator on the current inputs after removing each file's leading generated-provenance comment. Raw checksums are not interchangeable because those comments bind the emitter and input bytes. Compared with the tracked historical kernel, the current run changes the dense and weight `opinfo` payloads, the case table, the model and the carried header pack. The last same-opinfo generation matches the tracked kernel payloads in 40 of 41 files; the carried header pack differs.
- The historical `weights/built.uns2` and trained weight controls are not outputs of this classic-18 construction. They are not shipped or accepted as evidence by this gate.
