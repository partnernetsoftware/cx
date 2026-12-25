# cx v0.5.153 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.153`
- **Pinned `cx-pkgs` commit**: `c39daf6b8ff7298e0282e5e1d79303b39115146d`
- Release tag: `v0.5.153` -> `8915344c61cf871cc4c512b64724ccd4f860e451`
- Release assets (six targets): `cx.com` (6028496 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-23T17:40:41.6820000Z; run 51392648880, attempt 1
- Final SHA-256 checksums: `cx.com` `37f55139aeb0b6793394c04564389c420928b3236fbf6bf1abb2d7a48b9d5513`; `SHA256SUMS.txt` `40d3c6989e81246aae3e2e9a1c14d2e528438395f24eee571f5ed7e1b1edc3e7`; `cx.com.prov.tsv` `54801b4cddafde0e0c24b9b968d4ff4daf8c5c98e1a05f9fa7befae181bab773`

**Rebuild programs that use the affected code below.** Most of these errors gave wrong results without a diagnostic. Replacing the compiler does not repair existing binaries or data they have written.

**On Windows ARM64 and macOS ARM64, rebuild every object file, library and DLL that the default backend compiled and that passes structures by value.** These calls now follow the platform's calling convention. Code from an older cx uses a different one, so the two must not be mixed.

**Source changes that can be needed.** An undeclared call to `ldexp` is now rejected by every backend. Include `<math.h>`. On Linux, a program that starts threads with `__builtin_cx_thread_start` can no longer use `dlopen` or `dlsym`. See "Changed behavior".

## Fixed In

These examples were wrong, rejected or did not finish compiling in v0.5.152. They are correct in v0.5.153 unless the table says otherwise. "Default" means building without `--via-tape`.

### Default x86_64 backend

| Area | What changed |
|---|---|
| Declared first, initialized later | `static int a[3]; static int a[3] = {1, 2, 3};` keeps its values. The same applies to structures, unions and function pointers at file scope, with or without `static`. Before, they stayed 0. |
| Designated indexes in local function pointer arrays | `int (*v[3])(int) = {[1] = &f};` compiles. Before, the compiler did not finish. |
| Anonymous union followed by another member | `struct { int k; union { int x; float f; }; int z; } v = {1, {2}, 3};` sets `v.x` to 2 and `v.z` to 3. |
| Union that begins with an anonymous structure | Inside a function, `union { struct { long lo, hi; }; double d; } x = {7, 8};` sets both values. |

### Default ARM64 backend

| Area | What changed |
|---|---|
| Structures passed by value on Windows and macOS | Arguments, results and `va_arg` follow the platform's convention. Before, structures of at most 16 bytes and structures of up to four equal floating-point members were passed or returned incorrectly at the boundary to system libraries: on macOS, `cabs` gave a wrong number, `conj` and `conjf` changed nothing, and `lldiv` crashed. |
| Variadic function pointers in local variables | A local pointer to a variadic function no longer uses the parameter types of an earlier pointer that had the same stack slot. Before, the call could pass wrong values or be rejected. |
| Calls through function pointers on macOS | With more than eight integer arguments, `char`, `short` and `int` arguments on the stack are read from the right place. `char` and `short` arguments are extended, as system libraries expect. |

### Default x86_64 and ARM64 backends

| Area | What changed |
|---|---|
| `static` after the type in a function | `const static char s[] = "abc";`, `int static n = 0;` and `struct S static v;` declare static variables. Before, x86_64 made the first two automatic, ARM64 rejected them, and both rejected the structure form. |
| Members or elements initialized twice | The last value replaces the whole earlier one, also for pointers set to 0 and for array elements that are partly overwritten. |
| Two members of a union | When an initializer names two members of one union, the parts of the second that have no value are 0. Before, they could keep bytes of the first. |
| Arrays of unions with anonymous members | Initializers of such arrays are accepted. |
| `setjmp` and `longjmp` in large programs | They are found regardless of the number of functions. Before, programs with about 445 functions on x86_64, or 450 on ARM64, could fail with an unresolved symbol. An out-of-bounds write in the compiler when it registered `sqrt` near the same limit is also fixed. |
| `strtol` and `strtoul` | A number out of range gives `LONG_MAX`, `LONG_MIN` or `ULONG_MAX` and sets `errno` to `ERANGE`. `"0x"` without a digit reads as 0 and leaves the end pointer after the `0`. A leading `\v` or `\f` is skipped, and an invalid base such as 37 sets `EINVAL`. |

### `errno` in programs with threads

| Target | What changed |
|---|---|
| Linux x86_64 and ARM64, default and `--via-tape` | In a program that starts threads with `__builtin_cx_thread_start`, each thread has its own `errno`. Before, a failed call in one thread changed the value in all others. |
| macOS, `--via-tape` | `errno` is the per-thread value of the system library. |
| Windows, `--via-tape` | `errno` is the per-thread value of the C runtime. A failed write through `<stdio.h>` reports the real error number instead of 1, and output that is too long reports 132 (`EOVERFLOW` on Windows) instead of 75. |

### `--via-tape`

| Area | What changed |
|---|---|
| Callbacks on Windows ARM64 | A function passed to a Windows API such as `CreateThread` receives its argument. Before, the program could end with access violation 0xC0000005. |
| Calls through DLL function pointers on Windows ARM64 | `double` and `float` arguments arrive correctly. |
| Structures passed by value to a DLL on Windows ARM64 | Structures passed or returned through pointers from `GetProcAddress`, and by callbacks from a DLL, follow the Windows convention. On native Windows ARM64, all 11 tested calls match the Microsoft compiler, with sizes of 3, 4, 8, 16 and 24 bytes. In v0.5.152, 10 of them gave a wrong value or crashed. |
| `strlen`, `getc`, `fgetc` and `getchar` as callbacks on ARM64 | Their addresses can be passed to system libraries on Windows and Linux. |
| `static` after the type in a function | Fixed as in the default backends. |
| `extern` after the type in a block | `int extern x;` refers to the external `x`. Before, it made a local variable. |

### `<math.h>`

These C99 names are new in every backend: `modf`, `modff`, `scalbn`, `scalbnf`, `scalbln`, `scalblnf`, `frexpf`, `logb`, `logbf`, `ilogb`, `ilogbf`, `FP_ILOGB0` and `FP_ILOGBNAN`.

### Libraries

- `sys.aio` is a new module for asynchronous input and output in one thread. It uses epoll on Linux and kqueue on macOS. On Windows it uses polling. The interface is not stable yet and can change.
- Directories can be opened, listed and examined relative to an open directory on all six targets (`sy_openat_dir`, `sy_statat`, `sy_dir_openat`).
- `sy_spawn_t.fdmap` passes descriptors above 2 to a child process. `sy_proc_times` gives the CPU time of the process and of the child processes it has waited for. `sy_tcp_connect_from` connects from a chosen local address.
- On Windows, the `sys` modules now support symbolic links, hard links, FIFOs, pipes from `sy_pipe2`, file modes, file times, long paths, and `SIGTERM` handlers in child processes. A FIFO on Windows works with one reader and one writer at a time; `O_RDWR` and `O_NONBLOCK` are not supported for it.

## Changed behavior

- **Undeclared calls to `ldexp`.** An undeclared call to `ldexp` is now rejected by every backend. Include `<math.h>`. Before, `--via-tape` and default ARM64 accepted the call on Linux.
- **Threads together with dynamic loading on Linux.** A program that uses `__builtin_cx_thread_start` together with `dlopen` or `dlsym` is rejected with `CXM-thread-host-loader`. A hosted image that uses it is rejected with `CXM-hosted-thread`, and so is `&errno` in a static initializer of a program that uses it. Threads started with `pthread_create` from `dlsym` are not rejected; see Known issues.
- **Address of `errno` in a static initializer.** For Windows and macOS on x86_64, the default backend now rejects `static int *p = &errno;` with `CXM-static-address`. Before, it accepted the line and `p` did not point to `errno`. Assign the address inside a function.

## CI and tools

- A new check builds programs with 420 to 515 functions to find errors at the limit of the compiler's function table.
- New checks test `errno` in threads on Linux and on native Windows, and structures passed by value to system libraries on native Windows ARM64 and macOS ARM64.
- The initializer check now covers two members of one union.
- The SHA-256 code generated into the compiler uses one portable loop. The separate x86_64 path for processors with SHA instructions is gone.

## Known issues

No error is reported for these problems unless the text says so. All of them are also present in v0.5.152. Unless an entry says otherwise, they were measured on Linux; Linux ARM64 was measured with an emulator.

### `printf`-family conversions, both backends

- **`%n`, `%ls`, `%lc` and `%a`.** With the default backend, `%n` stores nothing and the output stops there: `snprintf(b, 64, "ab%ncd", &n)` writes `ab` and returns 2. No error is reported. `%ls` writes only the first character, and `%lc` writes one raw byte for a character above 127. With `--via-tape`, these four conversions are rejected in a literal format; in a format built at run time or in a `v*` function, the output stops there and the result is -1. With the default backend for ARM64, `vsnprintf` and `vfprintf` also return -1 for all four. Instead of `%n`, take the return value of a separate call for the text before it; convert wide strings to `char` in your own code; for `%a`, call `snprintf` directly with the default backend. Measured on Linux, ARM64 with an emulator; treat macOS and Windows as affected. A fix is planned for v0.5.154.

### Default x86_64 backend

- **`extern` and block-scope function declarations.** A call can pass a wrong `double`, `float`, `_Bool` or `unsigned long` argument when the function is declared with `extern`, alone or in a comma list, or inside a block. The same applies to such declarations that use a function typedef. With `extern double f(double);`, `f(2.5)` and `f(3)` both pass a wrong value. For `_Bool`, 256 and 0.5 arrive as 0. For `unsigned long`, a `double` argument of 2^63 or more is converted wrongly. It also happens when `<math.h>` is included and the program declares the function again, as in `extern double sqrt(double);`. Declare the function at file scope without `extern`, one function per declaration, or use `--via-tape`. For `<math.h>` functions, include the header and remove your own declaration. Measured on Linux, and with an emulator for Windows. macOS x86_64 was not measured; treat it as affected. A fix is planned for v0.5.154.
- **Wide strings in larger objects (WIDE-AGG-01).** When `L"abc"` initializes a compound literal, as in `(wchar_t[]){L"abc"}`, a row of `wchar_t c[2][4]` or a structure member `wchar_t t[4]`, the address of the string is stored instead of its characters. Initialize a plain array with `wchar_t a[] = L"abc";` and copy it with `memcpy`, or use `--via-tape`.
- **Machine code called through a pointer.** On Linux, when a program calls machine code that it generated at run time or keeps in `section(".text")`, an integer argument that follows a `double` argument is lost. With `int (*f)(int, double, int)`, the third argument of `f(1, 20.5, 300)` does not arrive. For code in `section(".text")`, use `--via-tape`. For code generated at run time, place the floating-point parameters last; `--via-tape` has a separate error there, described below.
- **Variadic functions through pointers with `dlopen`.** On Linux, in a program that uses `dlopen` or `dlsym`, `double (*p)(int, ...) = f; p(1, 2.5, 3);` passes a wrong value to a variadic function of the same program. Call `f` directly, or use `--via-tape`.
- **Mixed arguments and floating-point callbacks on macOS.** A call through a `dlsym` pointer of type `double (*)(int, double, int, float)` can lose the last argument: the tested call gave 321 instead of 4321. A library function that called back a `double (*)(double)` function gave 1 instead of 7. For these scalar types, use `--via-tape`. Measured on native macOS. A fix is planned for v0.5.154.
- **Returned structures.** A structure-returning call made by another thread or from a signal handler can overwrite a structure that a call has just returned, before the caller copies it. Use output buffers owned by the caller. Not measured again for this release.

### Default ARM64 backend

- **Variadic functions through pointers (VAPTR-01).** The named arguments are not converted to their parameter types. With `int (*p)(_Bool, int, ...)`, `p(200, 1, 7)` passes 200 instead of 1, and a floating-point argument for a named `int` parameter arrives as an unrelated number. Cast the argument, as in `(int)2.5`, call the function directly, or use `--via-tape`. For `_Bool`, write `x != 0`.
- **`strtoul` used directly.** The result of `strtoul` is taken as signed. For values of 2^63 or more, `strtoul("18446744073709551615", 0, 10) / 3` is 0, and comparison, remainder, right shift and conversion to `double` are wrong too. Store the result in an `unsigned long` first, or use `--via-tape`.
- **`float` arguments without a prototype.** With `int f(int cb())`, `cb(x)` passes a wrong value when `x` is a `float` and the function expects a `double`. Declare the parameter type, as in `int cb(double)`, or use `--via-tape`.

### Default x86_64 and ARM64 backends

- **Unicode escapes in strings (UCN-01).** `"\U0001F600"` is stored as the text `U0001F600`. On ARM64, `"\u00e9"` is stored as `u00e9` too; on x86_64 the `\u` form is correct. Write the character itself in UTF-8, write its bytes, as in `"\xC3\xA9"`, or use `--via-tape`.
- **`_Generic`.** For many `long long` operands the `long` association is selected: function results, members, `*p` and arithmetic such as `x + 1`. A direct call of `strlen` selects `default`. On ARM64, file-scope `long long` variables select `long`, array operands and `const` variables select `default`, `1L` and `1LL` in constant expressions select `int`, and a function that returns `const char *` selects `char *`. In ordinary expressions, copy the value into a local variable of its own type that is not `const`, and use that variable as the operand. In an array bound, a `case` label or an enum value, write the intended integer constant instead of `_Generic`.
- **Parameter names in parentheses.** In a callback type such as `double (*f)(double (intptr_t), double)`, where `intptr_t` is only a parameter name because no typedef of that name is visible, arguments can be passed wrongly. On x86_64, `f(3, 4.0)` does not convert the `int` argument to `double`; arguments that already had the parameter type were correct in the tested calls. On ARM64, those were wrong too, as in `f(1.5, 2.0)`. Remove the parentheses or rename the parameter. `--via-tape` rejects the tested example.
- **Input read ahead is lost for the next program.** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input, as in `(./first_line; cat) < file`, misses up to 8192 bytes. `--via-tape` is affected too. Call `fclose(stdin)` before the program ends. Introduced in v0.5.148. See KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

### Default x86_64 backend and `--via-tape` on x86_64

- **`char` and `short` arguments to libraries built with Clang.** On Linux, a call through a `dlsym` pointer does not extend `char` and `short` arguments. A library built with Clang relies on that and can compute a wrong value. The tested library built with GCC was correct. Declare these parameters as `int` in the pointer type and convert the arguments, as in `f((char)x)`.
- **Structures passed by value to a DLL on Windows x86_64.** A call through a pointer from `GetProcAddress` can pass a structure argument wrongly, and a callback from the DLL can receive one wrongly. The result is a wrong value or a crash. In the tested calls, the default backend was wrong for structures of 4 and 8 bytes, such as `struct { float v[2]; }`, and correct for 3, 16 and 24 bytes. `--via-tape` was wrong for all of these sizes. Structures returned by value were correct in both. On x86_64 only, change the function pointer types: for a structure of 4 or 8 bytes, use an integer type of the same size and copy the bytes with `memcpy`; for 3 or 24 bytes, use a pointer to a copy of the structure. A callback that takes a structure of 8 bytes needs the same change. For structures of 16 bytes, use the default backend. Do not use this on Windows ARM64, where it gives wrong values and is not needed. Measured on native Windows x86_64.

### Programs with threads on Linux

- **Library functions used by several threads.** This applies to threads started with `pthread_create` from `dlsym` and to threads started with `__builtin_cx_thread_start`. `malloc`, `free` and `<stdio.h>` are not safe for use by more than one thread in either backend, and the program can crash. With `--via-tape`, `snprintf`, large local arrays and variable-length arrays can also give wrong values. Call these functions from one thread at a time. For large or variable-length arrays, use the default backend. Not measured on macOS and Windows.
- **Return from `main` while another thread runs.** With the default backend, the process does not end. On x86_64 this was measured for both ways to start a thread, and on ARM64 for `__builtin_cx_thread_start`. Wait for the threads to end before `main` returns. `--via-tape` was correct in the tested programs. Not measured on macOS and Windows.

### `--via-tape`

- **`longjmp` out of functions with large local arrays.** Repeated jumps can stop the program with the message "arena limit exceeded", also without threads. In the tested program, each jump left a function with an array of 40000 bytes. Use the default backend.
- **Library calls and callbacks on macOS ARM64.** Calls through pointers from `dlsym` can return wrong values, and a library function that calls back into the program can crash it. This was seen with `double`, `long` and mixed arguments. For these scalar types, use the default backend. Measured on native macOS. A fix is planned for v0.5.154.
- **Unions of `float` or `double` passed to libraries on ARM64.** On Linux, a union such as `union { float a; float b; }` passed by value through a `dlsym` pointer is passed wrongly, and arguments after it can be wrong too. Windows ARM64 uses the same code but was not measured. Pass a pointer to the union instead.
- **Code generated at run time.** On Linux x86_64 and ARM64, calls to machine code in memory from `mmap` get wrong arguments. Use the default backend, and on x86_64 also follow the entry about machine code above. Machine code in `section(".text")` is correct.
- **Bit-fields on Windows.** Structures can be laid out with the Linux rules for bit-fields, on x86_64 and ARM64. `struct { char a : 4; int b : 4; }` does not have the 8 bytes that Windows gives it. Use the default backend for Windows library interfaces.
- **`_Generic`.** A function that returns `const char *` selects `char *`. Copy the result into a `const char *` variable first. A direct call of `strlen` as the operand is rejected, and so is `_Generic` in an enum value, a `case` label or a file-scope array size.

### Programs that are still rejected

- `strtoll`, `strtoull`, `atoll` and `tmpfile` are **not included in this release**: no backend has built-in support for them. They are planned for v0.5.154. `long long` has 64 bits like `long`, so `strtol`, `strtoul` and `atol` can be used instead. For `tmpfile`, open a file of your own with `fopen` and delete it after use.
- Built-in support for `strtof` with `--via-tape` is **not included in this release** and is planned for v0.5.154. Use `(float)strtod(...)`, or the default backend. `strtold` has built-in support only in the default backend for Linux x86_64 and macOS x86_64. It is rejected with `--via-tape`, on Windows and on ARM64.
- `freopen` and some `<math.h>` functions, such as `roundf` and `asinh`, have no built-in support in any backend.
- A program that declares `modf` or another `<math.h>` function itself instead of including the header is rejected with an unresolved symbol. `ldexp` declared this way works only with `--via-tape`. Include `<math.h>`.
- `int extern x;` inside a block is rejected by the default x86_64 backend. Write `extern int x;`.
- With `--via-tape`, `extern int errno;` next to `#include <errno.h>` is rejected. Remove the declaration.
- With the default backend for ARM64, calls with more than eight arguments through an element of a function pointer array are rejected. Copy the element into a pointer variable first, or use `--via-tape`.
- With the default backend for x86_64, `static double (*const tab[])(double) = {f};` is rejected. Use `--via-tape`.
- With the default backend for Windows x86_64, casting the result of `GetProcAddress` to some function pointer types is rejected with `CXM-fnptr-cast`, as in `double (*q)(double) = (double (*)(double))GetProcAddress(l, "f");`. Leave out the cast, or use `--via-tape`.
- With the default backend for Linux ARM64, programs that use `dlopen` are rejected. Use `--via-tape`.
- With the default backend for macOS x86_64, the SQLite source was rejected in v0.5.152 and was not tested again. Use `--via-tape`.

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

- APE push run 51379424051 and dispatch run 51390697575 produced identical unsigned `cx.com` files (SHA-256 `a02fe6d816e8ef7ed4f257797cda824c26bcb0ce7b31d0a0294f402e5e065a97`). The dispatch skipped platform probes. Nightly run 51379423881 passed all 48 jobs.
- Run 51392648880 signed the file in attempt 1. Authenticode verification and the Microsoft Defender scan passed. The signed file compiled and ran a small program on each of the six targets. The macOS ARM64 job got no runner in attempt 1 and passed in attempt 2, which sealed the original signed file without re-signing it.

## Platform status

Behaviour run 51379423767 tested compilers built from the frozen source, not the signed download. The table shows the seven native jobs that ran. Attempt 3 ran `macos-x86_64` after neither of the first two attempts obtained a runner for it. The other six results are from attempt 1 on the same commit. `macos-arm64` ran on a self-hosted M4 Pro; the separate `mac-m4pro` job was skipped.

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
