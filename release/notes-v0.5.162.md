# cx v0.5.162 Release Notes

- **Version**: `v0.5.162`
- **Pinned `cx-pkgs` commit**: `f43b042224c74e708c61d62167b16f1a53722725` (`std.lock.tsv`); it was `418220c9` in `v0.5.161`
- Release tag: `v0.5.162` -> `dc2e19e5ee3693555e102ecc0f1c8c3c394f849b`
- Release assets (six targets): `cx.com` (7101536 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-31T02:37:19.3710000Z; run 52887483086, attempt 1
- Final SHA-256 checksums: `cx.com` `97b9f4e87dbcd73e731949c83c62bf1514575418db9cac7e731867de6f0e2693`; `SHA256SUMS.txt` `8366ca451da7817fab245ee0756f717c1caa4fdbcf2e9c9aa81cb660e6be0966`; `cx.com.prov.tsv` `83e8d850955e4f43182839d67cbb8f58bd2e0c173f32cc819bffbb70a762fbb4`

`v0.5.162` starts the memory safety work: fewer correct programs refused, `--check` on Windows, and bounds checks that stay on inside `unsafe { }`. It also repairs wrong results and false refusals of `v0.5.161`.

## Who needs to recompile

Recompile with `v0.5.162`:

- a C program for Windows that asks `isatty` (`KI-161-02`);
- a C program with `__attribute__((constructor))` or `destructor` before a declaration of several functions: only the first one was run (`KI-161-01`);
- a C program with a function that returns a pointer to an array, where a parameter declares a constant or a tag that the bound also names (`KI-161-03`);
- a program that calls its own `static` function above the definition, when a module that it uses has a function of that name (`KI-161-04`);
- a `.cx` program with a function that has the name of an enumeration constant exported by a module that it uses, when the function's name is put into a function pointer or a table: the call crashed (`KI-160-03`).

## Added

### `--check` on Windows
- `cx run --check FILE` works on Windows x86_64 and ARM64. `v0.5.161` refused it.
- Found on both native machines: a write past the end of a heap block, a use after free, and a null pointer access. The program ends with status 120.
- Limit: a null pointer access in a program that never uses the heap is not reported. It ends with the status of Windows for an access violation, `0xC0000005`. On Linux such a program ends by the signal.
- An image with `--check` for Windows can be built on another system, but it runs only on Windows.

### `#pragma cx use` inside `#if`
- A module for one system can be named in a portable file:

  ```c
  #if defined(_WIN32)
  #pragma cx use win_part
  #endif
  ```

- The condition may use `0`, `1`, `!`, `&&`, `||`, parentheses and `defined` of `__linux__`, `__APPLE__`, `_WIN32`, `__x86_64__`, `__aarch64__` and `__cx__`. Anything else is refused with `CXM-use-cond-non-target`. Write `#if defined(_WIN32)` or `#ifdef _WIN32`, not `#if _WIN32`.
- The target of the build (`-b`) decides, not the machine. In a branch that does not hold, the module is not looked for.

### Macros of a module under `use a as q`
- In `q::M(...)` the names in the body of the macro are those of the module first, also when the module does not export them. Until `v0.5.161` a name that was not exported was taken from your file, without a message.
- The same holds for a name that `##` makes in the body. If `##` joins a name of another module, as `r::K`, that module must export the new name.
- With a plain `#pragma cx use a` nothing changes.

## Behavioral changes

### Bounds checks stay on inside `unsafe { }`
- An index outside a local array inside `unsafe { }` now stops the program with status 125 and the line, with and without `#pragma cx safe`. Before, the program read or wrote other memory and went on.

### Reads that may be uninitialized, under `#pragma cx safe`
- If only an array element written in a loop, an element at a run-time index or an out-parameter is in doubt, the read is now the warning `CXM-W293`, and the variable is filled with zero. `v0.5.161` refused such programs with `CXM-E293`. The zero makes the read defined, not right: look at the warning.
- A read that a path reaches without a write is still refused with `CXM-E293`. Without the pragma nothing changes.

## What may stop building

- **A pointer to a function with another structure**: `int (*f)(struct B *) = ga;` with `int ga(struct A *)` is refused with `CXM-function-type`. It was accepted, and the call read the wrong memory. How to update: correct the type, or write a cast if both structures begin alike and you mean it.
- **A macro used as `q::D` that defines at file scope a name of its module**: refused with `CXM-alias-name`; the message names the macro and the line. Declarations, and definitions inside a function, still build. How to update: give the definition another name in the macro.
- **A macro used as `q::M` where `##` makes the name of a macro that the module does not export**: export that macro.
- **An older checkout of `cx-pkgs`**: nine library files still had an `#include` that `v0.5.161` let pass (`std/sys/guard.cx`, `std/sys/sig.cx`, `std/sys/time.cx`, and files of `pkgs/cpu`, `pkgs/crypto` and `pkgs/scan`). `v0.5.162` refuses it with `CXM-include-in-cx`, as in every `.cx` file. How to update: use `cx-pkgs` `f43b0422` or later. That library needs `v0.5.161` or later: `v0.5.160` and older do not build it. If you keep an older compiler on the same machine, give it its own checkout at `0cc667c8` or before, and name that directory in `CX_PKGS`.
- **A constant of a module with the name of a function of your file** (`KI-160-03`): if a module exports the enumeration constant `fb` and your file has a function `fb`, the name now means your function in the whole file. A use as a number is refused with `CXM-not-a-number`, and so is a use as a data pointer, such as `void *p = fb;` (write `&fb` for the address of the function). Until `v0.5.161` such a use gave the constant, and a use as a function was refused or crashed. How to update: write `#pragma cx use a::fb as NAME` and use `NAME` for the constant.
- **A `static` function that is defined below its first use, with a type that is also declared below that use** (`KI-161-04`): if a module that the file uses has a function of that name, the program is refused, in most cases with `CXM-late-static` and the line; a structure result used at once can give a parser message instead. `v0.5.160` and `v0.5.161` called the function of the module, without a message. How to update: move the type and a declaration such as `static R fb(void);` above the first use.

## Fixed: correct C that was refused

- `int x = 3, g(void);`: objects and functions in one declaration.
- `struct S; int f(struct S a);` with `struct S` defined below (`KI-161-05`).
- Inside a function, a declaration of a function that returns a pointer to a function or to an array.

## Fixed known issues

`KI-160-03`, `KI-161-01`, `KI-161-02`, `KI-161-03`, `KI-161-04` and `KI-161-05` are repaired. `KI-159-05` stays open, and `KI-162-01` and `KI-162-02` are new. `KI-162-02`: do not declare a function of a module by hand; export it and use `#pragma cx use`. Details and evidence: `release/known-issues-v0.5.162.md`.

## Limits of `#pragma cx safe`

- It is still off unless a file asks for it.
- With the pragma the compile takes longer: on Linux x86_64 a file with 800 small functions took 0.8 s instead of 0.05 s, and the time grows faster than the number of functions. `v0.5.158` to `v0.5.161` behave the same way.
- Some correct programs are still refused with `CXM-E293`: a variable that a call fills under a condition and that is read only when that call returned success, and an array with a type made by `typedef`. Until it is repaired, give the variable a value at its declaration.
- A very large file is refused as `too large or unbalanced for the flow check`.
