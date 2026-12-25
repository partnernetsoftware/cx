# cx v0.5.154 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

**Measured scope:** The default Linux ARM64 backend emitted a real system call for `unlink` in local and parameter calls in v0.5.91, v0.5.97–v0.5.116 and v0.5.118–v0.5.154 (58/58). File-scope `static` pointers also failed from v0.5.102 in this set (52/52); earlier compilers rejected the renamed static control. v0.5.92–v0.5.96 and v0.5.117 were not tested: the cached v0.5.96 compiler identified itself as v0.5.91. Earlier releases were not tested. On v0.5.154, macOS and Windows ARM64 output also lost indirect calls, including `strcmp`. These checks inspected generated code without running file operations or other dangerous probes.

**Unaffected in the checks performed:** The tested Linux x86_64 default-backend names showed no such misdispatch. Six library names with different machine code passed all 36 runtime checks. In a separate Linux development-build comparison, `--via-tape` on x86_64 and ARM64 matched the renamed control for all 203 accepted signatures in all three forms on each target; four reserved `__cx_` names were refused. Compiler-only operators are not ordinary library calls. These comparisons do not establish coverage for other versions or targets.

On v0.5.154, `(*access)(path, mode)`, `(access)(path, mode)` and `ops.access(path, mode)` also reached the supplied callback in a harmless Linux ARM64 QEMU check.

- **Version**: `v0.5.154`
- **Pinned `cx-pkgs` commit**: `c39daf6b8ff7298e0282e5e1d79303b39115146d`
- Release tag: `v0.5.154` -> `5d08b314d32f44e5bb0904904ddfc63907cd6695`
- Release assets (six targets): `cx.com` (6155648 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-24T12:52:07.4950000Z; run 51588052372, attempt 1
- Final SHA-256 checksums: `cx.com` `7cd9addd2c699d802a9e9ae3223ebeb5abb70fdf28d7b6ec61336f1a8226ccf5`; `SHA256SUMS.txt` `b189d15f3b44959681e7d15551a5079e5c30d125b4c8b084479e2e4bd5db3df4`; `cx.com.prov.tsv` `b4d78ae6b00b7ec6240fb67dfab010e57236e42febf5c59b923e09673d70adde`

**Rebuild affected programs and libraries.** Some of these errors silently changed values. Replacing the compiler does not repair existing binaries or data they wrote. On Windows x86_64, rebuild both sides of a call that passes structures by value through a function pointer. Check the layout before reading saved records that contain bit-fields.

## Fixed In

The following fixes are in v0.5.154. Default means compiling without `--via-tape`. Version ranges below refer to the tested examples, not every program using the feature. There was no public v0.5.117.

### Calling functions and returning from `main`

| Target and backend | What changed |
| --- | --- |
| Default x86_64 | A function declared with `extern` or inside a block keeps its parameter and result types, including declarations in lists and through function typedefs. For example, `extern double sqrt(double);` followed by `sqrt(2.25)` now gives 1.5. |
| Linux and macOS x86_64, both backends | A call through a pointer to host code converts and extends `char` and `short` arguments. For example, `0x12345` passed as `unsigned char` arrives as 69. On Linux this change applies to programs that load host libraries. |
| macOS x86_64 default and macOS ARM64 `--via-tape` | Calls through `dlsym` pointers and callbacks from libraries now use the host calling convention. Mixed integer and floating-point arguments could arrive in the wrong registers. |
| Default x86_64, Linux and macOS | When a program loads host libraries, a pointer call to its own variadic function no longer loses integer arguments after a floating-point argument. |
| Windows x86_64, both backends | For calls through function pointers and callbacks, structures of 1, 2, 4 or 8 bytes travel in the argument slot. Other sizes use a caller-owned copy. Passing a pointer to the original object could give the wrong value or crash. |
| Windows x86_64, both backends | Variadic calls pass structures of 1, 2, 4 or 8 bytes in the argument slot and align copies of other sizes to 16 bytes. Tape now supports these calls through pointers and handles DLL callbacks. If unnamed arguments need more than 4,088 bytes of copies, Tape reports `CXM-variadic-record`. |
| Windows x86_64, default | The compiler accepts more casts of `GetProcAddress` results and checks arguments at the call. |
| Default Linux and macOS, `execl` and `execlp` | **Fixed in: v0.5.154.** The new program now receives every argument up to the null pointer. On Linux x86_64 in every release from v0.5.100 through v0.5.153, `execl` silently passed only the first four arguments after the program name and `execlp` only the first seven. On Linux ARM64 `execlp` had the same limit in v0.5.118-v0.5.153 (measured under QEMU), and `execl` was rejected in v0.5.153. On older releases use `execv` or `execvp` with a null-terminated array of argument pointers. This fix does not cover Windows targets. The `execl` and `execlp` examples were not run on Windows. |
| Default backends, weak functions | **Fixed in: v0.5.154.** When one file defines a function with `__attribute__((weak))` and another supplies a strong definition, calls now select the strong definition in either file order. The wrong result was observed on Linux x86_64 in v0.5.100-v0.5.153 (native) and Linux ARM64 in v0.5.102-v0.5.153 (QEMU). This fix does not cover weak variables. |
| Default backends, duplicate definitions | Conflicting strong function definitions are rejected. An `extern inline` definition with `gnu_inline` can coexist with a normal definition. On x86_64, replacing a weak or inline definition no longer lets an unrelated function's return type change the result. |
| Linux x86_64 and ARM64, default | In programs recognized as threaded by the compiler, returning from `main`, `_exit` and `_Exit` end the process rather than leaving worker threads running. This is not a guarantee for threads created outside the compiler's thread support. |

### Values and compilation

| Target and backend | What changed and where the problem was observed |
| --- | --- |
| Windows ARM64, default | `calloc` now returns `NULL` if the element count times the element size overflows `size_t`. For example, `calloc((size_t)1 << 33, (size_t)1 << 33)` could wrap the byte count to zero and return a non-null pointer to a small allocation. The affected range, v0.5.42-v0.5.153, is based on release tags containing commit `de1c171b` (`git tag --contains`), not on running every release on Windows. |
| Default ARM64, `atoi` | `atoi("-801")` and `atoi(" 12")` no longer return 0. Observed on Linux ARM64 in v0.5.100-v0.5.153 under QEMU. |
| Default x86_64, `atol` | Leading vertical tab, form feed and carriage return are skipped. Wrong results were observed on Linux x86_64 in v0.5.100-v0.5.153 and on Windows x86_64 in v0.5.108-v0.5.153. The Windows probe did not compile in v0.5.100-v0.5.107. The Linux ARM64 vertical-tab and form-feed case affected v0.5.118-v0.5.152 and already worked in v0.5.153. |
| x86_64, `--via-tape` | Reading a bit-field directly from the second or later compound literal in a function could give 0 instead of 3. Observed on Linux in v0.5.125-v0.5.153 and Windows in v0.5.130-v0.5.153. The macOS range was not measured. |
| Bit-field layout | On Windows, `--via-tape` uses Microsoft layout unless `gcc_struct` is requested. On macOS ARM64 a zero-width field no longer gives the whole record excessive alignment. On Linux and macOS the default x86_64 backend ends the byte at `_Bool : 0`. |
| Default x86_64, unsigned conversions | Converting a large unsigned 64-bit integer to `double` or `float` no longer uses an intermediate x87 addition. On Linux x86_64 in v0.5.100-v0.5.153, converting `0x8000008000000001ULL` to `float` failed the rounding check at 53-bit x87 precision. Versions v0.5.100-v0.5.105 also failed at 64-bit precision. This test does not establish a range for Windows on ARM. |
| Compiler, default backends | Compiling a nested call could crash when adding a function signature moved the table holding the outer call's signature. An example with 500 preceding prototypes crashed in v0.5.137-v0.5.153 when targeting Linux, macOS or Windows on ARM64, or Windows x86_64. With 496 preceding prototypes, the compiler crashed for Linux x86_64 in v0.5.149-v0.5.153. For macOS x86_64, crashes were observed with 496-499 prototypes in v0.5.149 and v0.5.153. The trigger depends on the target and version. |
| Preprocessor | Expanding a function-like macro while the macro table grew could leave the compiler writing through a stale pointer. Defining many macros without growing the table during expansion did not reproduce the problem. The first affected release is unknown. |
| Default backends, block scope | A parameter or local variable can hide a typedef in `sizeof(M)` and `-(M) - x`. Block enumeration constants now hide outer names. On x86_64, a block `extern` declaration retains its type and no longer leaks into the enclosing scope. |
| Default ARM64 | Enumeration and character constants have type `int`. Array bounds use the visible parameter or local variable rather than a hidden enumeration constant. Function pointer declarations retain `_Alignas`. |
| Default x86_64 | Stack frames respect 16-byte object alignment. On Windows, a string literal following a small writable static object is no longer split across sections and truncated. |
| Packed records | Outside Microsoft layout, `#pragma pack(N)` takes precedence over `packed` for bit-fields. Other members stay packed. Under `pack(4)` a packed structure with `int a : 3; int b : 30;` now occupies 8 bytes instead of 5. |
| `cxmod` | Updates to `ua-bodysrc` are now atomic so readers do not see a partially written file. |

### Library functions

| Target and backend | What changed |
| --- | --- |
| Default ARM64, `strtoul` | The result now stays unsigned when used directly. `strtoul("18446744073709551615", 0, 10) / 3` gave 0 instead of 6148914691236517205 on Linux ARM64 in all 53 public releases from v0.5.100 through v0.5.153 (QEMU). |
| Both backends | `strtoll`, `strtoull`, `atoll` and `tmpfile` are now supported. On default x86_64, `tmpfile` has the limitation listed under Known issues. |
| Default backends | The C locale now supports `isblank`, `iscntrl`, `isgraph`, `islower`, `isprint`, `ispunct` and `isupper`. |
| `--via-tape` | `strncat`, `strtof` and `strtold` are now supported. |
| Windows, both backends | More access failures when opening a file set `errno` to `EACCES`, matching the Windows C runtime. |
| Windows x86_64, default | A user declaration such as `typedef int errno;` no longer interferes with error handling in the compiler's file-opening code. |

## Changed behavior

- **Windows file sharing.** `open` and `fopen` allow sharing for deletion on both architectures and both backends. A file can now be renamed while it is open if other handles and permissions allow it. This does not make every rename succeed.
- **Windows file names.** The default backend allocates a larger conversion buffer when necessary. For the tested 1,100-character component, `open` returns -1 with `ENOENT` (2), matching the Windows C runtime. `--via-tape` still uses a buffer of 1,024 UTF-16 code units including the terminator and reports `ENAMETOOLONG` (38) in this case.
- **Windows library names.** File opening and `realpath` now use private names for system calls. This also covers `unlink` and `rename` on Tape and the default ARM64 allocator's calls to the C runtime. In v0.5.153 on Windows x86_64 with `--via-tape`, a user function named `GetLastError` could be called on failed `unlink`, `rename` or `realpath` instead of the system function. This example was reproduced under emulation, not on native Windows.

## Known issues

See the [additional known issues](https://github.com/partnernetsoftware/cx/blob/v0.5.154/release/known-issues-v0.5.154.md) for further cases, including unresolved issues from earlier releases. For previously reported cases where the compiler rejects a program, see the [v0.5.153 release notes](https://github.com/partnernetsoftware/cx/blob/v0.5.153/release/notes-v0.5.153.md).

### Unsigned arithmetic directly on `strlen` can be signed

- **Affected:** Default x86_64 and ARM64 backends in v0.5.100-v0.5.154, measured on Linux (ARM64 under QEMU). `--via-tape` in v0.5.154 is correct in this example.
- **Status:** Not fixed in v0.5.154.
- **What happens:** The result of `strlen` is treated as signed when it is used directly, even with `<string.h>`. For example, `strlen("ab") - 3 > 0` gives 0 instead of 1. No message is printed.
- **Workaround:** Store the result in a `size_t` variable, write `(size_t)strlen(s)`, or use `--via-tape`.

### Bit builtins have the wrong result type on default ARM64

- **Affected:** The default ARM64 backend in v0.5.133-v0.5.154, measured on Linux under QEMU. Earlier releases tested rejected the examples.
- **Status:** Not fixed in v0.5.154.
- **What happens:** Results of `__builtin_bswap32` and `__builtin_ctz` are treated as signed 64-bit values when used directly. For example, with `unsigned x = 1`, `-__builtin_bswap32(x)` gives -16777216 instead of 4278190080. No message is printed.
- **Workaround:** Use `--via-tape`. For `__builtin_ctz`, storing the result in an `int` variable first also gave the correct result.

### Functions with about 16 MB or more of local storage can corrupt it on default ARM64

- **Affected:** The default ARM64 backend in v0.5.100-v0.5.154, measured on Linux under QEMU with a 64 MB stack. The limit applies to the total stack frame of a function, not to each object. A function with one 17,000,000-byte local array gave a wrong result in all 53 public releases tested and in the v0.5.154 candidate. In the candidate, a 15,000,000-byte array was correct and a 40,000,000-byte array was wrong. The 40,000,000-byte case was tested only in the candidate. Other frame sizes were not measured.
- **Status:** Not fixed in v0.5.154.
- **What happens:** Functions called from such a function can overwrite its local objects without a message.
- **Workaround:** Allocate large buffers with `malloc` and check the result. Making an object `static` also gave the correct result, but all calls then share it, so do not use this in recursive functions or from several threads.

### `__builtin_bswap16`, `htons` and `ntohs` have the wrong result type with `--via-tape`

- **Affected:** `--via-tape`. `__builtin_bswap16` was wrong in v0.5.133-v0.5.154 on Linux x86_64 and, under QEMU, on Linux ARM64. `htons` and `ntohs` were wrong in v0.5.130-v0.5.154 on Linux x86_64 and ARM64 and, tested under emulation, on Windows x86_64.
- **Status:** Not fixed in v0.5.154.
- **What happens:** The result is treated as `unsigned int` instead of a 16-bit value. For example, `(long long)-htons(1)` gives 4294967040 instead of -256. No message is printed.
- **Workaround:** Store the result in an `unsigned short` variable first, or use the default backend.

### `__builtin_return_address(0)` can crash with `--via-tape` on Windows x86_64

- **Affected:** `--via-tape` for Windows x86_64 in v0.5.146-v0.5.154. The examples were run in an emulated loader, not on native Windows. Earlier releases tested rejected them.
- **Status:** Not fixed in v0.5.154.
- **What happens:** The program can crash when a function calls `__builtin_return_address(0)` and has a variable-length array or a large local array. A 6,000-byte array crashed; a function without local arrays was correct.
- **Workaround:** Use the default backend.

### Declaring `strtod` or `atof` without `<stdlib.h>` corrupts local variables with `--via-tape`

- **Affected:** `--via-tape` in v0.5.147-v0.5.154. For the `strtod` example, compilation was attempted for all 53 public releases from v0.5.100 through v0.5.153 targeting Linux x86_64 and ARM64. In v0.5.109-v0.5.115, compilation stopped because `facts/tape-opset1.tsv` was missing. In v0.5.116-v0.5.146, the compiler rejected the example. In v0.5.147-v0.5.153, the program printed `0 1` instead of `5 1` on Linux x86_64 and, under QEMU, on Linux ARM64. `atof` was run on both architectures in v0.5.153 and v0.5.154. macOS and Windows were not measured.
- **Status:** Not fixed in v0.5.154.
- **What happens:** If a program declares `strtod` or `atof` itself and does not include `<stdlib.h>`, a call can set the first 16 bytes of the caller's local variables to zero without a message. For example, after `int k = 5; double a = strtod("1", 0);`, `k` is 0. A loop can run forever when its counter is overwritten.
- **Workaround:** Include `<stdlib.h>`. Storing the result in a variable does not help.

### `sscanf` misreads `]` as the first character of a scanset

- **Affected:** The default backend in v0.5.100-v0.5.154. `%[^]]` was measured on Linux x86_64 and, under QEMU, on Linux ARM64 in every release. `%[]a]` was measured on Linux x86_64 in every release and on ARM64 in v0.5.154.
- **Status:** Not fixed in v0.5.154.
- **What happens:** In `%[^]]` and `%[]a]` the first `]` belongs to the set. The compiler treats it as the end of the set, without a message.
- **Workaround:** Split the string with `strchr` or `strcspn`.

| Call | Correct result | Actual result |
|---|---|---|
| `sscanf("x]y,z", "%[^]]", a)` | returns 1, `a` is `x` | returns 1, `a` is `x]y,z` |
| `sscanf("]ab", "%[]a]", b)` | returns 1, `b` is `]a` | returns 0, `b` is unchanged |

### Windows x86_64 rejects most `execl` calls

- **Affected:** The default backend for Windows x86_64 in v0.5.154.
- **What happens:** The compiler now rejects an `execl` call unless it has exactly six arguments, counting the path and the final null pointer. The message is `CXM-arity`. v0.5.153 compiled the tested calls, but they were not run on Windows, so this does not show that they worked.
- **Status:** Not fixed in v0.5.154.

### `tmpfile` can be rejected on default x86_64

- **Affected:** The default x86_64 backend in v0.5.154 when targeting Linux, macOS or Windows. v0.5.153 rejected `tmpfile` in the tested examples.
- **Status:** Not fixed in v0.5.154.
- **What happens:** A program that calls `tmpfile` can fail to compile even if it also calls `printf`. Depending on which other `stdio` functions the program uses, the compiler reports `unresolved symbol: snprintf` or `unresolved symbol: fdopen`. No program is produced.
- **Workaround:** Use `--via-tape`.

### Very large allocation requests can return too little memory

These three issues remain in v0.5.154. The ranges below are based on source
history, not tests of every release. They do not apply to the Windows ARM64
`calloc` multiplication fix above.

- **D1: `malloc` and `calloc` on Linux and macOS, default x86_64 and ARM64.**
  Adding the 16-byte allocation header can wrap, so `malloc` can return a
  small block instead of `NULL`. `calloc` can then fail while clearing it,
  even if the multiplication succeeded. The unchecked addition is present
  at least from v0.5.98 through v0.5.154. The `malloc` result was reproduced
  on Linux x86_64.
- **D2: `realloc` on Linux and macOS, x86_64 and ARM64.**
  A signed comparison can treat a request for 2^63 bytes or more as a
  request to shrink the block. `realloc` can return the original pointer
  without increasing the allocation. The affected code is present at least
  from v0.5.98 through v0.5.154 on default x86_64, and from v0.5.135 through
  v0.5.154 on default ARM64 and on both architectures with `--via-tape`
  without `--check`. The result was reproduced on Linux x86_64 with both
  backends. On default ARM64, v0.5.100 through v0.5.134 also returned a
  block for `realloc(p, (size_t)-1)`.
- **D3: `realloc` of large blocks on Linux, default x86_64 and ARM64.**
  In v0.5.136 through v0.5.154, adding the 16-byte header to the new mapping
  size can wrap. The signed comparison in D2 currently returns early for
  these requests. This is a source finding, not an observed remapping failure.

**Workaround for all three:** Limit allocation sizes before calling `malloc`,
`calloc` or `realloc`. Choose an application limit well below 2^63 bytes.
For arrays, check the count against the limit divided by the element size
before multiplying. A non-null return alone does not prove the block is large enough.

### printf writes only the first character of a %ls string

The default back ends read the argument of `%ls` as a string of `char`. Of `L"abc"` only `a` is
written, and the returned count is wrong too. There is no message. `printf`, `fprintf` and
`snprintf` behave the same way.

| Call, `w` is `L"abc"` | Correct output | Output | Correct result | Result |
|---|---|---|---|---|
| `printf("[%ls]", w)` | `[abc]` | `[a]` | 5 | 3 |
| `printf("[%6ls]", w)` | `[   abc]` | `[     a]` | 8 | 8 |
| `printf("[%-6ls]", w)` | `[abc   ]` | `[a     ]` | 8 | 8 |
| `printf("[%.2ls]", w)` | `[ab]` | `[a]` | 4 | 3 |

Affected releases, Linux:

| Target | Default back end | `--via-tape` |
|---|---|---|
| x86_64 | v0.5.100 to v0.5.154 | v0.5.100 to v0.5.108; v0.5.113 to v0.5.115 when the string is an `int` array, with result 1; the others refuse `%ls` |
| arm64 | v0.5.116 to v0.5.154; v0.5.100 to v0.5.115 when the string is an `int` array | with an `int` array v0.5.100 to v0.5.108, and v0.5.113 to v0.5.115 with result 1; the others refuse `%ls` |

**Status:** Not fixed in v0.5.154. The v0.5.154 results were measured on a pre-release candidate. Both default backends produced the output above; `--via-tape` rejected `%ls`.

v0.5.100 to v0.5.115 for arm64 refuse `wchar_t w[] = L"abc";` itself.

`%lc` with an ASCII character is correct with the default back ends; v0.5.100 to v0.5.115 refuse
the constant `L'z'`, but not its value. With `--via-tape`, v0.5.110 to v0.5.115 write the right
character for `printf("[%lc]", 122)` and return 1 instead of 3; v0.5.109 and v0.5.116 to v0.5.153 refuse
`%lc`. Characters above 127 were not measured.

Workaround: copy the characters to a `char` array and print it with `%s`. This was correct in
every release that accepts the program.

Measured on Linux with 53 releases, v0.5.100 to v0.5.153 without v0.5.117; arm64 under QEMU.
macOS and Windows were not measured.

### Including the same system header in multiple source files

- **Affected:** Linux x86_64. With the default backend in v0.5.136-v0.5.153, a `<math.h>` example (`trunc`, `fmax`) failed in both file orders and a `<time.h>` example (`gmtime`, `timegm`) failed in one order. In v0.5.148-v0.5.153, a `<signal.h>` example (`sigfillset`, `sigemptyset`) failed in both orders with the default backend and in one order with `--via-tape`.
- **Status:** Not yet fixed.
- **What happens:** When several `.c` files are compiled in one command, the compiler can reject a declared function with `CXM-implicit-function-declaration`.
- **Workaround:** Use `--via-tape`. For `<signal.h>`, also reverse the file order if needed, or keep the calls in one source file.

### The default x86_64 backend misses some out-of-bounds subscripts

- **Affected:** Global arrays, fixed-size array members of structures, pointers to arrays, and two-dimensional arrays. The problem was also observed in public releases. The full range of affected versions has not been established.
- **Status:** Not yet fixed.
- **What happens:** For these four forms, an out-of-bounds subscript can go unchecked. Do not rely on the default x86_64 backend to catch it.
- **Workaround:** Build with `--via-tape` to check the reported cases. Validate indices before accessing the array.

### Other limitations

- **Windows bit-fields.** The alignment of unions of bit-fields and zero-width fields under `#pragma pack` can still differ from Clang. Check layout before exchanging such records with other programs.
- **Linux threads.** Ending the process on return from `main` does not make `malloc`, `free` or `<stdio.h>` safe for concurrent use. With `--via-tape`, large local arrays and variable-length arrays can also give wrong values across threads. These limitations were reported in v0.5.153; avoid concurrent use.

### A structure tag shares a name with a typedef for another type

- **Affected:** The default x86_64 backend, measured on Linux in v0.5.100-v0.5.153.
- **Status:** Not yet fixed.
- **What happens:** With `typedef int T; struct T { char c[3]; };`, `sizeof(struct T)` gives 8 instead of 3 without a diagnostic. Some other uses, such as declaring an array of these structures and accessing its members, can be rejected. The common form `typedef struct T { char c[3]; } T;` is not affected.
- **Workaround:** Give the structure tag a different name, or use `--via-tape` (v0.5.116 and later).

### `sizeof(NAME)` can return the size of a type instead of the object

- **Affected:** The default x86_64 backend in v0.5.100-v0.5.153 and `--via-tape` in v0.5.100-v0.5.108. A typedef in another source file also triggered the problem with a static object or array on Tape in v0.5.153, and with a static object, array or enumeration constant on the default ARM64 backend.
- **Status:** Not yet fixed.
- **What happens:** On the default x86_64 backend, a file-scope object or enumeration constant can be mistaken for a structure tag of the same name, or for a typedef or tag in another file of the same build. If the type is larger than the array, `memset(NAME, 0, sizeof(NAME))` can write past the end of the array.
- **Workaround:** Rename one of the conflicting identifiers. On the default x86_64 backend, `sizeof NAME` without parentheses also gave the correct size in the reported cases.

### Weak variable definitions can resolve to the wrong value

- **Affected:** Default x86_64, default ARM64 and `--via-tape`, measured on Linux (ARM64 under QEMU).
  - Weak and initialized strong definitions, default x86_64: every release from v0.5.100 through v0.5.153 gave the weak value in one of the two file orders. Default ARM64 and `--via-tape` in v0.5.154 reject this case.
  - Weak definition and tentative definition such as `int v;`: default x86_64 gave the weak value in at least one file order in v0.5.100-v0.5.153. With the weak definition first, default ARM64 did so in v0.5.102-v0.5.153, and `--via-tape` on x86_64 in v0.5.108 and v0.5.145-v0.5.153. In v0.5.154 all three still do.
- **Status:** Not fixed in v0.5.154.
- **What happens:** If one file defines a weak variable and another supplies a strong definition, code can silently read the weak value. The result can depend on file order. This also affects a strong tentative definition such as `int v;`. With `__attribute__((weak)) int v = 30;` in the other file, v0.5.153 printed 30 in both file orders while GCC printed 0. If both definitions are weak, the compiler does not guarantee that the first one on the command line wins.
- **Workaround:** Keep only one definition of the variable. `--via-tape` does not avoid the problem.

### An undefined weak object can get storage on x86_64

- **Affected:** The default x86_64 backend, tested on Linux. The problem was observed with `extern __attribute__((weak)) struct Q { ... } v;` in v0.5.100-v0.5.153 and with `extern int v[4] __attribute__((weak));` in v0.5.139-v0.5.153.
- **Status:** Not yet fixed.
- **What happens:** If no file defines `v`, the compiler can allocate storage for it instead of giving it a null address. The test `&v != 0` then takes the wrong branch for an absent object. When another file defined `v`, the tests read it correctly.
- **Workaround:** Define the structure type separately before declaring the object, or move the array's `weak` attribute before `int`. These changes make the compiler reject the undefined object rather than silently take the wrong branch.

### `long double` constants are refused on ARM64

- **Affected:** `--via-tape` for Linux ARM64 and Windows ARM64, and the comparison of two such constants with the default backend for Linux ARM64, in v0.5.142-v0.5.154; see KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for what was measured.
- **Status:** Fixed in v0.5.155. Recompile affected programs with v0.5.155.
- **What happens:** A constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized` and exit status 2. No program with a wrong value is made.
- **Workaround:** With `--via-tape`, leave the `L` out if `double` holds the value exactly, as in `long double v = 1.5;`. Otherwise divide whole numbers: `long double v = 1, t = 10; v = v / t;` is `0.1L`.

### Input that a program has read ahead is lost for the next program

- **Affected:** Default backend and `--via-tape` in v0.5.148-v0.5.154 on Linux, macOS and Windows; see KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for what was measured.
- **Status:** Not fixed in v0.5.154.
- **What happens:** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input misses up to 8192 bytes, as in `(./first_line; cat) < file`. The program itself reads the right values. No message is printed.
- **Workaround:** Call `fclose(stdin)` before the program ends. `fflush(stdin)` helps only with `--via-tape`.

### A program that defines `_errno` with `--via-tape` on Windows

- **Affected:** Windows x86_64 and ARM64 with `--via-tape`. In tests of 53 public releases under emulation, the problem appeared on failed `fopen` calls in v0.5.139-v0.5.153 and on failed `unlink` calls only in v0.5.153. These were not native Windows tests. The default backend did not show the problem.
- **Status:** Not fixed in v0.5.154.
- **What happens:** If a program defines its own external function named `_errno`, the library can call it instead of the C runtime's function on failure. This can leave `errno` with the wrong value. C reserves names beginning with an underscore at file scope, so this definition is not portable.
- **Workaround:** Rename the function or use the default backend. Making the function `static` also avoided the problem in the `unlink` test, but the name is still reserved.

### Windows `--via-tape` calls a program's own `_read`, `_write` or `_close`

- **Affected:** Windows x86_64 and ARM64. Inspection of the generated code confirmed all three cases in v0.5.150-v0.5.153. The probes did not compile in v0.5.100-v0.5.115 or v0.5.125-v0.5.129. Other earlier releases were not tested.
- **Status:** Not yet fixed.
- **What happens:** Calls to `read`, `write` or `close` can go to the program's own `_read`, `_write` or `_close` instead of the Windows C runtime. This finding is based on call targets in the compiled files, not native Windows execution.
- **Workaround:** Rename the program's functions. C reserves these names at file scope.

### The Windows compiler refuses correct programs that use `execl`

- **Affected:** v0.5.154, the default compiler when it runs on Windows (x86_64), for the targets `lnx/x86_64` and `osx/x86_64`; see KI-154-WH1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for measurement details. The same compiler on Linux builds these programs.
- **Status:** Fixed in v0.5.155. Recompile affected programs with v0.5.155.
- **What happens:** A program that calls `execl` makes the compiler print `cx: CXM-duplicate-function execl (first defined at line N, redefined at line N)`, where N is the last line of the source, although the program does not define that function. If the program also uses a library function that comes later in the runtime, such as `strtol`, no file is written and the exit status is 1. If the exit status is 0 and the output file has been written, the message can be ignored; in every other case the program was not built.
- **Workaround:** Build on Linux, or use `execv` in place of `execl`.

### Windows x86_64: calling `write`, `read`, `lseek` or `open` through a function pointer can expose or overwrite memory

**Security impact.** With the default back end on Windows x86_64, a program that takes the address of one of these functions and
calls it through the pointer gets a wrong third argument. cx gives no message when it compiles the program.

- `write` can write more bytes than asked. The extra bytes are memory of the process. They go to the file, pipe or other program
  that the descriptor is connected to, and can contain passwords, keys or other private data.
- `read` can store more bytes than asked and overwrite memory after the buffer.
- `lseek` can move to a wrong position, so that later reads and writes use the wrong part of the file.
- `open` with a mode can create a file with wrong permissions, for example read-only.

**What to do.** Call the function by its name. When a pointer is needed, take the address of a function of your own that calls it by
name:

```c
static long my_write(int fd, const void *p, size_t n) { return write(fd, p, n); }
```

Do the same for `read`, `lseek` and `open`. When the pointer is a variable outside a function, declare the pointer `static`: without
`static`, v0.5.140 to v0.5.154 have another error for such pointers (KI-154-OP4). `--via-tape` is not a way around: it refuses the
address of `write`.

If a program built with an affected release already runs and uses such a pointer, rebuild it with this change. Find the files, pipes
and logs that it wrote through the pointer, check who can read them, and replace passwords and keys that may have been written there.

**Releases**

| function, called through a pointer | affected | not affected |
|---|---|---|
| `write`, `read`, `lseek` | v0.5.140 to v0.5.154 | v0.5.100 to v0.5.116, v0.5.118 to v0.5.139 |
| `open` with a mode | v0.5.154 | v0.5.100 to v0.5.116, v0.5.118 to v0.5.153 |

Calls by name are not affected in any of these releases. Other functions of the system with three or more arguments may have the
same error; not all of them were tried.

The functions of your own were run as follows:

| address of your own function in | `write`, `read`, `lseek` | `open` |
|---|---|---|
| a local variable | v0.5.100 to v0.5.116, v0.5.118 to v0.5.154 | v0.5.100 to v0.5.116, v0.5.118 to v0.5.154 |
| an argument of a function | v0.5.100 to v0.5.116, v0.5.118 to v0.5.154 | not run |
| a `static` pointer outside a function | v0.5.116, v0.5.118 to v0.5.154 (v0.5.100 to v0.5.115 refused the test) | v0.5.100 to v0.5.116, v0.5.118 to v0.5.154 |

**How it was checked.** All programs were compiled with `-b win/x86_64` and run in a Windows program loader on Linux. Nothing was run on
Windows itself. v0.5.117 was not available and was not tried. Windows arm64 was not run.

**Status:** Fixed in v0.5.155. Recompile affected programs with v0.5.155; upgrading the compiler alone does not fix existing binaries.

## Release evidence

On the freeze commit, 75 of 76 executed jobs passed on the first attempt. The Nightly job `mutation-3` failed because a control run was killed (exit status 137); it passed when re-run once on the same commit. A time limit is suspected but not confirmed.

All six workflows passed on the first attempt on version branch commit `dbc100153e89112afdbf0d67d7fd4bc27cc3cc60`. Of 81 jobs, 76 ran and passed and five were skipped. These results precede the freeze commit and do not cover signing or verification of the published assets.

Nightly ran 46 gates and all passed. Four further gates (`nn-n1-expanded`, `nn-layout`, `spec`, `spec-job-binding`) are listed as known failures, unchanged from v0.5.153, and are not counted as passes. The other two Nightly jobs were `plan` and `nn-behavior-union`.

| Workflow | Run | Passed | Skipped |
|---|---|---|---|
| Nightly full gates | [51566067997](https://github.com/partnernetsoftware/cx/actions/runs/51566067997) | 48 | 0 |
| Compile instruction budget | [51566068059](https://github.com/partnernetsoftware/cx/actions/runs/51566068059) | 1 | 0 |
| CX Behavioural Gate (push/PR, 6 Native Targets) | [51566068109](https://github.com/partnernetsoftware/cx/actions/runs/51566068109) | 9 | 1 |
| Old Windows | [51566068126](https://github.com/partnernetsoftware/cx/actions/runs/51566068126) | 3 | 0 |
| Modsys P0 Bootstrap Gate (gcc & clang seed -> g1 -> g2 == g3) | [51566068198](https://github.com/partnernetsoftware/cx/actions/runs/51566068198) | 1 | 0 |
| CX APE Matrix & Release | [51566068405](https://github.com/partnernetsoftware/cx/actions/runs/51566068405) | 14 | 4 |

## Platform status (auto-generated from run 51566068109)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| macos-26-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
