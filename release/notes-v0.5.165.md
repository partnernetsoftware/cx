# cx v0.5.165 Release Notes

- **Version**: `v0.5.165`
- **Pinned `cx-pkgs` commit**: `227dee58705f2e1d2b24daa5fae1fb7bae2fe954` (`std.lock.tsv`)
- Release tag: `v0.5.165` -> `5cda033641abf8a468973426d3e6e2c3887f49af`
- Release assets (six targets): `cx.com` (7773776 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2027-01-01T09:32:07.5900000Z; run 53119545443, attempt 1
- Final SHA-256 checksums: `cx.com` `3fae61dc2b16c04a43c9c29301f389715a95474ef46e205e27e4922430af3dce`; `SHA256SUMS.txt` `f835462526f5a3ba58fa9f558e402de0a0d1c385a84126ecd80ce5b30ac56331`; `cx.com.prov.tsv` `b5f2587d78b2c2539fd286caa22104986486b87b5718b432e997a84d26de9deb`

`v0.5.165` does each step of a compilation once. It reads and scans a module file one time instead of three, and it can keep the work on library files for the next run. `cx` is now built and tested without any other C compiler.

## Who needs to recompile

- **A program that relies on `cx check` or `#pragma cx safe` and has a `weak` function (`KI-164-02`), or writes a release in an unusual way (`KI-164-03`).** Older versions could miss a fault there. Run the check again.
- Nobody else. The code that the compiler generates is right in `v0.5.164` in all cases that we know; `cx -run` lost arguments (`KI-164-04`), and with this version it does not.

## What may stop building or change

- **Building `cx` itself with `gcc` or `clang` is no longer possible.** `cx` is built with an earlier `cx`. How to update: take the released `cx.com` of v0.5.164. Programs that you build with `cx` are not affected.
- **`cx check` now looks into modules under `apps/` of the package library.** Before, it passed over them without a message. A program that uses such a module can get new warnings or errors from `cx check`, and the check takes longer.
- **A safe file that relies on the body of a `weak` function** (`KI-164-02`). Another file may put its own function in the place of a `weak` one when the program is linked. So `cx check` and `#pragma cx safe` no longer conclude anything from its body. A read that only a `weak` function guarded, or a variable that only a `weak` function filled, is reported as not proven, and may be refused in a safe file. Give the variable a value where it is declared.
- **A safe file that releases a pointer in an unusual way and uses it afterwards** (`KI-164-03`), for example through `#define F free`. The fault was there before and is now seen.

## Announced for v0.5.166: a declaration by hand is refused

A `.cx` file that declares a function of a module in the same program, and does not `use` that module, is refused from v0.5.166 on. This version still builds it, and `cx check` warns, now also when the module comes in only through another module; v0.5.164 was silent there.

```c
#pragma cx use mid        /* mid uses the module base, which exports pub */
int pub(int x);           /* v0.5.166 refuses this line */
int main(void) { return pub(1) + mid(2); }
```

How to update: write `#pragma cx use base` in place of the declaration. A declaration of a function that is in no module, or in the C library, goes on as a warning.

A second announcement for v0.5.166: a function with an attribute between its type and its name, `void __attribute__((noinline)) f(owner p)`, is not looked at today by the checks of ownership and initialization. From v0.5.166 on it is, and a safe file with a fault behind such a function is refused.

## Changed

### Faster compilation

Measured on Linux x86_64 with `cxsh` of `cx-pkgs`, the median of five runs. Both versions compile the same file with the same library and give the same program. Other systems were not measured.

| | v0.5.164 | v0.5.165 | |
| --- | --- | --- | --- |
| build, empty cache | 988 ms | 889 ms | -10 % |
| build, filled cache | 965 ms | 761 ms | -21 % |
| `cx check`, empty cache | 1172 ms | 1021 ms | -13 % |
| `cx check`, filled cache | 1105 ms | 849 ms | -23 % |

- The work on library files is kept for the next run, by default, below `~/.cx/run`; `CX_FE_CACHE=0` switches it off. The cache holds files of `std/` and `pkgs/`, never yours. The result is the same with and without it, byte for byte. `CX_TIMING=1` prints how often it was used.

### A build warns about proved memory faults

`cx build` and `cx -run` now print a warning for a fault that the compiler can prove in a `.cx` file: a use after free, a double free on one of the paths, a read through a null pointer, a read of a local that has no value yet. Before, only `cx check` did so. Example:

```
cx: a.cx:1: warning: use after free of p in main
```

- The program is built as before, with the same bytes, and the exit code does not change. What a build refused before (a plain double free in one function) it still refuses. A file with `#pragma cx safe` refuses the fault, as before.
- A build never warns about something that `cx check` does not report. The other way round it can be silent: where a macro has another text under `#if`, is defined again, renames `free`, or holds a `return`, `cx check` may warn and the build does not. In the nine cases that we know, the program is correct and the warning of `cx check` is a false one.
- A release and a use inside one macro (`#define END(x) free(x); return (x)[0]`) are found by neither of the two. Both points are planned for v0.5.166.
- `cx check` warns falsely in two more cases, and the build does not: `free(p); (p) = 0;`, with the name in parentheses, and a call that gets `(void *)&p` and clears it. Write `p = 0;`. The repair is planned for v0.5.166.
- A build can also print `note: this function may have a fault, and the check for released memory could not read all of it`. It is no proof of a fault: the front end marked the function, and the checker could not follow it to the end. The program is built as usual. Of 608 programs in the tools and tests of `cx` three get this note, all of them without a fault that `cx check` can name. The wording is to be made clearer in v0.5.166.
- It costs about 0.6 % more instructions when `cx` compiles itself, and less than 1 % in the other programs that were measured (`cxbun`, `cxgrep`, `cxsh`). `CX_SIEVE=0` switches the warnings of a build off.

## Fixed: correct programs that were refused

- A declaration inside `#if 0` in a module file. It was taken for a declaration of the module: `module m declares g but does not define it`. Text inside `#if 0` that is not C at all is accepted, too.

  ```c
  #pragma cx module m
  #pragma cx export f
  int f(int x) { return x; }
  #if 0
  int g(int);
  #endif
  ```

- Not covered: the same declaration under `#if X`, `#ifdef _WIN32`, or the `#else` of `#if 1`.
- The address of a member behind a literal null pointer, `&((struct S *)0)->x`, the old way to write `offsetof`. It is no read. `cx check` warned about it with `CXM-E292`, and a safe file was refused.

## Fixed: lost arguments

- **`cx -run` passes every argument** (`KI-164-04`). A program started with `cx -run` got at most 126 arguments, and the rest was lost without a message.

## Fixed: a release that the checks did not see

- `free` or the name of the pointer broken by a backslash at the end of a line, a macro that stands for the name only (`#define F free`), and a macro that makes the name with `##` (part of `KI-164-03`). A later use or a second release is now reported, and refused in a safe file.
- Still not seen: `(free)(p)`, and a function that takes ownership and has an attribute between its type and its name (`KI-165-01`).

## What the check of released pointers covers

`#pragma cx safe` and `cx check` follow the name of a local variable: `free(p)` and then a use of `p`, or a second release, on every path and round a loop. They give no message when `p` is released by another function of the program, when a copy of `p` is released or used, when the pointer stands in a member, an array element or a file-scope variable, and when `p` is used after `realloc(p, n)` succeeded. It was so in earlier versions, too; it was not written down. The number at the end of `cx check` does not count these places. `cx run --check` stops at them when the run reaches them, so use it for the tests of a program that passes pointers around. v0.5.167 is planned to follow the first of these forms.

## Limits of `cx run --check`

`cx run --check` finds an access behind a heap block, a use after free and a double free. Three things to know, all the same in earlier versions:

- **A program with more than 8192 heap blocks at one time is stopped**, with `heap-check-resource-exhausted` and exit code 120, although it is correct. It is a limit of the tool and no fault in the program; without `--check` it runs. The repair is planned for v0.5.166.
- It does not report an access just before a block (`p[-1]`), nor one in the rounding at the end of a block whose size is no multiple of 16.
- It does not report a read of memory that was never written, and not an index through a pointer into an array on the stack or at file scope.

## System functions of macOS programs

- None are new. For the same source files, programs made by this version use the same system functions as those of v0.5.164: 51 names on x86_64 and 55 on arm64. The parts of the compiler that write system calls for macOS did not change.

## Proofs

- `cr_rld` of `std/core/coregate.cx`, a small function that lets 0 to 256 through and turns every other number into 256, is proved from its C source in the proof kernel of `cx-pkgs`: five theorems (it is safe, its value, its range, and two special cases), with no axiom of its own. The gate `pkgs/proof/check-proof-cr-rld.cx` reads the function from the source each time and goes red when it changes. It rests on the kernel, on the translator `proof.ctrans` and on the sizes of the types of 64-bit Linux and macOS. The gate runs in `cx-pkgs`, not in this repository.

## Known issues

Repaired: `KI-164-01`, `KI-164-02` and `KI-164-04`. Repaired in part: `KI-164-03`; what is left is `KI-165-01`. New in the list, though old: `KI-165-02`. Details and evidence: `release/known-issues-v0.5.165.md`.
