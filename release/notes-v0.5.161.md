# cx v0.5.161 Release Notes

- **Version**: `v0.5.161`
- **Pinned `cx-pkgs` commit**: `418220c9e9ff36ab5103cff44400d020cec7c282` (`std.lock.tsv`), unchanged from `v0.5.160`
- Release tag: `v0.5.161` -> `16093b882c84e4c42f9231fb1d8b7d3cd1c2b54e`
- Release assets (six targets): `cx.com` (6938064 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-30T14:51:55.0690000Z; run 52772621419, attempt 1
- Final SHA-256 checksums: `cx.com` `590de5876491d165436306d00b780a0dd48abfa370c20fe291d07dc6e3356d6c`; `SHA256SUMS.txt` `1ce084fbb4404458c6e75ea46f9f10d00e0a4f6c49cc1efeaacd42cb24dcb424`; `cx.com.prov.tsv` `6b23f29ab0d066276fb8bd3f938bc8e89625881930eb157af75f7b503a6644b8`

`v0.5.161` completes **module isolation, module aliases, C modules, and `.cx` `#include` refusal**, and fixes three known issues from `v0.5.160` (`KI-159-01`, `KI-160-01`, and `KI-160-02`). The `cx-pkgs` pin is intentionally unchanged in `v0.5.161`; the 9-file transition list for existing `std`/`pkgs` `#include` bindings is scheduled to be cleared in `v0.5.162`.

## Who needs to recompile

Recompile with `v0.5.161` a program that `v0.5.160` compiled if one of these applies:

- it uses two modules, and one exports an enumeration constant, a structure or union tag or a type name that the other also has but does not export (`KI-160-01`);
- it uses a module with an enumeration constant that is not exported, and a function of another module, of the program or of the C library has the same name (`KI-160-02`);
- it was built with `--check` for macOS and another process can end it by `SIGSEGV` or `SIGBUS` (`KI-159-01`).

Upgrading `cx` alone does not repair a program that is already built.

## Added

### Module isolation
- Unexported functions, `struct`/`union` tags, `typedef` names, and enumeration constants are isolated per module so two modules (or a module and the main file) may declare private names of the same spelling without colliding.
- Exported function symbol names in object files remain unchanged, and duplicate-name diagnostics report user source file and line numbers.

### Full module aliases (`#pragma cx use a as q`)
- Whole-module aliases (`#pragma cx use a as q`) are now supported with qualified access (`q::name`) for exported functions, types, enum constants, and macros.
- Unqualified names from `a` are hidden in a file that writes `#pragma cx use a as q` without also writing `#pragma cx use a`.

### C modules (`#pragma cx module` in `.c` files)
- C99 code and C headers can now live in `.c` modules marked with `#pragma cx module NAME` (before any `#include`, `#define`, or C code) and `#pragma cx export ...`, and be imported from `.cx` with `#pragma cx use`.
- Only exported names cross into `.cx`; private symbols, macros, and names from the `.c` file's `#include` headers do not leak into `.cx`.
- A `.c` file without `#pragma cx module NAME` is not a module candidate; if both `NAME.cx` and a module `NAME.c` exist in the same directory, the compiler refuses the ambiguous pair.

- `jmp_buf`, `setjmp` and `longjmp` can be used in a `.cx` file without a header, because no module can hold them.

### Compiler and `cx check` refuse `#include` in `.cx` files
- `.cx` files, and scripts whose first line starts with `#!` and has `-run`, must not contain `#include`; both the compiler and `cx check` refuse it with `CXM-include-in-cx`.
- Only the 9 listed `std`/`pkgs` transition files remain exempt until their `#include` directives are removed in `v0.5.162`.


## Migrating `#include` out of `.cx` files

Starting with `v0.5.161`, `.cx` files, and scripts whose first line starts with `#!` and has `-run`, must not contain `#include`. Both the compiler and `cx check` refuse it:

```text
cx: CXM-include-in-cx: FILE:LINE: #include is not allowed in a .cx file; use "#pragma cx use", or a C module for C code
```

The command-line option `-include` is refused as before (`unknown option or excess input: -include`). `.c` and `.h` files are unaffected and may continue to use `#include` as in C99.

### How to migrate

1. **Standard library or package code -> use `#pragma cx use`**
   - Remove `#include <...>` for standard or package APIs and import the corresponding cx module instead (or rely on the implicit prelude for basic types and calls).
   - Example: instead of `#include <time.h>` write `#pragma cx use sys.time` and call its functions, such as `sy_wall_s` or `sy_utc_fmt`. The names of the header itself, such as `gmtime`, do not come with it. This needs `cx-pkgs`; without it, put the code that calls `<time.h>` into a `.c` module.

2. **Program-local shared declarations -> turn the header into a `.cx` module**
   - Move shared functions, types, enum constants, and macros out of a `.h` file into a `.cx` module with `#pragma cx module NAME` and `#pragma cx export ...`, then import it with `#pragma cx use NAME`.

3. **C99 code or C headers that cannot be written in `.cx` -> wrap in a `.c` module**
   - Put the C99 code and its `#include` directives in a `.c` file (for example `low.c`).
   - Place `#pragma cx module low` before any `#include`, `#define`, or C code (only comments and blank lines may precede it), and list the public interface with `#pragma cx export ...`:

   ```c
   /* low.c */
   #pragma cx module low
   #pragma cx export low_compute

   #include <math.h>

   double low_compute(double x) {
       return sqrt(x);
   }
   ```

   - From `.cx`, import it with `#pragma cx use low` (or `#pragma cx use low as q` / `#pragma cx use low::low_compute as f`). Only exported names cross the boundary; private symbols, macros, and names from the `.c` file's `#include` headers do not leak into `.cx`. A macro cannot be exported from a `.c` module; the message then says that the module does not define it. For an integer constant, define an enumeration with a tag and export the enumeration: `enum limits { LOW_MAX = INT_MAX };` with `#pragma cx export enum limits`.
   - Do not keep both `low.cx` and a module `low.c` (with `#pragma cx module low`) in the same directory; the compiler refuses the ambiguous pair.

4. **Plain C programs -> keep the `.c` extension**
   - If a file is plain C99 rather than `.cx`, name it `.c` instead of `.cx`; `#include` continues to work unchanged.

## Behavioral changes

### Unlisted duplicate names across two modules (`CXM-two-modules`)

- When a program uses two modules that both declare an **unexported** enumeration constant, structure/union tag, or type name of the same spelling (including nested declarations inside a structure/union, variable/function declaration, or a later name on a `typedef` line), referencing that name now fails at compile time with `CXM-two-modules` instead of silently picking one of the two.
- **How to update**: add `#pragma cx export` for the name in the module you intend to use, or define the name in your own file. Note that aliasing the module alone (`#pragma cx use a as q`) is not enough: `q::R` is still refused if `R` is not exported.

### A constant that a module does not export, and a function of the same name (`KI-160-02`)

- A non-module source file that uses a module could read an enumeration constant that the module does not export. If another non-module source file of the same command defines an external (non-`static`) function of that name, the name now means the function: `return fb;` no longer gives the value of the constant, and `case fb:` is refused. A `static` function in another file does not trigger this, and inside a module that neither declares nor imports the function the constant is still used. In `v0.5.160` the constant was used, also where the function was meant.
- The same holds if your own file declares a function of that name before the use and no source file defines it: the name means the function, and the program is refused. In `v0.5.160` it got the constant.
- **How to update**: add `#pragma cx export` for the constant in the module, or define the constant in your own file under another name.

### Macro expansion in exported macros (limitation)

- The body of a macro that a module exports is expanded in the file that uses it, as in C. If the body uses a function, variable, type or constant of the module and the file has its own one of the same name, the macro takes the one of the file, without a message. Export that name too and write `#pragma cx use a as q`: then `q::M(1)` takes the one of the module.

## Fixed known issues

| ID | Summary | Fixed in |
|---|---|---|
| `KI-159-01` | macOS `--check` false `invalid-access`/`null-dereference`/`bus-error` report on external `SIGSEGV`/`SIGBUS` | `v0.5.161` (`2a0e721e`, `ddd0bd67`) |
| `KI-160-01` | Unexported enum constant, structure/union tag, or later `typedef` name overriding an exported name of the same spelling | `v0.5.161` (`f9e865e8`) |
| `KI-160-02` | Unexported enum constant shadowing the value of an exported, own, or C library function | `v0.5.161` (`98b6b4ea`) |

Details for all `v0.5.160` known issues are in `release/known-issues-v0.5.161.md`.

## Open known issues

- **KI-159-05**: Two C modules that include the same header of the program cannot pass, return or copy a structure or union of that header by value between them: the compiler refuses the program. Put the functions that share the type into one C module. Details and other ways round: `release/known-issues-v0.5.161.md`.
- KI-160-03: an enumeration constant that a module shows to its users can take the place of a function of the same name that another module shows or that the program defines. `p = name` or `run(name)` inside a function gets the value of the constant without a message; a call through that pointer can crash. Rename one of the two, or give the function of the other module an alias with `#pragma cx use b::name as other_name`. Details: `release/known-issues-v0.5.161.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.**
- **KI-161-01**: One declaration names several functions and starts with the `constructor` or `destructor` attribute, for example `__attribute__((constructor)) void f(void), g(void);`: only the first function runs, with no message. Declare each function in a declaration of its own. Details: `release/known-issues-v0.5.161.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-02**: On Windows, `isatty` of a C program always returns 0, also when the descriptor is a console. Use `sy_isatty` of `sys.io` in `.cx` code (from a `cx-pkgs` version with the repair) or `GetConsoleMode` in C code. Details: `release/known-issues-v0.5.161.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-03**: A function returns a pointer to an array, and one of its parameters declares an enumeration constant or a structure tag with a name that the array bound also uses: the bound takes the parameter name instead of the outer one, with no message. Rename the constant or tag in the parameter, or declare the array type first with `typedef`. Details: `release/known-issues-v0.5.161.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-04**: A program uses a module that gives it a function (for example `fb`) and defines its own `static` function `fb` below the first call: calls above the definition run the module function while calls below run the program's own function, with no message. Declare the function above its first use (`static int fb(void);`). Details: `release/known-issues-v0.5.161.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.**
- **KI-161-05**: A function prototype outside a function that takes an incomplete structure or union by value (defined below) is refused with `Tape parser stopped near`. Define the structure or union above the prototype. Details: `release/known-issues-v0.5.161.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- Programs that include `<math.h>` still take longer to compile than with `v0.5.158`, and can be larger.
- Windows on ARM64: `cx.exe` is an x86_64 program, and without `-b` it writes x86_64 programs, which Windows runs in emulation, several times slower. Write `-b win/arm64` for a native program. A later release will choose the native target by default.

C features that cx refuses at compile time, as `v0.5.160` did:

- an array index written in front of the array, such as `i[p]`; write `p[i]`
- `_Thread_local`
- the headers `<complex.h>`, `<tgmath.h>` and `<pthread.h>`
- `wprintf`
- at file scope, a variable and a function declared in one declaration, such as `int x, f(void);`; write two declarations
- KI-162-01: under `#pragma cx safe`, a `case` or `default` label inside a loop of its `switch` can hide a read of a local variable that was not written: there is no `CXM-E293`. A use after move or release (`CXM-E294`, `CXM-E296`) on such a path is missed too, so freed memory can be read. Give the variable a value at its declaration, and keep `case` and `default` labels out of loops. Details: `release/known-issues-v0.5.161.md`.
- KI-162-02: a `.cx` file can reach a function that a `.cx` module does not export by declaring it by hand, and a declaration with the wrong type gives a wrong result without a message. Export the function and use `#pragma cx use`; do not declare it by hand. Details: `release/known-issues-v0.5.161.md`.

## Deprecated option

`--via-tape` has no effect now, because Tape is the only back end. `v0.5.161` still accepts it. Please remove it from your scripts; a later release will refuse it.

## Platform status (auto-generated from run 52762663494)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| windows-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |

This run tested commit `df4506878c1e3d8e83a65e0fb59acd7899ee0e43`. The freeze commit of `v0.5.161` follows it and changes only documents: these notes, the list of known issues, `prd.md`, `plans/c-modules.md` and `AGENTS.md`.
