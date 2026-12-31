# Known issues in v0.5.164

This document records the open known issues in `v0.5.164` and accounts for all three known issues that `v0.5.163` carried. Compile-time refusals, migration notes, and limits are in `release/notes-v0.5.164.md`.

## 1. Open known issues in v0.5.164

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-164-01 | `cx check` does not give the warning `CXM-declared-by-hand` in one case: a `.cx` file declares a function of a module that it does not `use`, and the module is in the program because another module uses it. The program is built and runs as before, and a declaration with another type is refused with `CXM-declared-otherwise`; so no wrong value comes from it. But v0.5.166 is planned to refuse such a declaration, and `cx check` of this version does not announce it | the check is shared by all six targets; measured on Linux x86_64 | v0.5.164 (the warning is new in this version) | Take the declaration out. The compiler then names the module, and the file gets a `#pragma cx use` for it | A file uses `mid`, `mid` uses `base`, and the file declares a function that `base` exports: no warning, exit status 0, and the program gives the right value. The same with a C module in the place of `base`, and with one more module between. With `#pragma cx use base` instead of the declaration it builds without a warning |
| KI-164-02 | The checks of `cx check` and `#pragma cx safe` read the body of a `weak` function and rely on it, although another file of the program may replace that function when the program is linked. So a fault can be missed: a `weak` function ends the program with `exit`, the function that replaces it returns, and the caller then reads a local variable that has no value. A file with `#pragma cx safe` is accepted without a message; v0.5.162 refused it. In the same way a `weak` function that fills a variable through a pointer counts as proof that the variable has a value. In the other direction a correct program can be reported: the `weak` function returns and the one that replaces it ends the program. The generated code is not affected: the right function is called | Measured on Linux x86_64; the checks are shared by all six targets | v0.5.163 and v0.5.164 for the function that ends the program (v0.5.158, v0.5.160 and v0.5.162 refuse it in a safe file). For the function that fills a variable also v0.5.162; earlier versions were not tried | Give the local variable a value where it is declared, or do not mark a function `weak` when a checked function relies on what it does | `leave4` is `weak` and calls `exit(4)`; a C file defines `leave4` with an empty body; `main` reads `x`, which is set only on the path that does not call `leave4`. `cx check` and the build give no message, and the program runs on with a value that nobody set. Without the C file the program is right |

## 2. Disposition of the v0.5.163 known issues

"The native run" is cx run 53026204820 at `64196526`, the frozen head; it ran on all six targets.

| ID | v0.5.164 Status | Verification Basis |
| --- | --- | --- |
| KI-159-05 | fixed | `56407949`; the native run, on each of the six targets: 86 cases of two C modules that share a header; 39 of 39 programs give the right value and 47 of 47 that have to be refused are refused. On Linux x86_64 also 234 builds for all six targets |
| KI-163-01 | fixed | `85a6e7c3`; the native run, on Linux x86_64: 13 kinds of comment around 15 texts, 910 runs. The reading of module lines and the checks are shared by the targets |
| KI-163-02 | fixed | `727631a3`; the native run: 18 of 18 programs with functions of the same name give the right value on each of the six targets, and the one that has to be refused is refused; on Linux x86_64 also the suite of C modules, 614 of 614 |
