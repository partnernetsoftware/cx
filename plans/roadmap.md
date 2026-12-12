# cx Release Roadmap (v0.5.116 -> v0.5.120)

Maintained by `2:agy-pm`. See [North Star](north-star.md), [P5](p5-tape-ir-design.md),
[P7](p7-safety-design.md), [P8](p8-cxc-container.md), [P9](p9-libc-bridge.md),
[Quality](quality-next.md), and [Reuse](reuse-design.md).

Latest public release: [v0.5.115](../release/notes-v0.5.115.md). This roadmap separates
landed work at `766b9329e57d` on `v0.5.116` from later, conditional milestones. A held draft
or successful prototype is not a release deliverable.

## v0.5.116: freeze the landed branch

- Wave 2: native x64 pointer fixes, the four-lane generated pointer matrix, stage-diff and
  cross-compile gates. Native spec receipts and collector fixes are in the branch.
- P5: first T4 x64 lowering slice (`c9a53ca`). Do not switch the default backend.
- P6: nn parity and symbol-isolation checks; an experimental `cx-nn.com` asset is a separate
  publication decision, not a claim about this branch's public artifacts.
- Q1 parity and current reuse/size checks remain enforced by [the gate table](../facts/prepush-gates.tsv).
  P8 CXC is design-only at this base. P9 S1 is held for v0.5.117 and is not in the freeze.

## v0.5.117: P9 S1 and parity work

- P9 S1: table-driven Linux and macOS imports. Validate Linux x86_64 and ARM64, and require
  native macOS x86_64 and ARM64 evidence before removing Darwin syscall paths. The Linux default
  remains unchanged until S3.
- Continue P5 T2/T4, P7 safety dogfooding, and R2/R4 consolidation. P5 T3 remains conditional
  on the parity and performance gates in the design.
- P8 S1 Linux CXC packer/loader is still pending. P8 S2 depends on acceptance of S1, not on the
  version number alone.

## v0.5.118: expand after S1 acceptance

- P9 S2: Windows UCRT forwarding, in-process `-run` binding and D4/D5 measurements.
- P8 S2 (macOS loaders and install integration) only after Linux S1 is accepted.
- Continue correctness and native evidence work; keep P5 T3 on its parity and performance gates.

## v0.5.119: Linux default decision

- P9 S3: switch Linux to system libc only after cross-target behavior and fallback checks.
  Replace retained cx shims with R4 precompiled blobs and retire `cx_libc_gen.cx` only when
  its callers and embedded inputs are gone.

## v0.5.120: architecture follow-through

- Target, not a freeze promise: retire legacy codegen only after P5 T3; continue Q3/Q6/Q7 and
  R5/R6/R7 when their dependencies are met.
- P8 S3 needs native coverage and real-user evidence before CXC replaces APE. Embedded
  `--libc=cx-mini` remains backlog after P5 T4 and P9 S3.
