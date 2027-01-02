# Known issues in v0.5.166

This document records the open known issues in `v0.5.166` and accounts for all seven known issues of `v0.5.165`. Refusals, migration notes, and limits are in `release/notes-v0.5.166.md`.

## 1. Open known issues in v0.5.166

Both are old and keep their numbers.

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-165-03 | A second declaration of a function that does not agree with the first is accepted without a message, and calls after it follow the wrong line. After `int f(int a, int b) { return a + b; }` the line `int f(int a);` lets `f(3)` compile, and the result is a random number. The same happens when a parameter or the result has another type, when both lines are only declarations, and when the second one stands inside a function. A program whose declarations agree is not affected | Measured on Linux x86_64, and on Linux arm64 under emulation; the front end is shared by all six targets | All 33 releases that were tried, from v0.5.100 to v0.5.165, and v0.5.166 | Keep one declaration of each function: in a header that the defining file includes too, or in a module that the callers take with `#pragma cx use`. Compare any second declaration with the definition | The example above, run with each release; seven more small programs with v0.5.158 and v0.5.165. The repair, a refusal that names both lines, is planned for v0.5.167 |
| KI-165-06 | `#include "stdio.h"`, with quotes, does not find a header of the C library: `CXM-pp-include missing stdio.h`. C99 (6.10.2) says that a name in quotes that is not found as a file is searched for as if it stood in `<` and `>`. Every header that `cx` itself supplies is hit. A file of this name beside the source is found as it should be. No program gets a wrong value: it is not built | All six targets; compiled on Linux x86_64 | Every version that was tried: v0.5.158, v0.5.163 to v0.5.166 | Write `<stdio.h>` | Five headers with v0.5.165 and one file with four releases. Found with the tests of LZ4. The repair is planned for v0.5.168 |

## 2. Disposition of the v0.5.165 known issues

Each row was tried with v0.5.165 and with the compiler built from the last train (`782f76ef` and change.diff `e9ce7582`), on Linux x86_64. The run of the frozen head on the six targets: CX Behavioural Gate run 53238468560, green.

| ID | v0.5.166 Status | Verification Basis |
| --- | --- | --- |
| KI-165-01 | fixed | A safe file with `(free)(p)` and a use after it is refused with `use after free of p`; v0.5.165 accepts it. The read of a local without a value in a function with an attribute is refused with `CXM-E293`; v0.5.165 accepts it. The row in the list of v0.5.165 said that an attribute also hides the release of a pointer; that was wrong, v0.5.165 finds it. `tools/check-item6-parity.cx` holds the cases |
| KI-165-02 | fixed | `b32aa445`, `d348f2a5`; `argv[0]` is the name of the file with and without `--`. A directory with the rights 0755 is named on stderr with the reason, and the program runs as before |
| KI-165-03 | open | Planned for v0.5.167 |
| KI-165-04 | fixed | The example of the list builds and runs; v0.5.165 refuses it |
| KI-165-05 | fixed | The example of the list builds and runs; v0.5.165 refuses it |
| KI-165-06 | open | Planned for v0.5.168 |
| KI-165-07 | fixed | The example of the list prints `1.10`; v0.5.165 prints `1 .10` |
