# C modules, and no `#include` in `.cx` (`plans/c-modules.md`)

C99 is hard to maintain because its pointers, headers and macros have no clear border. cx keeps C99 in `.c`
modules. A `.cx` file reaches them with `#pragma cx use` and sees only what they export. "Refused" below means:
the compile stops before code generation, exit code 1, with the file and line.

## Status

- In force since v0.5.161: C modules, and the refusal of `#include` in a `.cx` file.
- v0.5.162 removed the last exception, a list of nine library files (section D).
- From v0.5.164: two C modules that include the same header pass its structures and unions by value (B13d).
- Open, planned for v0.5.163: a file that declares a private function of a `.cx` module by hand (`extern int name(void);`)
  reaches it. A C module keeps such a function to itself (B13), but the message does not say why yet.
- Settled on 2026-12-31, planned from v0.5.164 on: no function declared by hand in a `.cx` file (A6).

## A. CX-M-6 `#include` in a `.cx` file

- **A1.** A `.cx` file does not contain `#include`. Other cx code comes in with `#pragma cx use`;
  C code comes in through a C module (CX-M-7).
- **A1a.** A script counts as a `.cx` file: its first line starts with `#!` and has `-run`, and its suffix is not
  that of C. Other text without a suffix, such as `/dev/stdin`, is C.
- **A2.** The rule looks at directives that the preprocessor reads. `#include` in a comment, in a string,
  or in a group that `#if` skips on this target is not an error for the compiler. `cx check` reports
  skipped groups too, because another target may read them.
- **A3.** The implicit prelude is not an `#include` and stays as it is. It does not grow to replace headers: a name
  of the C library that the prelude does not have, such as `signal`, `gmtime`, `isnan` or `EXIT_FAILURE`, comes in
  through a module that exports it, or not at all. That these names go with the `#include` is the purpose of the rule.
  So the headers of POSIX give `STDIN_FILENO`, `S_IRUSR` and the other modes, and `gettimeofday` to a `.c` file that includes
  them, and a `.cx` file may use these names for its own.
- **A3a.** A message about such a name in a `.cx` file names a module, never a header.
- **A3b.** `jmp_buf`, `setjmp` and `longjmp` are the one exception, because no module can hold them: the frame that called
  `setjmp` would be gone when `longjmp` runs. A name that was only ever reachable by a header, such as `sig_atomic_t` or
  `SIG_ERR`, is no exception.
- **A4.** A `.c` or `.h` file may contain `#include` as in C, also of a `.cx` file; that `.cx` file itself
  still may not contain `#include`.
- **A5.** Message: `cx: CXM-include-in-cx: FILE:LINE: #include is not allowed in a .cx file; use "#pragma cx use", or a C module for C code`
- **A6.** A `.cx` file does not declare a function by hand that is defined somewhere else, with the word `extern` or
  without it. It takes the function from a module with `#pragma cx use`; what is still missing gets a module. The reason
  is the same as for A1: nobody compares such a declaration with the real function. With `int add(int a, int b)` in a C
  file, `double add(double, double);` in a `.cx` file is compiled without a word and gives 0 (measured with v0.5.162).
  A declaration of a function that the same file defines further down stays allowed. The rule looks at the meaning, not at
  the word: declared here, not defined here, and not from a module.
- **A6a.** Steps. v0.5.164 makes the exact list for `cx`, `cx-pkgs` and `moltbaby`, and `cx check` warns. Then the refusal
  comes in two parts, so that it does not wait for the last of our own files:
  1. *v0.5.166: the function is defined in a module of the same program*, a `.cx` or a C one, and the file does not `use` that
     module. The compiler and `cx check` refuse it. The way out is one line, `#pragma cx use`, and nothing has to be written
     first. The notes of v0.5.165 announce it.
  2. *Every other function defined somewhere else*: in a file that is no module, or in the C library. `cx check` goes on
     warning. The first release after `cx`, `cx-pkgs` and `moltbaby` have none left refuses it, and the notes of the version
     before announce it.

  A module that the file has only through another module is not one that it uses.
  A file that has the `use` and repeats the declaration is not refused: the function comes from the module, and the
  compiler compares the two types (`CXM-declared-otherwise`).
  When a source file becomes a module, the declarations of its functions in other files go in the same change.
  The compiler's own sources, which are several `.cx` files compiled together, become modules or stand in the list
  `facts/declared-by-hand.tsv` with a version in which each entry ends. The gate `declared-by-hand` reads every arm of an
  `#if`, keeps that list equal to what the tree has, and refuses an entry whose version is reached. `extern` variables
  are counted apart. A `.c` file is not touched by A6; what it cannot reach is in B13.
- **A6b.** Message: `cx: CXM-declared-by-hand: FILE:LINE: NAME is defined somewhere else; take it from a module with "#pragma cx use"`.
  As a warning of `cx check` it starts with `cx: warning: ` and does not change the exit status. There is one for each
  declaration, also of a function that nothing calls. `cx check` reads what the preprocessor leaves on its own system, so a
  declaration in a group that `#if` skips there is named only on a system that reads it. A file below `CX_PKGS` is
  warned about when it is given to `cx check` itself, not when a program uses it.
- **A6c.** A function of a system library that has no C source to include:
  - *Found when the program runs* (`dlopen`, `LoadLibrary`): use the library module for it, as `pkgs/sqlite/db.cx` does with
    `sys.ffi`. Nothing is declared, so A6 does not concern it. A program that turns the address into a function pointer
    writes the type by hand all the same, and the compiler cannot compare it; such code belongs in a C module too.
  - *Bound when the program is linked* (`#pragma cx import "libSystem" NAME`, macOS): the pragma and the declaration stand
    in a C module, which exports a function of its own; the `.cx` file uses that module. Where the system header is
    available to cx, the C module includes it instead of writing the declaration.
  - The type in the C module is still written by a person. It is copied from the header of the vendor, and a test on that
    system calls the function and compares a result.
  - One such module for each system serves a whole package. Measured with v0.5.165: a module that a program uses comes in whole,
    so each function of the system that it calls is bound, also when the program never calls it. On macOS the name is then in the import
    table. On Linux a module with `dlopen` makes a static program a dynamic one. So `dlopen`, `dlsym`, `dlclose` and `dlerror` stand in a module of their
    own, and so does a name that an older release of the system does not have. The module exports names of its own, not `fcntl` or `ioctl`.

- **A6d.** A file that another C compiler builds too (the first build of cx with gcc or clang) gets no lasting exception. It is
  written in two branches, and cx reads only the first:

  ```
  #if defined(__cx__)
  #pragma cx use helper
  #else
  int helper_add(int a, int b);
  #endif
  ```

  A declaration in a branch that is false for cx on every target is not a declaration for cx: A6 does not concern it, and the
  list does not count it. The check accepts for this only a condition on `__cx__` or `__UNISA__` alone; a condition on a
  system or processor still counts, because cx reads it on another target. `#pragma cx use` accepts `__cx__` in its condition,
  not `__UNISA__`.
- **A6e.** A test about a declaration written by hand is no exception either. If its subject is C, it becomes a `.c` file; if
  its subject is the refusal, it expects the message.
- **A6f.** A function that the host program supplies to a library is no exception. The library has a small module that keeps the address, and
  the host hands its function over at the start:

  ```
  static void (*on_panic)(const char *);
  void core_host_set(void (*panic)(const char *)) { on_panic = panic; }
  ```

  The library calls through this module, which also says what happens when the host handed over nothing. So nothing is declared by hand, the library
  builds without a host, and a host may be a module or not. `#pragma cx import` is for the library of the system, not for this.
  Before that, a library with a declaration such as `extern void core_host_panic(const char *);` is refused from v0.5.166 on only when the host
  defines the function in a module; a host that is an ordinary file keeps working until the second part of A6a.

## B. CX-M-7 C modules

### Mark and lookup

- **B1.** A C module is a `.c` file that has the line `#pragma cx module NAME` before its first token of C code.
  Only comments and empty lines may stand before it; an `#include`, a `#define` or any other line there is refused.
  `NAME` is the file name without `.c`.
- **B2.** `#pragma cx use PKG.NAME` looks at each level of CX-M-2 for `NAME.cx` and `NAME.c`.
  Both at the same level: refused, with both paths. A `.c` file without that line is not a
  candidate; if it is the only file with that name, the "no file" message says so.
- **B3.** `dock` is not needed: the suffix `.c` and the `module` line say enough. Any package may have a C module.
- **B4.** A C module does not define `main`. It may have `#pragma cx use` lines, after the `module` line and
  before the first C code (a later one is refused, as in `.cx` modules today), and then sees the public names of those modules. The graph stays acyclic.

### What is visible outside

- **B5.** Only names in a `#pragma cx export NAME` line are visible. A C module with no export line is refused
  (this differs from a `.cx` module, where functions that are not `static` are public by default).
- **B6.** `NAME` is one of: a function defined in the file and not `static` (a `static` one is refused, as in `.cx` modules today); a `struct`, `union` or `enum` tag, written
  `export struct NAME`; a typedef name. Exporting an `enum` exports its constants.
  A name that is not defined is refused, as for `.cx` modules today.
- **B6a.** `use PKG.NAME as q` and `use PKG.NAME::f as g` work as with a `.cx` module, for functions, types, tags and enum
  constants. Behind `q::` a name that the module does not export is refused with its file and line: `CXM-module-name`. Several names
  of one module make one message with the line of each, as do plain calls of functions that a module keeps to itself.
- **B6b.** A type, tag, constant, macro or function that a `.cx` module keeps to itself never stands in front of a public name
  of a C module, in either order of the uses and also when it comes through another module. When both are public,
  the file that writes the name is refused, also when they are declared alike: `NAME is exported by both A and B`; a public macro beside a public constant, type or
  tag is refused at once.
- **B6c.** (v0.5.162, `KI-160-03`) A module exports an enum constant and the file has a function of the same name: the
  name means the function of the file, everywhere in that file. A use as a number is refused with `CXM-not-a-number`; the
  constant is reached with `#pragma cx use PKG::NAME as OTHER`. It never becomes the address of the function without a word.
- **B6d.** (v0.5.164, `KI-163-02`) A function that a module does not export belongs to that module alone, also when it is marked
  `weak` or `inline`: every call inside the module reaches the module's own body, whatever other files of the program define. `weak`
  says nothing there. A module that wants a default which another file can replace exports the function; an exported `weak` function
  gives way to a function of the same name in a `.c` file that is not `weak`, as before. This holds for every module on the command
  line, also for one that no file uses: a `.c` file that declares its private function by hand is refused with `CXM-private-function`.
- **B7.** Objects (variables) are not exported in this version. Use a function.
- **B8.** Macros never cross, in either direction. The user's macros do not change the C module, and the
  C module's macros do not reach the user.
  A `-D` option of the command line is not such a macro: it reaches every unit of the program, C modules included,
  as it reaches `.cx` modules today. Settings that belong to one library stand as `#define` in its C module, before its includes.
- **B9.** The interface is read from the C code (CX-M-5). There is no second, hand-written declaration.
- **B10.** Every type in the signature of an exported function must be usable outside:
  - a base type, a pointer to one, or an exported type: yes;
  - a pointer to a `struct` or `union` that is not exported: yes, as an opaque type, whose members and size are unknown outside;
  - such a `struct` or `union` by value: refused, with the function and the type, unless a C module that this one uses
    exports the same type (B13d);
  - a typedef name that is not exported: replaced by the type it names, under the same rules;
  - a pointer to a function: the same rules for each of its parameters and its result, at any depth;
  - an exported `struct` or `union` with a member, by value, of a `struct` or `union` that is not exported: refused,
    with both names, unless B13d applies. A pointer member is allowed and opaque. An unnamed `struct` or `union` member is part of the
    exported type, not a type of its own;
  - an `enum` that is not exported: replaced by the integer type that the compiler gives it, by value and behind a pointer;
  - a type from a system header, such as `struct stat`, is not defined in the file. It cannot be exported and
    cannot be passed by value, nor be a member by value of an exported type; a pointer to it is opaque. The message
    names the type and says that it comes from a system header.
  `union` is treated as `struct` in every line of B10.
  A type of more than 16 pointers, arrays and functions, a chain of more than 64 typedefs, or more than 64 unnamed
  records inside each other is refused.
- **B10a.** The tag of an opaque type is visible to the user as an incomplete type, so that a handle can be stored:
  `struct foo *h;`. A `struct` without a tag (`typedef struct { ... } T;`) that is not exported cannot stand in the
  signature of an exported function: refused, with the hint to give it a tag or to export `T`.
- **B11.** `static inline` functions in included headers are private. To offer one, write a function and export it.
- **B12.** A function with `...` may be exported. `va_list` in a signature is refused in this version.

### Names and linking

- **B13.** A name with external linkage that is not exported belongs to the module. The same name in another
  module or in the program is a different object. This is needed for large C libraries. The same holds for
  everything that C limits to one file: `static` names, tags, typedef names and enum constants of a C module that are
  not exported never meet those of another file, neither with an error nor by being merged.
- **B13a.** A name that the module uses and does not define comes from its imports, or from libc and the system
  libraries it names, and from nowhere else. A function or variable of the same name in the program or in another module is never taken.
  A module that defines a name of libc keeps it to itself: the program and libc go on using libc's.
- **B13b.** An exported name follows the rules of `.cx` modules: if a file that uses the module defines the same name, or
  uses another module that exports it, the compile is refused with both places. An opaque tag that two modules have in
  common is refused only where a file writes that tag; using both modules is allowed. A file that defines its own
  `struct foo` and uses a module whose signature shows an opaque `struct foo` is refused, with both places: the signature
  shows that name to the user, so it counts as an exported one. A private tag that no signature shows never meets the user's.
- **B13c.** So two C modules share nothing but what they export, and the types of B13d. A library of several `.c` files becomes one C module
  whose file includes the others (A4), or stays on the command line.
- **B13d.** A header that two C modules include defines its types once in each. A `struct` or `union` of one module and
  one of the other are the same type when both have the same tag, or typedef name if there is no tag, the same members in the
  same order, each with the same name, type, offset and width, and the same size and alignment. The types of the members are
  compared by the same rule, also behind a pointer. An `enum` is the same if it has the same enumerators with the same values. An object of such a type passes from one module to the other by value.
  The header and the line do not count: a macro, a `#pragma pack` or a typedef can give one line two layouts.
  - Both modules may export the type, and a file may use both.
  - If a module has the type in its interface by value and does not export it, a C module that it uses has to.
  - Where the two have to be one type and are not, the compile is refused:
    `cx: CXM-module-type: struct Box of lib.n is not that of lib.m: member b`.
  This holds between C modules only. A `.cx` module and a C module never share a type that each of them defines.
- **B14.** A C module may call libc functions through the headers it includes. A function that is declared and called but
  neither defined, imported nor known is refused by name. So is an `extern` variable.
- **B15.** The file must stay valid for a plain C compiler, which ignores the pragmas. Nothing else in it is cx syntax.

### Checking

- **B16.** The compiler checks B1 to B14 when it loads the module. `cx check FILE.c` checks the same with the same
  code, also for a file nobody uses. A2 and B1 to B14 are the whole list.
- **B17.** `--check` and the run-time bounds checks apply to the code of a C module as to any C file.

## C. Test cases the implementation needs

Accept: opaque handle; exported struct by value; exported enum constants; two C modules with the same private global;
a private macro with the same name as the user's variable; the same source built with gcc;
C module that uses a `.cx` module; use by symbol and by alias; all six targets, with `-run` and as a file.

Also accept: a private global and a private function with the same name as one of the program, and of a second C module; a private
`struct` tag that another module defines differently; a program that defines a function with the name of a libc
function the module calls; two modules with the same opaque tag; a private enum in a signature. Each runs on every target and
prints values that show which object was used.

Types that two C modules share (B13d): `tests/check-c-shared-records.cx`.

Refuse, each with its own text: `NAME.cx` beside `NAME.c`; no `module` line; name unlike the file name; no export;
export of an unknown name; export of a variable; private struct by value; private struct without a tag in a signature; system struct as a member of an exported struct;
an exported name that the user defines too; the user defines a tag that a used module shows as opaque; export of a `static` function; `use` after the first C code; `#include` before the `module` line; an undefined `extern` variable; user reads a private macro, a private type
or a member of an opaque struct; `main` in the module; a cycle; `#include` in `.cx`, also with a line splice, with comments inside, by a macro name, and in a script without a suffix.

Must not change: programs that name a `.c` file on the command line; plain C programs.

## D. No `.cx` file has an `#include`

Done in v0.5.162. The compiler had a list of nine library files that could keep an `#include`; the list is gone, and the
files changed in this way:

| File | Way out |
|---|---|
| `pkgs/cpu/feat.cx`, `pkgs/crypto/aes.cx`, `pkgs/crypto/crc32.cx`, `pkgs/crypto/gcm.cx`, `pkgs/crypto/sha256.cx`, `pkgs/scan/bytes.cx` | the `.c` file beside each becomes a C module |
| `std/sys/time.cx` | a C module holds the code that needs `<time.h>` and exports its own struct and functions; the compiler does not learn `struct tm` or `gmtime_r` |
| `std/sys/sig.cx` | no header is needed: a plain `int` flag and the value -1 take the place of `sig_atomic_t` and `SIG_ERR`, which the compiler does not learn |
| `std/sys/guard.cx` | the compiler knows `jmp_buf`, `setjmp` and `longjmp` without a header. It cannot become a C module: the frame that called `setjmp` would be gone when `longjmp` runs |

A compiler before v0.5.161 cannot use a C module. `cx-pkgs` from f43b0422 therefore needs cx v0.5.161 or later; the last
commit for older compilers is 0cc667c8.

A name that the compiler provides without a header never overrides a name of the program.

## E. What is missing before modules are done

| Step | Version or condition |
|---|---|
| A function of a module of the program is not declared by hand (A6a, first part) | v0.5.166 |
| The sources of the compiler have no such declaration: 49, 53 and 57 rows of `facts/declared-by-hand.tsv` | before v0.5.167, v0.5.168 and v0.6.0 open |
| Every other function is refused as well (A6a, second part). A function that the same file defines further down may still be declared first (A6) | v0.5.169, or v0.5.168 if all is clean before its freeze: `cx`, `cx-pkgs` and `moltbaby` have none left, and the six names that `.cx` reaches on macOS without a module have one. The release before announces it |
| A variable declared by hand with `extern` | the same rule, after the functions; counted until then |
| A module exports a variable (B7) | not planned: a function gives the value |
| The interface of a module says who owns a pointer | v0.5.170 (`plans/p7-safety-design.md`, section 11) |

## F. Names that show where they come from

**Today.** The language has the forms (`spec/cx-language-spec.md`, CX-M-1), and the code hardly uses them: of 9192 `use` lines in `cx-pkgs`
(1864c0e3 with `std.core.host`, 2027-01-02) 10 have an alias or name one function. The prefixes of the functions do not help a reader: `mem.heap` has `mm_`,
`text.text` has `tx_`, and `sys.fs` and `sys.proc` both have `sy_`.

- **F1.** New code, examples and documents take a module with `as`, or take single names with `::`. Files that exist are changed when they are
  worked on, not in one sweep.
- **F2.** (after v0.5.168) `cx-lint` gives a hint, not an error, for a new `use` of a whole module without `as` in a file that uses three or
  more modules. Generated files are left out.
- **F3.** (no version) A module gives a function a short name for use behind an alias, so that `heap::zalloc` stands beside
  `heap::mm_zalloc`. It is taken up when F1 has been tried in one package and the double prefix is found to disturb.
- **F4.** (no version) Several names in one line, `use mem.heap::{mm_zalloc, mm_free}`. It is taken up when files with many single lines show the need.
- **F5.** (v0.5.168) Every form in the table of CX-M-1, and every refusal beside it, is a case of a check that reads the table. A form
  that is missing there, or that the compiler treats in another way, makes the check red. On 2027-01-02 three statements of that document were out of date: a form was missing, `-c` was
  described though it is refused, and nine library files were said to keep an `#include`.
