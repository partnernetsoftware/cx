# cx v0.5.166 Release Notes

- **Version**: `v0.5.166`
- **Pinned `cx-pkgs` commit**: `27eafaf3d691004bdaec11c9feeae24d0518ad27` (`std.lock.tsv`)
- Release tag: `v0.5.166` -> `82410af7345e4d2936c9ca54b7736d3b15aa577c`
- Release assets (six targets): `cx.com` (7950320 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2027-01-02T03:13:39.1150000Z; run 53240389072, attempt 1
- Final SHA-256 checksums: `cx.com` `972b119432783cb884479df9e08218eafe348014c43d7a41889cabe7aa0854ab`; `SHA256SUMS.txt` `9a932a494cafb4df16740513e14aa3e2a2d59947a393d5b5bd40a0d6d1007fcd`; `cx.com.prov.tsv` `9cf187722448bef5b8d5516f6ca58ea8b72c3d5245066d635a72bad5be3b6068`

`v0.5.166` makes `cx check` and the build say the same about a memory fault, refuses a function of a module that is declared by hand, and repairs five known issues. Inside, every call of the operating system now goes through one interface, and the Linux compilers for x86_64 and arm64 can be made from one Tape.

## Who needs to recompile

- **A program that turns a macro into a string with `#`, where the line of that macro ends in a comment or in white space** (`KI-165-07`). The string had a blank too many: a version written as `STR(MAJOR.MINOR)` gave `1 .10` in place of `1.10`. There was no message. Numbers and code were not touched.
- **A program that relies on `cx check` or `#pragma cx safe`** and writes `(free)(p)`, releases and uses a pointer inside one macro, or has functions with an attribute between the type and the name. Older versions could miss a fault there. Run the check again.
- Nobody else, as far as we know.

## What may stop building or change

- **A `.cx` file that declares by hand a function of a module is refused**, as the notes of v0.5.165 announced. This holds when the file does not `use` that module, also when the module comes in only through another one:

  ```c
  #pragma cx use mid        /* mid uses the module base, which exports pub */
  int pub(int x);           /* refused */
  int main(void) { return pub(1) + mid(2); }
  ```

  ```
  cx: CXM-declared-by-hand: h.cx:2: pub is defined somewhere else; take it from a module with "#pragma cx use"
  ```

  How to update: write `#pragma cx use base` in place of the declaration. A file that has the `use` and repeats the declaration is still accepted. So is a declaration of a function that is in no module.
- **The sources of `cx` up to v0.5.158 contain such declarations**, so this version does not build them; those of v0.5.159 and later it builds. v0.5.165 accepts the declarations.
- **A safe file with a fault that was not seen before is refused.** The fault was there; only the message is new.
  - `(free)(p)` counts as a release.
  - A read of a local without a value is found in a function with an attribute, `static int __attribute__((noinline)) f(void) { int x; return x; }`.
- **`cx check` and a build print warnings in new places** in files without `#pragma cx safe`, for the same faults, and for a release and a use inside one macro (`#define END(x) free(x); return (x)[0]`). The program is built as before.
- **`argv[0]` after `cx run FILE -- ARGS`** is the name of the file. It was `--`.

## Changed

### `cx check` and the build agree

- Both read the text behind the macros. The nine correct programs in which only `cx check` warned, named in the notes of v0.5.165, are silent in both.
- Two correct ways to clear a released pointer give no warning any more, and a safe file with the first is accepted: `free(p); (p) = 0;`, and a call that gets `(void *)&p` and clears it.
- A function outside the file, or one that has nothing to do with the program, does not change a result or a count.
- The note `this function may have a fault` appears only where `cx check` names a fault or counts a place as not proven.
- The line at the end of `cx check` says what it counts:

  ```
  cx: check: 1 local read is not proven to have a first value; cx check --unproven FILE lists them
  ```

  The number is about first values only. It does not count the places where a released pointer is not followed; see below.

### `cx run --check` with many blocks

On Linux and macOS a program may have as many heap blocks as it likes. The 8193rd ended the run with `heap-check-resource-exhausted`, although the program was correct. The first 16384 blocks have a guard page each. Later ones are checked when they are released: a double release, an invalid one and a write outside the block are found, but a use after the release is not found at once.

**Known issue `KI-166-01`, found after the release:** in such a program `calloc` can hand out a used block that is not zero, without a message. Only `cx run --check` is affected, not the programs that `cx` builds. See `release/known-issues-v0.5.166.md`; the repair is planned for v0.5.167.

### A message that helps when a function is missing

`cx main.cx other.c -o out` starts with a `.cx` file and no option, so what follows are arguments of the program, and `other.c` is not compiled. The message was `unresolved branch target`. Now:

```
cx: no compiled file defines 'other'
cx: 'other.c' is a program argument, not a compiled source; use: cx build main.cx other.c -o out
```

### `cx --emit-tape`

`cx --emit-tape FILE...` prints the Tape of a file, the form that the compiler turns into machine code, and `cx --emit-tape=NAME FILE...` prints one function. `-b` chooses the target and `-o` a file. See `docs/CLI-AND-PKG-SPEC.md`.

### Signs made of two characters

`<%`, `%>`, `<:`, `:>` and `%:` are read in `.c` and `.cx` files, as C99 says. They were refused.

### Inside the compiler

- Every call of the operating system goes through one interface with a version. The parts for Linux, macOS and Windows fill it in.
- The compilers for Linux x86_64 and arm64 can be made from one Tape. This is tested on every change and is not shipped: `cx.com` holds six compilers as before.
- Speed of compilation is that of v0.5.165. `cxsh` of `cx-pkgs`, Linux x86_64, the median of five runs on a machine that was not idle: build without the cache 854 ms (v0.5.165: 880 ms), build with it 817 ms (806 ms), `cx check` 892 ms (871 ms). We take the differences as noise. The program that comes out is the same, byte for byte. Other systems were not measured.

## Fixed: correct programs that were refused

- `NULL` as the first value of a function pointer with static storage (`KI-165-04`).
- `size_t` and similar names of types after a declaration such as `extern size_t (len)(int);` (`KI-165-05`).

## Fixed: a cache that was not used, without a word

- A directory in `CX_RUN_CACHE_DIR` whose rights are not 0700 is not used, and one line on stderr now says so (`KI-165-02`). The output and the exit code of the program do not change.

## Correction to the notes of v0.5.165

They said, in the second announcement and in `KI-165-01`, that an attribute between the type and the name hides a function from the check of ownership. That was wrong: the use of a released pointer inside such a function, and a function that returns an owned block, were found in v0.5.165 too. Hidden was the check for a first value. The example `f(owner p)` is no form that `cx` knows.

## What the checks still do not see

The same in earlier versions:

- `#pragma cx safe` and `cx check` follow the name of a local variable. They give no message when `p` is released by another function of the program, when a copy of `p` is released or used, when the pointer stands in a member, an array element or a file-scope variable, and when `p` is used after `realloc(p, n)` succeeded. `cx run --check` stops at a use after release when the run reaches it. v0.5.167 is planned to follow the first of these.
- A condition that is always false is understood in the form `do { ... } while (0)`. Others, such as `while (!1)`, `while (0x0)` or `if (0) free(p);`, can give a false warning, and a safe file is refused. Planned for v0.5.167.
- `cx run --check` on Windows has places for 4096 blocks; when they are full, `malloc` gives `NULL`. `cx build --check` is refused. Both are planned for v0.5.167.
- `cx run --check` does not report an access just before a block (`p[-1]`), one in the rounding at the end of a block whose size is no multiple of 16, a read of memory that was never written, or an index through a pointer into an array on the stack or at file scope.

## System functions of macOS programs

- None are new. Programs made by this version use the same system functions as those of v0.5.165: 51 names on x86_64 and 55 on arm64. The tables and the parts of the compiler that write system calls for macOS did not change; the sources were compared, and the programs were not counted again.

## Proofs

- No new proof. The one of `cr_rld` from v0.5.165 stands.
- A limit to know before you write one: the translator from C in `pkgs/proof` of `cx-pkgs` accepts statements about the bytes of a C string, about `memcpy`, and about two arrays that may overlap, although it does not model them. Do not rely on such a statement. v0.5.167 is planned to refuse them. The proof of `cr_rld` uses none of them.

## Known issues

Repaired: `KI-165-01`, `KI-165-02`, `KI-165-04`, `KI-165-05` and `KI-165-07`. Open: `KI-165-03`, two declarations of one function that do not agree (planned for v0.5.167), and `KI-165-06`, `#include "stdio.h"` with quotes (planned for v0.5.168). Details and evidence: `release/known-issues-v0.5.166.md`.
