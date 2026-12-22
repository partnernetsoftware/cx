# Nightly audit rows that need external artifacts

`facts/nightly-audit.tsv` marks five audit rows of `facts/prepush-gates.tsv` as `artifacts`.
Each needs an input that `tools/nightly-full.cx` does not build or fetch. The rows stay out of
the nightly matrix until a source is chosen for each input. Nothing on this page is wired.

| row | input | what it is |
|---|---|---|
| `selfhost-check` | `CX_AUDIT_REFERENCE` | an executable compiler, G2, given to `tools/check-selfhost.cx` |
| `cross-gen-arm64` | `CX_AUDIT_REFERENCE` | G2: the reference for the arm64 cross-compile byte comparison with G3 |
| `cross-gen-oracle` | `CX_AUDIT_REFERENCE` | G1: the compiler the previous release builds; every oracle case runs under G1 and G2 |
| `run-cache` | `CX_AUDIT_GCC_APE`, `CX_AUDIT_CLANG_APE` | the cx driver as APE images built by gcc and by clang |
| `pack-dual-arm` | `CX_AUDIT_PACK_NN`, `CX_AUDIT_PACK_LOGIC` | the NN and logic release arms, checked as one dual-arm pack |

`tools/prepush-gates.cx` accepts each input only as an absolute path to an existing file.
`CX_AUDIT_REFERENCE`, `CX_AUDIT_GCC_APE` and `CX_AUDIT_CLANG_APE` must also be executable.
The pack paths must also be executable and spelled without shell metacharacters.

## Proposed sources

1. **G1 and G2: build them inside the nightly row.** The full job already holds the pinned
   bootstrap (`previous`) and the candidate tree. `nightly-full.cx` would build G1 with the
   bootstrap and G2 with G1, then pass the one the row names. This needs no new trust root.
   The build costs about 30 s of the row's 86 s deadline, so measure the three rows before
   adding them.
2. **gcc and clang APE images: build them in the full job.** Install `gcc` and `clang` on the
   runner with the cached-deb pattern the workflow already uses for qemu. Build the driver
   twice, once with each, and hand the paths to the row. The build has its own step deadline
   and does not count against the row.
3. **NN and logic packs: take them from the release lane.** `cx-ape-matrix.yml` already
   produces both arms. Download them as artifacts of the same commit and check their SHA-256
   against that lane's receipt. Never rebuild them in the row: a self-built pack would compare
   the candidate against itself.

Each source needs its own reviewed change that turns the row's status from `artifacts` to
`run`. Until then, `nightly-full --plan` leaves the row out of the matrix, and the table states
why.
