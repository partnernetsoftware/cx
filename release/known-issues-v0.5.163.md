# Known issues in v0.5.163

This document records the open known issues in `v0.5.163` and accounts for all three known issues that `v0.5.162` carried. Compile-time refusals, migration notes, and limits are in `release/notes-v0.5.163.md`.

## 1. Open known issues in v0.5.163

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-159-05 | Two C modules include the same header of the program (not one of the C library), and the header defines a structure or union. The compiler refuses a program that passes, returns or copies such an object by value between them. If both modules export the type, the message is `type struct P from m and k is defined twice`; if a module does not export it, the message says that its function takes or returns by value a type that is not exported. If only one of them exports the type and the other takes a pointer to it, a file that uses both is refused with `CXM-opaque-type`. No wrong value was seen: the program is not built. A `.cx` file cannot include a header any more, so the forms of v0.5.159 and v0.5.160 with `.cx` files are now refused with `CXM-include-in-cx` | all six targets | v0.5.161 to v0.5.163 as described; v0.5.159 and v0.5.160 for `.cx` files | One of these: put the functions that share the type into one C module and export the type there; or export the type from neither module and pass only pointers, which the user cannot look into; or define the type in a `.cx` module, use that module in the C module and pass a pointer | Linux x86_64, a compiler built from the sources of `456eff45`: the three refusals are still there. The ways round were run with v0.5.161. The other five targets were not measured. The repair is planned for v0.5.164 |

## 2. Disposition of the v0.5.162 known issues

"The native run" is cx run 52960544511 at `235f6ecd`, which has the same source tree as `456eff45`; it ran on all six targets.

| ID | v0.5.163 Status | Verification Basis |
| --- | --- | --- |
| KI-159-05 | open | See section 1 |
| KI-162-01 | fixed | `e1c3a312`; the native run, on Linux x86_64: the four parts of the initialization suite, which compile each case for all six targets. The check is shared by the targets |
| KI-162-02 | fixed | `823d57d3` for functions that a module does not export, `c6baed78` for exported functions that are declared with another type; the native run: the module suite, 971 of 971 cases on each target. Both are refused now, see the notes |
