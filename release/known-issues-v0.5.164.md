# Known issues in v0.5.164

This document records the open known issues in `v0.5.164` and accounts for all three known issues that `v0.5.163` carried. Compile-time refusals, migration notes, and limits are in `release/notes-v0.5.164.md`.

## 1. Open known issues in v0.5.164

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-164-01 | `cx check` does not give the warning `CXM-declared-by-hand` in one case: a `.cx` file declares a function of a module that it does not `use`, and the module is in the program because another module uses it. The program is built and runs as before, and a declaration with another type is refused with `CXM-declared-otherwise`; so no wrong value comes from it. But v0.5.166 is planned to refuse such a declaration, and `cx check` of this version does not announce it | the check is shared by all six targets; measured on Linux x86_64 | v0.5.164 (the warning is new in this version) | Take the declaration out. The compiler then names the module, and the file gets a `#pragma cx use` for it | A file uses `mid`, `mid` uses `base`, and the file declares a function that `base` exports: no warning, exit status 0, and the program gives the right value. The same with a C module in the place of `base`, and with one more module between. With `#pragma cx use base` instead of the declaration it builds without a warning |

## 2. Disposition of the v0.5.163 known issues

"The native run" is cx run 53026204820 at `64196526`, the frozen head; it ran on all six targets.

| ID | v0.5.164 Status | Verification Basis |
| --- | --- | --- |
| KI-159-05 | fixed | `56407949`; the native run, on each of the six targets: 86 cases of two C modules that share a header; 39 of 39 programs give the right value and 47 of 47 that have to be refused are refused. On Linux x86_64 also 234 builds for all six targets |
| KI-163-01 | fixed | `85a6e7c3`; the native run, on Linux x86_64: 13 kinds of comment around 15 texts, 910 runs. The reading of module lines and the checks are shared by the targets |
| KI-163-02 | fixed | `727631a3`; the native run: 18 of 18 programs with functions of the same name give the right value on each of the six targets, and the one that has to be refused is refused; on Linux x86_64 also the suite of C modules, 614 of 614 |
