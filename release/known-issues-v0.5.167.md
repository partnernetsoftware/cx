# Known issues in v0.5.167

This document records the open known issues in `v0.5.167` and accounts for all three known issues of `v0.5.166`. Refusals, migration notes, and limits are in `release/notes-v0.5.167.md`.

## 1. Open known issues in v0.5.167

`KI-167-01` is old and was found while this version was being finished. `KI-167-02` is old as well and was found on 2027-01-02, after the release. `KI-165-06` keeps its number.

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-167-01 | A program may have 128 files: 127 modules and the main file. Every further module is dropped without a word, and the build then stops with `CXM-undeclared-name` or `CXM-implicit-function-declaration` for a name of a dropped module, although the file that is named has no fault. The list of files for a build also ends at 1 MiB, with the same wrong message; a chain of about 240 modules, each using the next, would reach it. In every program that was tried the build stopped; none gave a wrong value | All six targets share this part of the compiler; measured on Linux x86_64 | v0.5.158, v0.5.164, v0.5.166 and v0.5.167 were tried | Put small modules together until the program has 127 modules or fewer | Trees and chains of 126 to 254 modules, beside the main file, and programs of functions only: 126 and 127 build and run, 128 and more do not. Found with cxbun. v0.5.168 gives the table no fixed size |
| KI-167-02 | In a file with `#pragma cx safe`, a release or a use that stands inside a macro is often not seen, and a use after it is accepted without a word. The common form `#define DROP(x) do { free(x); } while (0)` is one of them. Without the pragma the same program gets `warning: use after free of p`. Also not seen: a macro with a block, with `if (x) free(x)`, with a comma expression or with two releases, a macro without parameters that holds the release or the use, and a second release through the `do` form. A macro that is one call of `free`, also through a second macro, is seen | All six targets share this part of the compiler; compiled on Linux x86_64 | With the pragma: silent in every version that was tried, among them v0.5.158, v0.5.160 and v0.5.162 to v0.5.167. Without it: a warning since v0.5.166 | Release through a small `static` function instead of a macro; then the use is refused. Or build once without the pragma and read the warnings | 12 wrong programs with v0.5.167 or the compiler of v0.5.168 in work: 12 warnings without the pragma, 4 refusals and 8 times nothing with it. The repair is planned for v0.5.168 |
| KI-165-06 | `#include "stdio.h"`, with quotes, does not find a header of the C library: `CXM-pp-include missing stdio.h`. C99 (6.10.2) says that a name in quotes that is not found as a file is searched for as if it stood in `<` and `>`. Every header that `cx` itself supplies is hit. A file of this name beside the source is found as it should be. No program gets a wrong value: it is not built | All six targets; compiled on Linux x86_64 | Every version that was tried: v0.5.158, v0.5.163 to v0.5.167 | Write `<stdio.h>` | Five headers with v0.5.165 and one file with four releases; tried again with v0.5.167. Found with the tests of LZ4. The repair is planned for v0.5.168 |

## 2. Disposition of the v0.5.166 known issues

Each row was tried with v0.5.166 and with the compiler built from `8bc312d1`, on Linux x86_64. CX Behavioural Gate run 53270600482 of that commit on the six targets is green.

| ID | v0.5.167 Status | Verification Basis |
| --- | --- | --- |
| KI-166-01 | fixed | `d41a6654`. 17000 blocks of 16 bytes stay alive; then a block of 64 bytes is taken with `calloc`, filled and released 20000 times under `cx run --check`: with v0.5.166 15903 of the blocks were not zero, now none |
| KI-165-03 | fixed | The example of the list is refused with `CXM-conflicting-declaration f`, and a second line names the place of the first declaration; v0.5.166 builds it without a message |
| KI-165-06 | open | Planned for v0.5.168, item 6 |
