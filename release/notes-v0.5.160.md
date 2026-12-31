# cx v0.5.160 Release Notes

- **Version**: `v0.5.160`
- **Pinned `cx-pkgs` commit**: `418220c9e9ff36ab5103cff44400d020cec7c282` (`std.lock.tsv`), the same as in `v0.5.159`
- Release tag: `v0.5.160` -> `aed814bad045e5e5d1160644ceea62a6a81b00a1`
- Release assets (six targets): `cx.com` (6592512 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-30T04:16:15.4590000Z; run 52677311671, attempt 1
- Final SHA-256 checksums: `cx.com` `da3b6e3a8cc0361eb7a6cb1db3a76af97a3e4d3891b792013f1da35fceb2a10c`; `SHA256SUMS.txt` `db8a1af7979522204d07a6cac633a9cbf05cd590f55016afbfe4c806d53ad50a`; `cx.com.prov.tsv` `9f57ec9778f888b5427f753dca161cf73023c7474881257e7c8a062bcf3c0b73`

`v0.5.160` fixes three faults of `v0.5.159` that could lose data or give wrong values without a message (KI-159-02, KI-159-03 and KI-159-04), and extends the export lists of modules. The module changes do not affect programs that do not use modules.

## Who needs to recompile

Recompile with `v0.5.160` a program that `v0.5.159` compiled if one of these applies:

- it runs on Windows and starts child processes after `dup2` on descriptor 0 or 1;
- it creates its own threads or coroutines, and they use large local arrays or arrays of variable length;
- it imports individual functions (`#pragma cx use a::add`) from modules that define functions with the same names, or imports a function under an alias (`#pragma cx use a::add as g`).

Upgrading `cx` alone does not repair a program that is already built.

## Added

### Export lists name types, enum constants and macros (`2b4a72c8`)

- `#pragma cx export` now accepts **types** (`struct`, `typedef`, `enum`), **enum constants**, and **macros** in addition to functions.
- Global variables remain non-exportable.
- A listed enum constant takes precedence over an unlisted macro of the same name in another module. For a listed function, this applies only when the module of the macro has an export list too, and the file imports the function directly under its original name.
- Modules **without** an export list continue to expose all of their macros as before; modules **with** an export list distinguish listed exports from unlisted private macros (see "Behavioral changes").
- Compatibility note: older compilers (`v0.5.158` / `v0.5.159`) refuse `#pragma cx export` lists that name types, enum constants, or macros.

## Behavioral changes

### Unlisted macros of a module with an export list

The following behavior applies **only to modules that have an export list** (modules without an export list keep all macros visible):

- **In a file that uses a module with an export list, an unlisted macro does not by itself make `#ifdef` or `defined` true, or `#ifndef` false.** If no other definition of `SIZE` is visible, `#ifndef SIZE` / `#define SIZE 1` now gives the file its own `SIZE`; before, it silently got the one of the module. **An existing program that asked for such a macro can now take the other branch.** If no other definition is visible, `#ifndef SIZE` followed by `#error` now rejects a program that compiled before because the module supplied an unlisted `SIZE`. If the macro meets the export rules, add it to the module's export list.
- A macro given with `-D`, or one of a module without an export list, now comes before a macro of the same name that another module does not list. Before, the later definition was taken.
- If an unlisted macro is still visible and no other definition of the name takes precedence, it still expands in expressions, including `#if NAME`. A listed function or enum constant can take precedence over it.
- `#pragma push_macro` and `#pragma pop_macro` give such a macro back as it was: it does not become a macro of the file.

### C files and aliases of module functions

- A `.c` file can still call a module function by its alias, if the alias is unambiguous and no function of the program or of the library has that name. If the program does not define that name but the target library does, the `.c` file now calls the library function. For example, with `#pragma cx use lm::mylen as strlen`, the `.cx` file still calls `mylen`, but a `.c` file that declares and calls `strlen` now calls the library function; in `v0.5.159` it called `mylen`.

### Large local arrays on a stack that the program provides

- On a thread or coroutine that the program creates itself, large local arrays are now on the stack itself when the runtime does not know that stack; allow enough space for them. See KI-159-03 below. On a stack that is named with `__builtin_cx_altstack`, a program that needs more than the named range stops with `stack limit exceeded`.

## Fixed known issues

- **KI-159-02 (Windows: `dup2` and child processes)**: On Windows x86_64 and ARM64, after `dup2` put a file on descriptor 0 or 1, a child process that the program then started could fail to use it: its output did not reach the file, or it could not read its input. This is fixed. The workaround, a call of `_set_app_type(1)` at the start of `main`, is no longer needed.
- **KI-159-03 (large local arrays on threads or coroutines that the program creates itself)**: Two threads made by `CreateThread`, `pthread_create` or the program's own `clone` code, or two coroutines of one thread, could get wrong values without a message when both used large local arrays (about 4096 bytes and more) or arrays of variable length. On Linux such a program could also stop with the message `cx: missing execution context` or, if it is linked dynamically, `cx: large locals of another stack are in use`. This is fixed on all six targets. When the runtime does not know the stack of the thread or coroutine, such arrays are now on that stack, as with the default back end of `v0.5.158`. **The stack must be large enough for them**; one that is too small ends the program at its guard page, if it has one. Threads that cx starts are not affected.
- **KI-159-04 (imports of individual functions)**: If two modules both defined `add` and `sub`, importing `a::add` and `b::sub` could call the functions of the wrong module, even without `as`. Separately, `#pragma cx use a::add as g` could also rename unrelated uses of `add`, such as a local variable or a structure field. A program could give wrong values without a message. Both cases are fixed. The alias does not rename the original function or unrelated identifiers.

## Open known issues

- **KI-159-01**: On macOS, a program run with `--check` that is ended by a `SIGSEGV` or `SIGBUS` which another process sent can be reported as `invalid-access`, `null-dereference` or `bus-error`, although it made no invalid access. On ARM64 it can then exit with status 120 instead of ending by the signal. Programs that run without `--check` are not affected. **Fixed in v0.5.161: upgrade `cx` and compile the program again.**
- **KI-159-05**: When a module and the file that uses it, or two modules, include the same header of the program (not one of the C library), a structure or union from that header cannot be passed, returned or copied by value between them: the compiler refuses the program. Pass a pointer instead.
- KI-160-01: when two modules have an enumeration constant, a structure tag or a type name of the same spelling, and the one that is not exported is declared inside a structure or union, in the declaration of a variable or function, or as a later name of a `typedef` line, a program can get the wrong one of the two without a message. Rename the name that is not exported. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.161: upgrade `cx` and compile the program again.**
- KI-160-02: an enumeration constant that a module does not export can take the place of a function of the same name in a program that uses the module. The function can belong to another module, to the program itself or to the C library. `p = name` or `run(name)` inside a function gets the value of the constant without a message; a call through that pointer can crash. If the constant is 0, code that checks for a null pointer may skip the callback. A direct call is refused. Rename the constant. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.161: upgrade `cx` and compile the program again.**
- KI-160-03: an enumeration constant that a module shows to its users can take the place of a function of the same name that another module shows or that the program defines. `p = name` or `run(name)` inside a function gets the value of the constant without a message; a call through that pointer can crash. Rename one of the two, or give the function of the other module an alias with `#pragma cx use b::name as other_name`. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.**
- **KI-161-01**: One declaration names several functions and starts with the `constructor` or `destructor` attribute, for example `__attribute__((constructor)) void f(void), g(void);`: only the first function runs, with no message. Declare each function in a declaration of its own. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-02**: On Windows, `isatty` of a C program always returns 0, also when the descriptor is a console. Use `sy_isatty` of `sys.io` in `.cx` code (from a `cx-pkgs` version with the repair) or `GetConsoleMode` in C code. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-03**: A function returns a pointer to an array, and one of its parameters declares an enumeration constant or a structure tag with a name that the array bound also uses: the bound takes the parameter name instead of the outer one, with no message. Rename the constant or tag in the parameter, or declare the array type first with `typedef`. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-04**: A program uses a module that gives it a function (for example `fb`) and defines its own `static` function `fb` below the first call: calls above the definition run the module function while calls below run the program's own function, with no message. Declare the function above its first use (`static int fb(void);`). Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.**
- **KI-161-05**: A function prototype outside a function that takes an incomplete structure or union by value (defined below) is refused with `Tape parser stopped near`. Define the structure or union above the prototype. Details: `release/known-issues-v0.5.160.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- Programs that include `<math.h>` still take longer to compile than with `v0.5.158`, and can be larger. The notes of `v0.5.159` planned an improvement for `v0.5.160`; it is not in this release.

C features that cx v0.5.160 refuses at compile time, as v0.5.159 did:

- an array index written in front of the array, such as `i[p]`; write `p[i]`
- `_Thread_local`
- the headers `<complex.h>`, `<tgmath.h>` and `<pthread.h>`
- `wprintf`
- KI-162-01: under `#pragma cx safe`, a `case` or `default` label inside a loop of its `switch` can hide a read of a local variable that was not written: there is no `CXM-E293`. A use after move or release (`CXM-E294`, `CXM-E296`) on such a path is missed too, so freed memory can be read. Give the variable a value at its declaration, and keep `case` and `default` labels out of loops. Details: `release/known-issues-v0.5.160.md`.
- KI-162-02: a `.cx` file can reach a function that a `.cx` module does not export by declaring it by hand, and a declaration with the wrong type gives a wrong result without a message. Export the function and use `#pragma cx use`; do not declare it by hand. Details: `release/known-issues-v0.5.160.md`.

The limits listed under "Behavioral changes" in the notes of `v0.5.159` still apply.

## Deprecated option

`--via-tape` has no effect, because Tape is the only back end. v0.5.160 still accepts it. Please remove it from your scripts; a later release will refuse it.

## Platform status (auto-generated from run 52663740943)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |

This run tested commit `bb2851f5b5647bf87070feacdb204864f939e2f3`. The freeze commit of `v0.5.160` follows it and adds only these notes and the list of known issues.
