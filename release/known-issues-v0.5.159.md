# Known issues in v0.5.159

This document records open known issues in v0.5.159 and accounts for all 168 known issues carried from `release/known-issues-v0.5.158.md`. Compile-time refusals, new limits, and removed or deprecated options are documented in `release/notes-v0.5.159.md`.

## 1. Open known issues in v0.5.159

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-159-01 | On macOS, a program run with `--check` that is ended by a `SIGSEGV` or `SIGBUS` which another process sent can be reported as `invalid-access`, `null-dereference` or `bus-error`, although it made no invalid access. On ARM64 this can happen at any time while the program computes, not only just after it starts, and the program can then exit with status 120 instead of ending by the signal. On x86_64 it was seen while the program maps memory again and again; the false report is printed, but the program still ends by the signal. Programs that run without `--check` are not affected. The check that causes it was added in v0.5.159 | `osx/arm64`, `osx/x86_64` (`--check` only) | v0.5.159 (fixed in v0.5.161) | Run without `--check` when testing external `SIGSEGV`/`SIGBUS` delivery | Native, cx run `52682097078`: a program that computes, on M4, and a program that maps memory, on Intel, each reported falsely in 3 of 3 runs of the test. Earlier, cx run `52545342103` on M4: a program that a new child process signals at once, 31 of 1000 and 26 of 1000 runs; 0 of 500 when the signal came after 0.1 s, to a program that sleeps |
| KI-159-02 | On Windows, after `dup2` puts a file on descriptor 0 or 1, a child process that the program then starts can fail to use it: the child's output does not reach the file, or the child cannot read its input. In the native test a child's error output on descriptor 2 did reach the file | `win/x86_64`, `win/arm64` | v0.5.159 (fixed in v0.5.160) | Declare `void _set_app_type(int);` and call `_set_app_type(1)` at the start of `main` (measured for descriptor 1) | Confirmed natively on both Windows targets in Run `52614136019`: child output lost (`The handle is invalid.`), child input failed; with the workaround the output reached the file |
| KI-159-03 | When a program starts a thread through the operating system instead of through cx, and two threads run functions with large local variables (about 4096 bytes and more, or a variable-length array) at the same time, both threads use the same memory for them. The values can then be wrong without any message. A program with one thread is affected only when it switches between stacks of its own (coroutines); a large local variable that is still in use can then be overwritten in the same way. On Linux such a program can also stop with the message `cx: missing execution context` or `cx: large locals of another stack are in use` | `win/x86_64`, `win/arm64` (threads of `CreateThread`), `osx/x86_64`, `osx/arm64` (threads of `pthread_create`), static `lnx` programs that make threads with their own `clone` code, and dynamic `lnx` programs with coroutines (they stop with the second message) | v0.5.159, and v0.5.158 with `--via-tape` (fixed in v0.5.160) | On Windows and macOS, take the large buffers of such functions from `malloc` (right in 12 of 12 native runs). In static Linux programs, keep the local arrays small (2048 bytes was right in the test) | Wrong values seen natively on `win/arm64` and `osx/x86_64` (Run `52615780988`) and on `lnx/x86_64`, and on `win/x86_64` under emulation. Three native runs each on `win/x86_64` and `osx/arm64` showed none, but these targets use the same code. The Windows and `lnx/x86_64` examples were right with v0.5.158. The coroutine case was seen on `lnx/x86_64` only; other targets were not tested for it. With v0.5.158 and `--via-tape`, the thread and the coroutine example gave wrong values on `lnx/x86_64`; other targets were not tested |
| KI-159-04 | When a program imports single functions of modules, some uses can be wrong without any message. (1) Two modules define functions with the same names, and the program takes one from each (`#pragma cx use a::add` and `#pragma cx use b::sub`): a call can reach the function of the other module. (2) A function is imported under another name (`#pragma cx use a::add as g`): other uses of the word `add` in the program, such as a local variable or a structure field, are also read as `g` | all six targets are expected to be affected, because the fault comes before code is generated; measured on `lnx/x86_64` only | (1) v0.5.158, v0.5.159; (2) v0.5.120, v0.5.130, v0.5.140, v0.5.145, v0.5.150 and v0.5.154 to v0.5.159. Other versions were not measured (fixed in v0.5.160) | (1) Give the functions different names in the modules. (2) Import the function without `as` | Linux x86_64, v0.5.158 and v0.5.159. (1) `a` and `b` both define `add` and `sub`; the calls of `a::add` and `b::sub` reached `b::add` and `a::sub`, and with different names both were right. (2) `int add = 5; { int g = 7; printf("%d %d\n", add, g); }` printed `7 7` in place of `5 7`, and `5 7` without `as` |
| KI-159-05 | A module and the file that uses it, or two modules, include the same header of the program (not one of the C library), and the header defines a structure or union. The compiler refuses a program that passes, returns or copies such an object by value between them, with `Tape parser stopped near`. An include guard or `#pragma once` does not change this. No wrong value was seen: the program is not built | all six targets | v0.5.159; v0.5.158 with `--via-tape` | Pass a pointer to the object instead of the object | Linux x86_64: v0.5.158 builds the example and prints 5; v0.5.158 with `--via-tape` and v0.5.159 refuse it |
| KI-160-03 | A module without an export list has an enumeration constant, for example `enum { ready = 7 };`, and the program that uses it has a function of the same name. Where the program writes the name without calling it, as in `p = ready;`, it gets the value of the constant and not the address of the function, without a message. A call through that pointer can crash. A direct call `ready()` is refused with `Tape parser stopped near`. | all six; the front end is shared. Run on Linux x86_64 | v0.5.159 as described; other versions: see the list of v0.5.161 | Rename the constant or the function. | **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.** |
| KI-161-01 | One declaration names several functions and starts with the `constructor` or `destructor` attribute, for example `__attribute__((constructor)) void f(void), g(void);`. Only the first function runs before `main` (or after it, for `destructor`). The others do not run, and there is no message. The same holds with `static` in front and with the attribute after the return type. A declaration that puts the attribute after the first name is not affected. | all six; the front end is shared. Run on Linux x86_64 (all versions below) and Linux ARM64 (QEMU) | v0.5.159 to v0.5.161. v0.5.158 refuses the program | declare each function in a declaration of its own: `__attribute__((constructor)) void f(void); __attribute__((constructor)) void g(void);` | **Fixed in v0.5.162: upgrade `cx` and compile the program again.** |
| KI-161-03 | A function returns a pointer to an array, and one of its parameters declares an enumeration constant or a structure tag with a name that the array bound also uses, for example `enum { A = 42 }; int (*f(enum { A = 5 } a))[A];`. The bound takes the name of the parameter (5) instead of the outer one (42). `sizeof *f(0)` and the steps over the returned array are wrong, and there is no message. Prototypes and definitions are both affected. A pointer to such a function, also as a member of a structure or in a cast, is not affected. | all six; the front end is shared. Run on Linux x86_64 and Linux ARM64 (QEMU) | v0.5.159 to v0.5.161. v0.5.158 refuses the program | give the constant or the tag in the parameter another name, or declare the array type first: `typedef int T[A]; T *f(enum { A = 5 } a);` | **Fixed in v0.5.162: upgrade `cx` and compile the program again.** |
| KI-161-04 | A program uses a module that gives it a function, for example `fb`, and the program also defines its own `static` function `fb`, but below the first call. The calls above the definition run the function of the module, the calls below it run the program's own function, and there is no message. It is the same for a module with or without an export list, for a C module, and for a single import (`#pragma cx use m::fb`). v0.5.158 calls the program's own function in both places. A program that defines `fb`, or declares `static int fb(void);`, above the first call is not affected. | all six; the front end is shared. Run on Linux x86_64 | v0.5.159 to v0.5.161. In v0.5.158 a direct call is right, but a function pointer that is set above the definition already gets the function of the module | declare the function above its first use: `static int fb(void);` | **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.** |
| KI-161-05 | A function prototype outside a function takes a structure or union by value that is declared but not defined yet, for example `struct S; int f(struct S a);` with the definition of `struct S` below. This is valid C. The compiler refuses the program with `Tape parser stopped near`. Pointers to such functions, function types made with `typedef`, and prototypes inside a function are not affected. | all six; the front end is shared. Seen on Linux x86_64 | v0.5.159 to v0.5.161. v0.5.158 accepts the program | define the structure or union above the prototype | **Fixed in v0.5.162: upgrade `cx` and compile the program again.** |
| KI-162-01 | A file has `#pragma cx safe`, and a `case` or `default` label stands inside a loop that is itself inside the `switch`. A path that jumps to that label can read a local variable that was not written. The compiler gives neither `CXM-E293` nor a warning, and the program reads an old value from the stack. The two checks for owners miss the same path: a use after the owner was moved or released (`CXM-E294`), and a use of a borrow after its owner was moved or released (`CXM-E296`), are accepted too, so the program can read memory that was already freed. Example: `switch (n) { int x; case 0: x = 1; for (;;) { if (n > 9) return 1; case 1: return x; } }` with `n` equal to 1. Without the pragma there is no such check at all, so nothing changes there. | all six; the check is shared | v0.5.116 to v0.5.162; measured in v0.5.116, v0.5.125, v0.5.130 and v0.5.150 to v0.5.162; versions before v0.5.116 were not measured; `CXM-E294` and `CXM-E296`: missed in v0.5.150, v0.5.154, v0.5.157, v0.5.158, v0.5.160 and v0.5.162, not measured in the others | give the variable a value at its declaration; for an owner or a borrow, do not put a `case` or `default` label inside a loop of the `switch` | Linux x86_64: the example is accepted without a message; the repair is planned for v0.5.163 |
| KI-162-02 | A `.cx` file can call a function that a `.cx` module does not export, if the file declares the function by hand; the compiler does not refuse it, although only exported names should cross. If the type in the declaration is not the type of the function, the result is wrong and there is no message. Example: the module has `int secret(int x)` and does not export it, and the file has `#pragma cx use m` and `extern double secret(double);`: `secret(21.0)` gives 0. The same happens with a declaration of the wrong type for a function that a `.cx` or a C module exports. A call through a declaration of the wrong type is undefined behavior in C, so a correct program gets no wrong value. | Linux x86_64 measured; the other five targets were not measured, and the check is missing in the shared part of the compiler | v0.5.99 to v0.5.162; v0.5.99 to v0.5.115 were measured with a function without parameters (`int secret(void)` declared as `double secret(void)`), and v0.5.115, v0.5.116, v0.5.158, v0.5.160 and v0.5.162 with the example; v0.5.98 refuses the program | Do not declare a function of a module by hand: export it from the module and take it with `#pragma cx use`. The author of a module can make a function `static` | Linux x86_64, public v0.5.162: the program is built and prints 0.000000; with the right type it prints 42. v0.5.163 is planned to refuse a hand-written declaration that reaches a function that is not exported, also one with the right type |

## 2. Disposition of all 168 v0.5.158 known issues

All 168 rows from `release/known-issues-v0.5.158.md` were re-checked for v0.5.159 (`167` fixed, `1` withdrawn (`KI-158-56`), `0` open):

| ID | v0.5.159 Status | Verification Basis |
| --- | --- | --- |
| KI-153-01 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-153-02 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-153-03 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-153-06 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-153-08 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-153-09 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-153-10 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-153-11 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-153-15 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-153-17 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-153-19 | fixed | native Windows x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: the unions with bit-fields have the layout of cl |
| KI-154-01 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-02 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-03 | fixed (no silent overwrite) | A program that needs more than 16 MiB of local objects is refused, or stops with `arena limit exceeded`; checked on Linux x86_64 with candidate `845169fa` |
| KI-154-04 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-05 | fixed | native Windows x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: `pT_return_address_frames.c` equals gcc |
| KI-154-AC1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-154-AC2a | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-AC3 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-E1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-154-N3 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-154-N4 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-N5 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-154-N6 | fixed | native Windows x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: programs that define `_errno` and the other names, 2 of 2 |
| KI-154-N7 | fixed | native Windows x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: programs that define `_read`, `_write` and `_close`, 2 of 2 |
| KI-154-OP2 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-154-ST1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-01a | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-01b | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-01c | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-01d | fixed (no wrong value) | Up to 10 records of 24, 32, 48 or 64 bytes, and up to 8 of 16 bytes, passed by value through a `dlsym` pointer equal gcc on Linux x86_64 and ARM64 (QEMU), candidate `845169fa`. A call with more arguments than the call helper supports (12 records of 24 or 64 bytes, for example) stops with exit status 125 and a message; the default of v0.5.158 refused it at compile time |
| KI-155-02a | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-02b | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-02c | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-03a | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-03c | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-03d | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-03e | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-03f | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-05 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-07 | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-08 | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-09 | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10b | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10c | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10e | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10f | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-10g | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-10h | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10i | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10j | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10k1 | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10k2 | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10k3 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-10k4 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-10l | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10m | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-10n | fixed | A record of 5000 bytes and one of 513 doubles, passed and returned by value: refused with v0.5.158, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-11c | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-11d | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-11e | fixed | The example of this row: wrong or refused with v0.5.154, equal to gcc on Linux with candidate `845169fa` |
| KI-155-12a | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-12b | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-12c | fixed | self-referential macros as arguments (C99 6.10.3.4p2): equal gcc on Linux x86_64 and ARM64 (QEMU), candidate `845169fa`; v0.5.158 differs; repair `4c747a87` |
| KI-155-15 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-18 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-19 | fixed | Linux x86_64 and ARM64 (QEMU), candidate `845169fa`: 35 `strftime` conversions and the `fgets` cases equal gcc; v0.5.158 differs. The repair is in the pinned `cx-pkgs` |
| KI-155-20 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-21a | fixed | `NAN` prints nan and its sign bit is clear, as with gcc, on Linux x86_64 and ARM64 (QEMU), candidate `845169fa` |
| KI-155-21b | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-22 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-24a | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-24c | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-24d | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-24e | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-26 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-27 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-29 | fixed (now refused in part) | `%ls`, `%lc` and `%l[` of the `scanf` family stored narrow characters without a message; a program that uses them is refused now. The other parts of the row give the right result on Linux x86_64 and ARM64 (QEMU), candidate `845169fa` |
| KI-155-30 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-31 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-32b | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-32c | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-32e | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-32f | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-32g | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-32h | fixed | An undeclared `uint` is refused, as by gcc, on Linux x86_64 and ARM64 with candidate `845169fa`; an older release gave a wrong value. With `<sys/types.h>`, where glibc declares `uint`, cx still refuses the program |
| KI-155-33 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-35 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-36 | fixed | native Windows x86_64 and ARM64, cx run 52570260531, candidate `845169fa` |
| KI-155-N04 | fixed | native macOS x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: same output as the compiler of the system |
| KI-155-N08 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-N10 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-TL1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-TL2 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-155-WS3 | fixed | native Windows x86_64 and ARM64, cx run 52570260531 (`popen` for reading and writing) and cx run 52565991310 (`pT_popen_two.c` equals gcc), candidate `845169fa` |
| KI-155-WS4 | fixed | native Windows x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: `pC_append_position.c` equals gcc |
| KI-155-WS5 | fixed | native Windows x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: `fputc`, `fputs` and `fwrite` on an input stream report the error with `EBADF` (`pC_write_input_stream.c`; the C library of Windows accepts the first character) |
| KI-156-S1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-157-L1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-157-P1 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-157-T1 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-01 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-02 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-03 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-04 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-05 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-06 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-07 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-08 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-09 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-10 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-11 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-12 | fixed | The example of this row: wrong with an older release, equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-13 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-14 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-15 | fixed | native Windows ARM64, cx run 52565991310, candidate `845169fa`: the check of the unwind records with `RtlVirtualUnwind` |
| KI-158-16 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-17 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-18 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-19 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-20 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-21 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-22 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-23 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-24 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-25 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-26 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-27 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-28 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-29 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-30 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-31 | fixed | candidate `845169fa`: TAPE_PE_IMPORT_GROWTH PASS functions=726 |
| KI-158-32 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-33 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-34 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-35 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-36 | fixed | The example of this row: wrong or refused with v0.5.158, equal to gcc with candidate `845169fa` on the Linux target that the row names |
| KI-158-37 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-38 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-39 | fixed | native macOS and Windows, x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: the 230 constants of the POSIX ABI check, no difference |
| KI-158-40 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-41 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-42 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-43 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-44 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-45 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-46 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-47 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-48 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-49 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-50 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-51 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-52 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-53 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-54 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-55 | fixed | Linux x86_64 and ARM64 (QEMU) equal gcc, candidate `845169fa` |
| KI-158-56 | withdrawn (not a cx bug) | the example lacked SA_RESTORER; the right form passes on both versions |
| KI-158-57 | fixed | Linux x86_64 and ARM64 (QEMU) equal gcc, candidate `845169fa` |
| KI-158-58 | fixed | native macOS x86_64 and ARM64, cx run 52565991310, candidate `845169fa`: `ftell` gives the end of the file after `fopen` and `fdopen` with `"a"` |
| KI-158-59 | fixed | native macOS ARM64 and x86_64, cx run 52570260531, candidate `845169fa` |
| KI-158-60 | fixed | native Windows x86_64 and ARM64, cx run 52568044615, candidate `845169fa` |
| KI-158-61 | fixed | The example of this row: equal to gcc on Linux x86_64 and ARM64 (QEMU) with candidate `845169fa` |
| KI-158-62 | fixed | native Windows x86_64 and ARM64, cx run 52570260531, candidate `845169fa` |
| KI-158-63 | fixed | native macOS ARM64 (Apple M4), candidate `e2097fd9`: arrays of 33, 65 and 129 MiB, zeroed and with initial values, are right; with v0.5.158 the zeroed ones end by `SIGSEGV`. With candidate `845169fa` the same arrays are right on macOS ARM64 (native) and x86_64 (Rosetta), 12 of 12, and arrays of 80 MB and 36 MB on macOS ARM64 (cx run 52570866637) |
| KI-158-64 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-ENV1 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
| KI-158-ENV2 | fixed | native Windows x86_64 and ARM64, cx run 52568708518, candidate `845169fa`: a program walks the global `environ` and finds a variable set before the start |
| KI-158-ENV3 | fixed | wrong with v0.5.158, right with candidate `845169fa` |
