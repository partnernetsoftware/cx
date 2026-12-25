# cx v0.5.151 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.151`
- **Pinned `cx-pkgs` commit**: `b03ff8ee8830679db8a0e577d469fe4370a685d2`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

**Rebuild affected programs compiled with the default x86_64 backend from v0.5.100 through v0.5.150.** A store could silently overwrite adjacent memory. For example, after an operation on a `long` or `double`, `*++p = 'X'` through a `char *` could write eight bytes instead of one. The tested `--via-tape` builds from v0.5.116 through v0.5.150 and default ARM64 builds of v0.5.150 were not affected by this overwrite. Replacing the compiler alone does not repair existing binaries or data they have written.

## Fixed In

The following fixes are in v0.5.151 for the default x86_64 backend on Linux, Windows and macOS. All affected examples below could compile without a diagnostic in v0.5.150.

| Expression | What changed |
|---|---|
| `n++`, `n--` on a 32-bit `int`, `unsigned int` or enum | The old value now comes from the correct 32 bits, including after a write through `&n` or unsigned wraparound. Stale upper bits could keep `while (n--)` running past zero. |
| Prefix and postfix `++` / `--` on 64-bit unsigned variables | The result stays unsigned when the high bit is set. This fixes comparisons, division, remainder, right shifts and conversion to `double`. A `size_t` countdown using `--i < 3` now stops when `i` wraps. |
| `++s`, `--s` on a function-local `static double` | The operation adds or subtracts `1.0` rather than changing the integer representation by one. |
| `sizeof(++f)` for a `float f` | The result is 4, not 8. The operand is not evaluated. |
| `*++p`, `*--p` | Loads and stores use the pointed-to type, independent of the preceding statement. For `const char *s = "hello"`, `while (*++s)` now visits four characters. |
| Pointer steps and distances | A `float *` parameter advances by four bytes, not eight, including `p++` in a `for` loop. Prefix `++gp` and `--gp` on a file-scope pointer inside an expression move by one element, not one byte. `++p - a` counts elements, not bytes. |

## CI and tools

- Windows x86_64 timing checks now judge direct and indirect calls separately by CPU model and code layout. Unregistered models are measured but not graded. This changes the check, not the speed of calls.
- The separate experimental NN compiler now makes programs executable subject to the user's `umask`. Its checks report execution failures and use the reviewed switch-case digest.
- Nightly checks use writable scratch space for signal tests and install the ARM64 cross compiler for the Tape front-end check. macOS 26 logs the start of the syntax matrix. The eight-shard pre-push check separates two expensive builds and reports elapsed time without raising the time limit.

## Known issues

The `++` / `--` entries of the [v0.5.150 page](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.150) are fixed here. All other entries there still apply. The entries about pointer arithmetic on structure members and about `.text` data are documented here for the first time.

On the default x86_64 backend:

- **Pointers to array typedefs.** With `typedef int R3[3]; typedef R3 *PA;`, `(PA)v + 2` and `(R3 *)v + 2` advance 2 and 8 bytes instead of 24. With `struct S { R3 *p; };`, `s.p + 1` and `&s.p[1]` advance 4 bytes instead of 12. Use a local pointer (`R3 *q = s.p;` then `q + 1`) or `--via-tape`.
- **Statement expressions.** A name declared in `({ ... })` can still hide an outer variable after the closing brace. Give inner variables distinct names.
- **Flexible array initializers.** At file scope, values after the first can be lost. Allocate space and assign the elements at run time.
- **Floating-point array members.** Integer initializers for file-scope `float` or `double` array members can produce zeros. Assign at run time or use `--via-tape`.
- **Array typedef members.** With `typedef int V[];`, indexing a trailing `V` member can crash the generated program. Spell out the array dimensions or use `--via-tape`.
- **Variable-length arrays.** A bound can use a hidden enum constant instead of the local variable or parameter, leaving too little storage. Rename the variable.
- **Record returns.** A thread or signal handler can overwrite a returned record before the caller copies it. Use caller-owned output buffers.

Other affected configurations:

- **File-type tests.** Both default backends can replace calls to user functions named `S_ISREG`, `S_ISDIR`, `S_ISLNK`, `S_ISFIFO`, `S_ISSOCK`, `S_ISCHR` or `S_ISBLK` with built-in tests. Rename them.
- **Macro restoration.** In six x86_64 cases, `#pragma pop_macro` can leave a temporary definition active. Avoid reusing its name for a variable.
- **Windows bit-fields.** On Windows x86_64, `--via-tape` can use Linux packing. Use the default backend for Windows library interfaces.
- **Run-time-generated code.** On Linux x86_64, `--via-tape` calls to generated machine code can return wrong values. Use the default backend.
- On Linux x86_64 and ARM64 with `--via-tape`, `__attribute__((__section__(".text")))` on machine-code data is missed by the section check and passes wrong arguments silently; spell it `section(".text")` instead.
- On Linux ARM64 with the default backend, `section(".text")` data is placed in a non-executable segment and crashes natively; use `--via-tape`.
- **Floating-point callbacks.** Default ARM64 can mishandle `float` arguments in unprototyped calls or calls through a returned function pointer. Both Linux ARM64 examples worked with `--via-tape` under QEMU.
- **Parenthesized parameter names.** Names such as `double (intptr_t)` without a visible typedef can cause wrong arguments on default ARM64. Some two-`float` cases also fail on Windows x86_64. Remove the parentheses or rename the parameter.
- **Input read ahead is lost for the next program.** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input, as in `(./first_line; cat) < file`, misses up to 8192 bytes. No error is reported. Call `fclose(stdin)` before the program ends. Introduced in v0.5.148. See KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

On Linux x86_64 and ARM64, `--via-tape` can reject programs using both `dlopen` and `signal`, and programs that combine an object in `section(".text")` with a signal handler. On Linux x86_64, use the default backend in either case. On Linux ARM64 there is no workaround: the default backend does not support `dlopen` and places `.text` data in a non-executable segment.

Fixes for the `dlopen` and `signal` combination, `tmpfile`, Tape `rewind` and indexing beyond a union's declared trailing array are planned for v0.5.152.

### Windows x86_64: calling `write`, `read` or `lseek` through a function pointer can expose or overwrite memory

**Security impact.** With the default back end on Windows x86_64, a program that takes the address of `write`, `read` or `lseek` and calls it through the pointer gets a wrong third argument. cx gives no message when it compiles the program.

- `write` can write more bytes than asked. The extra bytes are memory of the process. They go to the file, pipe or other program that the descriptor is connected to, and can contain passwords, keys or other private data.
- `read` can store more bytes than asked and overwrite memory after the buffer.
- `lseek` can move to a wrong position, so that later reads and writes use the wrong part of the file.

**What to do.** Call the function by its name. When a pointer is needed, take the address of a small wrapper function of your own that calls `write`, `read` or `lseek` by name. When the pointer is a variable outside a function, declare the pointer `static`: without `static`, v0.5.140 to v0.5.154 have another error for such pointers (KI-154-OP4). `--via-tape` is not a way around: it refuses the address of `write`.

If a program built with an affected release already runs and uses such a pointer, rebuild it with this change. Find the files, pipes and logs that it wrote through the pointer, check who can read them, and replace passwords and keys that may have been written there.

**Releases.** `write`, `read` and `lseek` called through a function pointer are affected in v0.5.140 to v0.5.154 (not affected in v0.5.100 to v0.5.116 or v0.5.118 to v0.5.139; `open` with a mode is affected in v0.5.154 only). Calls by name are not affected in any of these releases. Other system functions with three or more arguments may have the same error; not all of them were tried.

**How it was checked.** All programs were compiled with `-b win/x86_64` and run in a Windows program loader on Linux. Nothing was run on Windows itself. v0.5.117 was not available and was not tried. Windows arm64 was not run.

**Status:** Fixed in v0.5.155. Recompile affected programs with v0.5.155; upgrading the compiler alone does not fix existing binaries.

## Release evidence

Pending: final candidate, signing and verification runs.

## Platform status

Pending: table generated from the release candidate's native jobs.
