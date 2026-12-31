# Known issues in v0.5.162

This document records the open known issues in `v0.5.162` and accounts for all seven known issues that `v0.5.161` carried. Compile-time refusals, migration notes, and limits are in `release/notes-v0.5.162.md`.

## 1. Open known issues in v0.5.162

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-159-05 | Two C modules include the same header of the program (not one of the C library), and the header defines a structure or union. The compiler refuses a program that passes, returns or copies such an object by value between them. If both modules export the type, the message is `type struct P from m and k is defined twice`; if a module does not export it, the message says that its function takes or returns by value a type that is not exported. If only one of them exports the type and the other takes a pointer to it, a file that uses both is refused with `CXM-opaque-type`. No wrong value was seen: the program is not built. A `.cx` file cannot include a header any more, so the forms of v0.5.159 and v0.5.160 with `.cx` files are now refused with `CXM-include-in-cx` | all six targets | v0.5.161 and v0.5.162 as described; v0.5.159 and v0.5.160 for `.cx` files | One of these: put the functions that share the type into one C module and export the type there; or export the type from neither module and pass only pointers, which the user cannot look into; or define the type in a `.cx` module, use that module in the C module and pass a pointer | Linux x86_64, a compiler built from the sources of `39337eaf`: both refusals are still there. The ways round were run with v0.5.161. The other five targets were not measured |
| KI-162-01 | A file has `#pragma cx safe`, and a `case` or `default` label stands inside a loop that is itself inside the `switch`. A path that jumps to that label can read a local variable that was not written. The compiler gives neither `CXM-E293` nor a warning, and the program reads an old value from the stack. Example: `switch (n) { int x; case 0: x = 1; for (;;) { if (n > 9) return 1; case 1: return x; } }` with `n` equal to 1. Without the pragma there is no such check at all, so nothing changes there. | all six; the check is shared | v0.5.116 to v0.5.162; measured in v0.5.116, v0.5.125, v0.5.130 and v0.5.150 to v0.5.162; versions before v0.5.116 were not measured | give the variable a value at its declaration | Linux x86_64, a compiler built from the sources of `39337eaf`: the example is accepted without a message, and so are five other forms with `for`, `while` and `do`; a label inside an `if` or a block, and a `goto` into a loop, are checked correctly. The repair is planned for v0.5.163 |

## 2. Disposition of the v0.5.161 known issues

"The native run" is cx run 52874198909 at `6bda4f0c`, which has the same source tree as `39337eaf`; it ran on all six targets.

| ID | v0.5.162 Status | Verification Basis |
| --- | --- | --- |
| KI-159-05 | open | See section 1 |
| KI-160-03 | fixed | `9589ac97`, `65bcf4c9` and `a58fd8ab`; the native run: 873 of 873 cases of the module suite on each target. A use of the name as a number is now refused, see the notes |
| KI-161-01 | fixed | `b78adafd`; the native run: the syntax matrix, which holds the cases of `constructor` and `destructor` in front of several functions, has no wrong result on any target |
| KI-161-02 | fixed | `3703e2cc`; the native run, Windows x86_64 and Windows ARM64: `isatty` gives 1 for a console and 0 for `NUL` and for a pipe |
| KI-161-03 | fixed | `b78adafd`; the native run: the same matrix, which holds the cases of a constant or a tag in a parameter and the bound of the returned array |
| KI-161-04 | fixed | `55ec3d60`; the native run: the module suite, as for KI-160-03. If the type of the function is also declared below the first use, the program is now refused, see the notes |
| KI-161-05 | fixed | `454eba45`; the native run: the same matrix, which holds the cases of a prototype with a structure or union that is defined below |
