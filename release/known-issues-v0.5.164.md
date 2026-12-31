# Known issues in v0.5.164

This document records the open known issues in `v0.5.164` and accounts for all three known issues that `v0.5.163` carried. Compile-time refusals, migration notes, and limits are in `release/notes-v0.5.164.md`.

## 1. Open known issues in v0.5.164

None are known at the release.

## 2. Disposition of the v0.5.163 known issues

"The native run" is cx run 53010320286 at `25e6e74f`; it ran on all six targets.

| ID | v0.5.164 Status | Verification Basis |
| --- | --- | --- |
| KI-159-05 | fixed | `56407949`; the native run, on Linux x86_64: 86 cases of two C modules that share a header; 39 programs run with the right value there, and the arm64 build of the same 39 under QEMU; 234 builds for the six targets succeed and 282 that have to be refused are refused. Programs of this suite were not run on native macOS or Windows |
| KI-163-01 | fixed | `85a6e7c3`; the native run, on Linux x86_64: 13 kinds of comment around 15 texts, 910 runs. The reading of module lines and the checks are shared by the targets |
| KI-163-02 | fixed | `727631a3`; the native run: 18 of 18 programs with functions of the same name give the right value on each of the six targets, and the one that has to be refused is refused; on Linux x86_64 also the suite of C modules, 614 of 614 |
