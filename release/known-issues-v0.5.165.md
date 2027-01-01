# Known issues in v0.5.165

This document records the open known issues in `v0.5.165` and accounts for all four known issues that `v0.5.164` carried. Refusals, migration notes, and limits are in `release/notes-v0.5.165.md`.

## 1. Open known issues in v0.5.165

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-165-01 | What is left of `KI-164-03`. `#pragma cx safe` and `cx check` do not see that a pointer is released when the release is written `(free)(p)`, or when a function that takes ownership has an attribute between its type and its name, as in `void __attribute__((noinline)) f(owner p)`. A later use of the pointer, or a second release, is then accepted without a message, also in a safe file. The generated code is not affected | Measured on Linux x86_64; the checks are shared by all six targets | All versions that were tried, v0.5.158 to v0.5.165 | Write `free(p)`. Put the attribute in front of the type | In a safe file, `(free)(p)` followed by `p[1] = 2`, and by `free(p)`: no message, and the program is built. With `free(p)` in its place it is refused with `use after free of p`. A function with the attribute behind the type, and a read of the owner after the call: no message; with the attribute in front `CXM-E294`. The repair is planned for v0.5.166 |
| KI-165-02 | Two small faults of `cx run`. `cx run FILE -- ARGS` gives the program `--` as `argv[0]`; without `--` it is the name of the file. And a directory in `CX_RUN_CACHE_DIR` whose rights are not 0700 is not used, and nothing says so; every start then compiles again. The arguments and the results are right | Measured on Linux x86_64 | v0.5.158 to v0.5.165 | Leave out the `--`; give the directory the rights 0700 (`chmod 700`) | A program that prints `argv[0]`: `--` with the two dashes, the file name without them. A cache directory with rights 0755 is empty after the run. The repair is planned for v0.5.166 |
| KI-165-03 | A second declaration of a function that does not agree with the first is accepted without a message, and calls after it follow the wrong line. After `int f(int a, int b) { return a + b; }` the line `int f(int a);` lets `f(3)` compile, and the result is a random number. The same happens when a parameter or the result has another type, when both lines are only declarations, and when the second one stands inside a function. A program whose declarations agree is not affected | Measured on Linux x86_64, and on Linux arm64 under emulation; the front end is shared by all six targets | All 33 releases that were tried, from v0.5.100 to v0.5.165 | Keep one declaration of each function: in a header that the defining file includes too, or in a module that the callers take with `#pragma cx use`. Compare any second declaration with the definition | The example above, run with each release; seven more small programs with v0.5.158 and v0.5.165. The repair, a refusal that names both lines, is planned for v0.5.167 |

## 2. Disposition of the v0.5.164 known issues

Each row was tried with v0.5.164 and with the compiler built from `11ec9c41`, on Linux x86_64. The checks and the reading of arguments are shared by the targets. The frozen head `5cda0336` passed the whole behavioural run on the six targets (run 53116758700); these rows were not tried one by one there.

| ID | v0.5.165 Status | Verification Basis |
| --- | --- | --- |
| KI-164-01 | fixed | `c105c2b9`; `cx check` names the declaration, with file and line, where v0.5.164 is silent: for a `.cx` module, for a C module, and with one more module between |
| KI-164-02 | fixed | `97ed4be7`; a safe file in which only a `weak` function ends the program before the read is refused with `CXM-E293`; one in which only a `weak` function fills the variable gets `CXM-W293`, and the declaration of the variable fills it. v0.5.164 accepts both without a message |
| KI-164-03 | fixed in part | `97ed4be7`; refused with `use after free of p`, where v0.5.164 is silent: `free` and the name of the pointer broken at the end of a line, `#define F free`, and a macro with `##`. 103 spellings go through three parts of the compiler in `tools/check-spelling-parity.cx`. `(free)(p)` and the attribute are left: `KI-165-01` |
| KI-164-04 | fixed | `97ed4be7`; with 300 arguments `argc` is 301; v0.5.164 gives 127 |
