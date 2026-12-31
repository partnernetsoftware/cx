# Known issues in v0.5.164

This document records the open known issues in `v0.5.164` and accounts for all three known issues that `v0.5.163` carried. Compile-time refusals, migration notes, and limits are in `release/notes-v0.5.164.md`.

## 1. Open known issues in v0.5.164

None are known at the release.

## 2. Disposition of the v0.5.163 known issues

"The native run" is cx run 53026204820 at `64196526`, the frozen head; it ran on all six targets.

| ID | v0.5.164 Status | Verification Basis |
| --- | --- | --- |
| KI-159-05 | fixed | `56407949`; the native run, on each of the six targets: 86 cases of two C modules that share a header; 39 of 39 programs give the right value and 47 of 47 that have to be refused are refused. On Linux x86_64 also 234 builds for all six targets |
| KI-163-01 | fixed | `85a6e7c3`; the native run, on Linux x86_64: 13 kinds of comment around 15 texts, 910 runs. The reading of module lines and the checks are shared by the targets |
| KI-163-02 | fixed | `727631a3`; the native run: 18 of 18 programs with functions of the same name give the right value on each of the six targets, and the one that has to be refused is refused; on Linux x86_64 also the suite of C modules, 614 of 614 |
