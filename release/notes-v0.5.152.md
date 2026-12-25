# cx v0.5.152 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.152`
- **Pinned `cx-pkgs` commit**: `b03ff8ee8830679db8a0e577d469fe4370a685d2`
- Release tag: `v0.5.152` -> `f4f406599259561c892203dbb64ae1e71274b04c`
- Release assets (six targets): `cx.com` (5965120 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-23T09:11:36.2530000Z; run 51293806026, attempt 1
- Final SHA-256 checksums: `cx.com` `175544aa9e00b0bf7b8dcac825604667c72553dc1bf6c6bcd842a58d241627e9`; `SHA256SUMS.txt` `6065bb1e1b5f9da30b10cf9f3dadc9d30c77beb4c4eab632a0a3c23b29942992`; `cx.com.prov.tsv` `b63d7071779856eb5a1480a2f7e5f64feb416f2f025935b24612114d11c50538`

**Rebuild programs that use the affected code below.** Most of these errors gave wrong results without a diagnostic, and several could overwrite adjacent memory. Replacing the compiler does not repair existing binaries or data they have written.

## Fixed In

These examples were wrong, rejected or did not finish compiling in v0.5.151. They are correct in v0.5.152 unless the table says otherwise.

### Default x86_64 backend

| Area | What changed |
|---|---|
| Array initializers in functions | Each braced row starts a new row: `int a[2][2] = {{1}, {5}};` sets `a[1][0]` to 5. Unsized `float a[][2]` and `double a[][2]` get their values, and `int a[][2] = {1, 2, 5, 6};` no longer makes the compiler run without end. |
| Static and file-scope array initializers | Short rows, row designators such as `{[1] = {5, 6}}`, ranges in `float` members and designated rows of pointer arrays set the right elements. |
| Strings in initializers | `char s[8] = {"abc"};`, `char t[2][4] = {{"ab"}, {"cd"}};` and structure members such as `char name[2][8]` hold the text. Wide strings are still affected; see Known issues. |
| `static int a[][2] = {...};` in a function | The array is static. It keeps its changes between calls, and pointers to it stay valid. |
| Constants in static initializers | Integers written for `float`, `double` and `long double` array members are converted. `static int a = (2.5);` gives 2, not 0. |
| Structures and unions in a `for` header | `for (struct V v = k; v.x < 3; v.x++)` gets its initial value and enough storage. Before, writes to `v` could overwrite other local variables. |
| `sizeof` on a `float` parameter | The result is 4, not 8. `memcpy(&p->v, &x, sizeof x)` no longer overwrites the next four bytes. |
| Calls through function pointers | Arguments are converted to the parameter types for structure members that return `void` and for the named parameters of variadic functions. On Windows, named `float` parameters of variadic functions also arrive correctly. |
| Compound assignment through a stepped pointer | `*++p += 1.5` on a `long *` adds the value, results of unsigned elements stay unsigned, and `*++q += 1` on an `int **` moves by one `int`. |
| Compound assignment to `_Bool` | With `_Bool v = 1;`, `v += 4294967295u` gives 0. |
| Array typedefs | Pointers to array typedefs step by the whole array, also as structure members (`R3 *p`). Members of an array typedef, including `typedef int V[];` at the end of a structure, can be indexed. Array typedefs of structures are accepted. |
| Several names in one declaration | At file scope, a scalar after an array keeps its type and value: `double a[1], b;`, `unsigned char a[4], b;` and `double e[1], d = 2.5;`. Before, the first two gave wrong values and the last was rejected. |
| Names and scopes | A name declared in `({ ... })` ends at the closing brace. A variable-length array bound uses the local variable or parameter that hides an enum constant. The tested `#pragma pop_macro` case no longer leaves its temporary definition active. |

At file scope, values for a flexible array member that do not fit in the object, as in `static struct { int n; int p[]; } s = {2, {7, 8}};`, are now rejected instead of lost. Allocate the space and assign the elements at run time.

### `errno`, file-type names and default ARM64

| Backend | What changed |
|---|---|
| Default, Linux x86_64 and ARM64 | `errno` is an `int`. `sizeof errno` is 4, and comparisons with a negative `errno` are correct. |
| Default x86_64 and ARM64 | Functions of your own named `S_ISREG`, `S_ISDIR`, `S_ISLNK`, `S_ISFIFO`, `S_ISSOCK`, `S_ISCHR` or `S_ISBLK` are called. Before, a built-in test replaced them. |
| Default ARM64 | Constant data in `section(".text")` is placed in executable memory. Structure member names of 32 or more characters are accepted. |
| Default ARM64 and `--via-tape` | A last union member declared with one element, such as `int a[1]`, can be indexed further when the storage is there. |

### `--via-tape`

| Area | What changed |
|---|---|
| 32-bit bit-fields | A 32-bit field declared `unsigned long` or `unsigned long long` is used as an `unsigned int`: `sizeof(-s.m)` is 4. |
| Variadic functions through pointers | On macOS x86_64, and on Linux in programs that use `dlopen`, `dlsym` or `section(".text")`, integer arguments arrive correctly. |
| SQLite on macOS x86_64 | Tables can be created, and file locks are applied to the database file. In v0.5.148 through v0.5.151 the locks went to the wrong file descriptor, so two writers were not kept apart. |
| Linux programs with `signal` | `signal` can be combined with `dlopen` or with an object in `section(".text")`. |
| `__section__(".text")` | It is recognized like `section(".text")`. Calls to machine code in such an object get the right arguments. |
| Library names | `rewind` is available. `sizeof errno` and `errno++` are accepted. |

## CI and tools

- A new check compares 2880 array initializers with GCC: ten element types, one to three dimensions, twelve kinds of storage and eight forms.
- A new pre-push check verifies the release notes and the title of a release commit before they are pushed.
- The history audit on the main branch, which failed for v0.5.151, reads enough history and accepts release merges.
- The behavior of Tape v1 is now described in `spec/tape-v1.md`, including its limits and known gaps.
- Default x86_64 functions store `int` and `unsigned int` parameters with one instruction less for each. A recursive Fibonacci test executes 4.4% fewer instructions; run time was not measured.

## Known issues

No error is reported for these problems unless the text says so. All of them are also present in v0.5.151. "Default" means building without `--via-tape`.

### Default x86_64 backend

- **Declared first, initialized later.** At file scope, an array, a structure, a union or a function pointer that is first declared without a value and then defined with one keeps the value 0, as in `static int a[3]; static int a[3] = {1, 2, 3};`. This is also true without `static`. Remove the first declaration, or use `--via-tape` from v0.5.116 on. Numbers and plain data pointers are not affected. Neither is a first declaration with `extern`, but the compiler can reject a use of the variable between that declaration and its definition. Measured on Linux, Windows and macOS.
- **Wide strings in larger objects (WIDE-AGG-01).** When `L"abc"` initializes a compound literal, as in `(wchar_t[]){L"abc"}`, a row of `wchar_t c[2][4]` or a structure member `wchar_t t[4]`, the address of the string is stored instead of its characters. Initialize a plain array with `wchar_t a[] = L"abc";` and copy it with `memcpy`, or use `--via-tape`. Measured on Linux, Windows and macOS.
- **Machine code called through a pointer.** On Linux, when a program calls machine code that it generated at run time or keeps in `section(".text")`, an integer argument that follows a `double` argument is lost. With `int (*f)(int, double, int)`, the third argument of `f(1, 20.5, 300)` does not arrive. Variadic and ordinary pointer types are both affected. The tested calls with only integers, only `double` values, or all integers first were correct. For code in `section(".text")`, use `--via-tape`. For code generated at run time, place the floating-point parameters last; `--via-tape` has a separate error there, described below. This also limits the advice in the v0.5.151 notes to use the default backend for such calls.
- **Variadic functions through pointers with `dlopen`.** On Linux, in a program that uses `dlopen` or `dlsym`, `double (*p)(int, ...) = f; p(1, 2.5, 3);` passes a wrong `double` to a variadic function of the same program. Call `f` directly, or use `--via-tape`. Variadic functions found with `dlsym`, such as `sprintf`, were correct.
- **Returned structures.** A structure-returning call made by another thread or from a signal handler can overwrite a structure that a call has just returned, before the caller copies it. Use output buffers owned by the caller.
- **Address of `errno` in a static initializer.** On Windows and macOS, `static int *p = &errno;` is accepted, but `p` does not point to `errno`, so `*p` does not give the error code. Assign the address at run time, as in `p = &errno;` inside a function, or read `errno` directly. `--via-tape` rejects the initializer. Checked with emulators for Windows and macOS, not on native systems.
- **`static` after the type in a function.** Inside a function, `static` written after a type or qualifier, as in `const static char s[] = "abc";` or `int static n = 0;`, gives an automatic variable instead of a static one, so its value is not kept between calls. `--via-tape` has the same error. Write `static` first: `static const char s[] = "abc";`, `static int n = 0;`.
- **Designated indexes in local function pointer arrays.** Compiling a local array of function pointers with a designated index, as in `int (*v[1])(int) = {[0] = &f2};`, does not finish. List the elements in order without indexes, or use `--via-tape`.
- **Members or elements initialized twice.** When a structure member is named twice in one initializer, a pointer member is first given an address and then 0, or an array element is partly overwritten by a later value, members or pointers that the last value does not write can keep the earlier value. Give each member and element only one value. On Linux x86_64, `--via-tape` gives the correct result.
- **Anonymous union followed by another member.** When a structure has an anonymous union before another member, an initializer that lists the values in order gives wrong values, as in `struct { int k; union { int x; float f; }; int z; } v = {1, {2}, 3};`. Here `v.z` is 0 and `v.x` is not 2, with or without the inner braces, for automatic, static and file-scope objects. Name the members, as in `{.k = 1, .x = 2, .z = 3}`, or use `--via-tape`. Measured on Linux.
- **Two members of a union.** When an initializer names two members of the same anonymous union, or, in a static or file-scope object, of a union that is a named structure member, parts of the second that are not given a value can keep bytes of the first instead of being 0, as in `static struct { int k; union { struct { int a, b; } p; int q; } u; } v = {.u = {.q = 7}, .u.p.b = 5};`, where `v.u.p.a` is 7. Initialize only one member of each union, or use `--via-tape`. Measured on Linux.

### Default ARM64 backend

- **Variadic functions through pointers (VAPTR-01).** The named arguments are not converted to their parameter types. With `int (*p)(_Bool, int, ...)`, `p(200, 1, 7)` passes 200 instead of 1, and a floating-point argument for a named `int` parameter arrives as an unrelated number. Cast the argument, as in `(int)2.5`, call the function directly, or use `--via-tape`. For `_Bool`, write `x != 0`.
- **`strtoul` used directly.** The result of `strtoul` is taken as signed. For values of 2^63 or more, division, remainder, right shift, comparison and conversion to `double` are wrong: `strtoul("18446744073709551615", 0, 10) / 3` is 0. Store the result in an `unsigned long` first, or use `--via-tape`.
- **`float` arguments without a prototype.** With `int f(int cb())`, `cb(x)` passes a wrong value when `x` is a `float` and the function expects a `double`. Declare the parameter type, as in `int cb(double)`, or use `--via-tape`.
- **Static arrays of structures initialized twice.** In a `static` array of structures, when a pointer member is first given an address and then 0, or an element is partly overwritten by a later value, the earlier value can remain. Give each member and element only one value, or use `--via-tape`. Measured on Linux ARM64 with an emulator.
- **Two members of a union.** When an initializer names two members of a union that is an array element or a named structure member, parts of the second that are not given a value can keep bytes of the first instead of being 0, as in `union { struct { int a, b; } p; int q; } v[1] = {[0] = {.q = 7}, [0].p.b = 5};`, where `v[0].p.a` is 7. Initialize only one member of each union, or use `--via-tape`. Measured on Linux ARM64 with an emulator.

### Default x86_64 and ARM64 backends

- **Unicode escapes in strings (UCN-01).** `"\U0001F600"` is stored as the text `U0001F600`. On ARM64, `"\u00e9"` is stored as `u00e9` too; on x86_64 the `\u` form is correct. Write the character itself in UTF-8, write its bytes, as in `"\xC3\xA9"`, or use `--via-tape`.
- **`_Generic`.** For many `long long` operands the `long` association is selected, and `unsigned long` for `unsigned long long`: function results, members, array elements, `*p` and arithmetic such as `x + 1`. A direct call of `strlen` selects `default`. On ARM64, file-scope `long long` variables select `long`, array operands and `const` variables select `default`, and in constant expressions `1L` and `1LL` select `int`. Also on ARM64, `1 ? p : 0` selects `default`, and a function that returns `const char *` selects `char *`. In ordinary expressions, copy the value into a local variable of its own type that is not `const`, and use that variable as the operand. In an array bound, a `case` label or an enum value, write the intended integer constant instead of `_Generic`.
- **`strtol` and `strtoul` out of range.** A number that is too large gives a wrong value instead of `LONG_MAX`, `LONG_MIN` or `ULONG_MAX`, and `errno` is not set to `ERANGE`. Numbers in range are converted correctly. For `"0x"` with no digit after it, the end pointer is at the start of the text instead of after the `0`. A leading `\v` or `\f` is not skipped, and an invalid base such as 37 does not set `EINVAL`. Use `--via-tape` if the input can contain any of these.
- **Parameter names in parentheses.** In a callback type such as `double (*f)(double (intptr_t), double)`, where `intptr_t` is only a parameter name because no typedef of that name is visible, arguments can be passed wrongly. In v0.5.151 this was described for ARM64 and Windows; Linux x86_64 is affected as well. Remove the parentheses or rename the parameter. `--via-tape` rejects the tested example.
- **Input read ahead is lost for the next program.** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input, as in `(./first_line; cat) < file`, misses up to 8192 bytes. `--via-tape` is affected too. Call `fclose(stdin)` before the program ends. Introduced in v0.5.148. See KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

### `--via-tape`

- **`extern` after the type in a block.** Inside a block, `int extern x;` is treated as a local variable instead of a reference to the external `x`. Write `extern int x;`.
- **Code generated at run time.** On Linux x86_64 and ARM64, calls to machine code in memory from `mmap` get wrong arguments. Use the default backend, and on x86_64 also follow the entry about machine code above. Machine code in `section(".text")` is correct.
- **Bit-fields on Windows x86_64.** Structures can be laid out with the Linux rules for bit-fields. Use the default backend for Windows library interfaces.
- **`_Generic`.** A function that returns `const char *` selects `char *`. Copy the result into a `const char *` variable first. In an enum value, a `case` label or a file-scope array size, `_Generic` is rejected; write the intended integer constant instead.

### Programs that are still rejected

- `strtoll`, `strtoull`, `atoll` and `tmpfile` are not available in any backend. `tmpfile` had been announced for v0.5.152 and is not in this release. `long long` has 64 bits like `long`, so `strtol` and `strtoul` can be used within the limits above. For `tmpfile`, open a file of your own with `fopen` and delete it after use.
- With `--via-tape`, `extern int errno;` next to `#include <errno.h>` is rejected. Remove the declaration.
- With the default backend for Linux ARM64, programs that use `dlopen` are rejected. Use `--via-tape`.
- With the default backend for macOS x86_64, the SQLite source is rejected. Use `--via-tape`.

Declarations and calls listed as rejected on the [v0.5.150 page](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.150) were not all tested again for this release.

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

- Release candidate `f4f40659`: [CX APE Matrix & Release 51290272966](https://github.com/partnernetsoftware/cx/actions/runs/51290272966), [native tests 51290273004](https://github.com/partnernetsoftware/cx/actions/runs/51290273004), [instruction counts 51290272977](https://github.com/partnernetsoftware/cx/actions/runs/51290272977), [bootstrap 51290272890](https://github.com/partnernetsoftware/cx/actions/runs/51290272890) and [Old Windows 51290272913](https://github.com/partnernetsoftware/cx/actions/runs/51290272913).
- [Dispatched CX APE Matrix & Release 51290277358](https://github.com/partnernetsoftware/cx/actions/runs/51290277358) included `tape-selfhost` and `tape-bench`. Both builds produced the same unsigned `cx.com` (SHA-256 `5471cb0fb1567228a43f230f02b666b37282c449182189fea82822771df42290`).
- [Signing and verification 51293806026](https://github.com/partnernetsoftware/cx/actions/runs/51293806026).

## Platform status (auto-generated from run 51290273004)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| macos-26-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
