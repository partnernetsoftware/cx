# cx v0.5.158 Release Notes

- **Version**: `v0.5.158`
- **Pinned `cx-pkgs` commit**: `af455e8838e8da67d7f70b3d3fb77cfb982cee05` (`std.lock.tsv`)
- Release tag: `v0.5.158` -> `90a5d4d6e15d0d77224c04b70a18c6983dd727e9`
- Release assets (six targets): `cx.com` (6920176 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-27T10:22:04.8540000Z; run 52093796785, attempt 1
- Final SHA-256 checksums: `cx.com` `9dbf5f58e649fa37f994235520aeb042c38d28d14f0db98f1851fdf22dc3838b`; `SHA256SUMS.txt` `686293cf28aa21f2b6450f85bc68b7a844b134c012f33818268d14101561191a`; `cx.com.prov.tsv` `9fd0b736b2661c8d58183086254cb9593b94cf113ba37954b5414eb1c539836b`

## Who needs to recompile

Upgrading `cx` alone does not repair binaries already built by earlier
releases. Recompile and redeploy programs built with affected releases if they
fall into any of the following groups:

- **Default `x86_64` programs** using pointers to multi-dimensional arrays
  (`int (*w)[3][4]`, `char *(*w)[2][3]`), `__typeof__(*fp) *m` on function
  pointers, two-file `extern struct` declarations where one file holds the
  complete definition and another holds a forward declaration, or programs hit
  by `KI-157-N1` and `KI-157-E1`, or by one of the issues fixed on
  `default x86_64` in "Fixed known issues" below, such as `__typeof__(a) copy;`
  for an array `a`, `sizeof(("abc"))`, `sizeof` of a row of a two-dimensional
  pointer array, or a struct tag and a `typedef` with the same name.
- **Default `arm64` programs** using `sizeof(*&a)` or `(*&a)[i](...)` on arrays
  of function pointers, `_Generic` on mixed `long` / `long long` expressions or
  call results, `_Generic` over function-pointer parameter lists with shadowed
  typedefs/tags or distinct `enum` parameters, or `*` / `_Generic` on callbacks
  returning pointers (`const char **(*)(int)` vs `const char *(**)(int)`).

## Compiler performance

- **Default-backend self-compile speedup (`16f08d34`)**: Default-backend
  self-compile instruction count dropped by ~20% (`29.53G -> 23.64G` Ir),
  while `--via-tape` remained flat (`24.59G -> 24.58G` Ir).

## Behavior changes

| Area / Backend | User-Visible Changes (Now Working or Fixed) | Still-Refused Forms & Boundaries |
|---|---|---|
| **Record/struct table growth (`default x86_64`)** | The default `x86_64` record/struct table grows dynamically on demand instead of failing at the previous fixed limit. | `default arm64` keeps its fixed user record limit of `512`. Remaining fixed backend table caps refuse by name with the table limit. |
| **Pointers to multi-dimensional arrays (`default x86_64`)** | Local variables, struct members (including `char *(*w)[2][3]` and three-extent `int` rows), and arrays of row pointers (`int (*w)[3][4]`, `int (*e[3])[3][4]`) retain up to 3 extents for `sizeof`, pointer arithmetic, and member layout/initializers. Dereferencing an array of pointers (`(*a)[i]`, `(**e)[i]`) no longer applies the outer pointer-array length to the pointee. | Struct members whose row has 4+ extents or a row size exceeding 2 GB are refused by name. `_Generic` does not match `int (*)[3][4]` type names. Indexing a nonexistent 2D row (`int *e = m[2];` on `int m[2][N]`) is refused at compile time, as `default arm64` already did (`int (*end)[N] = m + 2;` without dereferencing remains valid). |
| **`__typeof__` of function designators (`default x86_64`)** | `__typeof__(f)` and `__typeof__(*fp)` (including grouped or `_Generic`-selected function designators) yield the function type; `__typeof__(*fp) *m` produces a single pointer to function, and `const` on a function-pointer object is preserved. | Declaring an object or an array directly of a function type (e.g. `__typeof__(f) a[2];`) remains refused (already refused in `v0.5.157`). |
| **`long` vs `long long` common type (`default arm64`)** | `long` and `long long` now keep separate types in a common type: `_Generic(a + b)`, `(1 ? a : b)`, and a call result with `long long` now select the `long long` branch (previously `long` in `v0.5.157`). | On `default x86_64`, `_Generic` on a `long long` function call result still selects `long` (see Open known issues below). |
| **`__typeof__` of functions & callback pointer depth (`default arm64`)** | `__typeof__(fn) *m` produces a pointer to function while starless `__typeof__(fn)` declarations route as function prototypes. `_Generic` and `*` distinguish `const char *(**)(int)` from `const char **(*)(int)` (including inside callback parameter lists), and casts to function pointers preserve `const` on the return type. | Declaring an object or array directly of a function type (such as `__typeof__(f) a[2];`) is still accepted on `default arm64` (unchanged from `v0.5.157`; GCC refuses it). |
| **Pointer to array of callbacks (`default arm64`)** | For `typedef int (*Op)(int); Op a[2];`, dereferencing a pointer to the array (`*&a`, `*p` of `Op (*p)[2]`, `__typeof__(&a) p`, members, and rows) yields the array rather than a single function: `sizeof(*&a)` is `16` (previously `8`) and `(*&a)[1](3)` compiles and runs. | Dereferencing a pointer to a non-array function pointer continues to yield the function designator. |
| **Two-file `extern` struct/record declarations (`default x86_64`)** | An `extern` declaration of a struct/union (or pointer/array of one at any depth) is recorded even when its definition appears later in the file or in another translation unit. Compatible declarations (C99 6.2.7) update the object's type to the current file's complete definition regardless of input file order; functions returning a pointer to an incomplete record keep that pointer type. | Incompatible redeclarations across files do not overwrite the existing type. |
| **`_Generic` parameter-list & tag scoping (`default arm64`)** | Function-pointer parameter lists in `_Generic` resolve typedef names, struct/enum tags, and object names at declaration site. Distinct `enum` types are distinguished by definition site (`int (*)(enum A)` vs `int (*)(enum B)`, and `const unsigned *` does not match `const enum A *`). Block-scoped `struct T;` introduces a new type; variadic lists starting with a typedef, function-shaped parameters (`int (*)(int (I))`), and enums with negative constants in shadowed blocks match accurately. | When an operand's enumeration type is not statically known (not a named object) and two `_Generic` associations match, compilation is refused with `CXM-generic enumeration of the operand not known` (also affects valid expressions such as `&s.x`). Workarounds: on `default arm64`, bind to a named pointer first (`enum A *p = &s.x; _Generic(p, ...)`); across all backends, list only one of the enumeration types. |
| **Bounds checks & package path validation** | Trailing `T v[1]` accessed via pointer (`p->v[i]`) skips runtime bounds checks (does not make out-of-bounds access valid). Indexing outside a string literal is stopped at run time on `default x86_64` (commonly shell status `132` / `SIGILL` on Linux `x86_64`). Out-of-bounds traps terminate via `SIGILL` on default `Linux x86_64` (commonly shell status `132`) and exit status `125` under `--via-tape`. `cx pkg` validates package/module and lock-file paths. | A `pkgs/` entry under the package root that is a symbolic link is rejected. |

### Previously accepted -> now refused (stricter rejections)

| Construct | Previously (`v0.5.157`) | Now in `v0.5.158` | Reason / Replacement |
|---|---|---|---|
| `int *e = m[2];` on `int m[2][N]` (`default x86_64`) | Accepted | **Refused at compile time** | `default arm64` already refused it; `--via-tape` compiles it and stops the program with a bounds check message (exit code 125). Deliberate stricter handling of out-of-bounds 2D array row indexing; use `int (*end)[N] = m + 2;` without dereferencing. |
| Struct with a member of incomplete struct type (`struct S; struct W { int a; struct S s; };`, `default x86_64`) | Accepted | **Refused (`CXM-aggregate-layout incomplete-member`)** | Matches GCC and `default arm64`; complete `struct S` before embedding it by value or use a pointer `struct S *s;`. |
| Struct member row pointer with 4+ extents or row size > 2 GB (`default x86_64`) | Accepted with wrong struct size/layout | **Refused by name at compile time** | Prevents silent wrong record size and member offsets (up to 3 extents, including `char *(*w)[2][3]`, now work). |
| `__typeof__(array) *` inside `_Generic` (`default x86_64`) | Accepted; a matching association was silently passed over (`_Generic(&a, __typeof__(a) *: 1, default: 3)` gave `3`) | **Refused by name at compile time** | Not supported as a `_Generic` type name on `default x86_64`; write the type itself, `int (*)[3]`, which now matches. |
| `_Generic` over an enumeration of unknown origin matching two associations, including `&s.x` (`default arm64`) | Silently picked whichever matching association came first | **Refused (`CXM-generic enumeration of the operand not known`)** | Prevents silent wrong branch selection. Workarounds: on `default arm64`, bind to a named pointer (`enum A *p = &s.x; _Generic(p, ...)`); across all backends, list only one enumeration type. |
| Call of a name that a parameter or local variable hides (`int f(int fd, int write) { write(fd, "a", 1); ... }`, `default x86_64`) | Accepted; the call went to the hidden function | **Refused (`CXM-call-callee`)** | Not valid C, and GCC refuses it too; rename the parameter or variable. |
| Arithmetic on a conditional that mixes `void *` and a typed pointer (`(c ? v : p) + 2`, `default arm64`) | Accepted | **Refused at compile time** | The result has type `void *`, and arithmetic on `void *` is a GNU extension that `default arm64` and `--via-tape` refuse; write `(char *)(c ? v : p) + 2`. |
| `pkgs/` symbolic link under package root or invalid package/module/lock-file paths in `cx pkg` | Accepted | **Rejected** | Enforces package root and path-component validation. |

## Fixed known issues

- `KI-157-N1`, `KI-157-W1` (`install.ps1`), `KI-157-E1`, `KI-155-04d` (for 2 and 3 extents), `KI-155-13`, `KI-155-17`, and on `default x86_64` `KI-154-01` (still open on `default arm64`), `KI-155-N07`, `KI-155-N09` and `KI-156-X1`.
- Also fixed since `v0.5.157`: on `default x86_64` `KI-155-03g`, `KI-155-04c`, `KI-155-06`, `KI-155-10i2`, `KI-155-32d`, `KI-155-32g` and `KI-154-N2` (an out-of-bounds subscript of a global, member, pointed-to or two-dimensional array now stops the program); on `default arm64` `KI-153-20`, `KI-154-FP2`, `KI-155-10b` and `KI-155-11d`; on both default back ends `KI-155-03b`; on `default arm64` and `--via-tape` `KI-155-11c`; on all of them `KI-155-11a`.
- Wrong in `v0.5.154` and right in the public `v0.5.157` and in `v0.5.158`, now removed from the list: `KI-153-16`, `KI-154-OP1`, `KI-155-04b`, `KI-155-04e`, `KI-155-10a` and `KI-155-23`.

## Open known issues

### Silent wrong values and crashes

| ID | Affected versions | Scope | Summary | Workaround / Planned fix |
|---|---|---|---|---|
| `KI-158-01` | `v0.5.140-v0.5.158` (Linux from `v0.5.143`) | `default x86_64` only | Passing a `<math.h>` function to a host library (`dlopen`, Windows DLL) returns a wrong value (often `0`) without a diagnostic. Calls inside the program are right. | Pass a wrapper function of your own. Planned fix: `v0.5.159`. |
| `KI-158-02` | Through `v0.5.158` | Both backends, both architectures | Calling `mktime()` or `timegm()` with `tm_mon` outside `0..11` can be off by 1 to 4 days (for example, `tm_mon = 12` and `-1` with `tm_year = 100` are right, while `14` and `25` are 2 days late). | Normalize `tm_mon` into `0..11` (carrying years into `tm_year`) before calling `mktime()` / `timegm()`. Planned fix: `v0.5.159`. |
| `KI-158-03` | Through `v0.5.158` | `--via-tape` (`x86_64` & `arm64`) | A block-scope `static double` initialized from a block-scope constant that has a namesake at file scope gets the wrong value (a plain `static double g = 2.5;` is right). | Write `static double a; a = N;` instead of initializing in the declaration. Planned fix: `v0.5.159`. |
| `KI-158-04` | Through `v0.5.158` | `default arm64` and `--via-tape` (`x86_64` & `arm64`) | Hexadecimal float formatting (`%a`) produces wrong output when called via `vsnprintf`, through a function pointer, or with a format string chosen at run time. | On `default arm64`, call `snprintf`/`printf` directly with a literal format string. `--via-tape` refuses that form; on `x86_64` use the default backend. Planned fix: `v0.5.159`. |
| `KI-158-05` | `v0.5.100-v0.5.158` | `--via-tape` (`x86_64` & `arm64`) | `_Generic` on a callback without a prototype selects the wrong branch (fixed on `default x86_64` in `v0.5.158`). | Add a full prototype to the callback type. Planned fix: `v0.5.159`. |
| `KI-158-06` | Through `v0.5.158` | `default x86_64` | `_Generic` on the result of a call to a `long long` function, or on `(*row)[1]` with `long long (*row)[2]`, takes the `long` branch (`long long f(void); _Generic(f(), long: 1, long long: 2)` gives `1`; some forms previously refused in `v0.5.157` now take the wrong branch). | Assign the value to a `long long` variable before `_Generic`, or use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-158-07` | `v0.5.100-v0.5.158` | `default x86_64` | A user `typedef` named like a library type (such as `FILE`) produces a wrong result (fixed on `default arm64` in `v0.5.158`). | Avoid reusing standard library type names, or use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-158-08` | `v0.5.100-v0.5.158` | `default Linux arm64` | More than 64 MiB of static zero-initialized data (`.bss`) crashes at startup (`SIGSEGV`). | Allocate large buffers dynamically with `calloc()` / `malloc()`. Planned fix: `v0.5.159`. |
| `KI-158-09` | `v0.5.104-v0.5.158` | `default arm64` | A file-scope open `void *t[] = {...}` array crashes the compiler (`SIGSEGV`). | Give an explicit array bound or use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-158-10` | `v0.5.100-v0.5.158` | Default backends (`x86_64` & `arm64`) | `fread()` on a stream with file descriptor `>= 64` stops at the first short read instead of continuing until the requested count or EOF (pipes on low descriptors such as `fd 3` are right). | Loop `fread()` until count or EOF, or use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-158-11` | `v0.5.100-v0.5.158` | Default backends (`x86_64` & `arm64`) | `fgets()` at EOF or with size 1, `rewind()` clearing the error indicator, and stream marks on `fd >= 64` produce wrong results. | Use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-158-12` | `v0.5.100-v0.5.158` | `--via-tape` (`x86_64` & `arm64`) | A struct/enum tag or `typedef` name in one file can name the type of another file (fixed on `default x86_64` in `v0.5.158`). | Use distinct tag/`typedef` names across translation units. Planned fix: `v0.5.159`. |
| `KI-158-13` | `v0.5.100-v0.5.158` | `default arm64` (`getuid`), `default x86_64` (`__func__` element), both default backends (`__func__` in `_Generic`) | `getuid()` result type on `default arm64` and `__func__` in `sizeof`/`_Generic` on default backends give wrong types/sizes (`const` return and fnptr `const` forms fixed in `v0.5.158`). | Use `--via-tape` or avoid `_Generic` directly on `__func__`. Planned fix: `v0.5.159`. |
| `KI-158-14` | `v0.5.115-v0.5.158` | `default x86_64` | Two files each defining a `static` array through a `typedef` share one object instead of distinct file-scope objects. | Use distinct variable names or `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-158-15` | `v0.5.100-v0.5.158` | `default Windows arm64` | Generated Windows ARM64 unwind records omit epilog and end metadata. | None known. Planned fix: `v0.5.159`. |
| `KI-158-16` | `v0.5.149-v0.5.158` | `--via-tape` on `macOS x86_64` | A function with `...` parameters, named directly as an argument in a call through a function pointer, is refused (`CXM-sysv-variadic-callback`). | Store its address in a variable first and pass the variable. Planned fix: `v0.5.159`. |
| `KI-158-17` | `v0.5.157-v0.5.158` measured, earlier not measured | `default x86_64` | The value of `++x` on a `float` is not rounded to `float` when it is used at once (`double r = ++x;`); the stored value is right. | Write `++x; r = x;`. Planned fix: `v0.5.159`. |
| `KI-158-ENV1` | Through `v0.5.158` | Affected: default `Linux arm64` & default `macOS arm64` (only with constructors); `Linux --via-tape` (`x86_64` & `arm64`, with or without constructors); `Windows` (`x86_64` & `arm64`, default & `--via-tape`). Unaffected: default `Linux x86_64`, `macOS --via-tape`. | The optional third `envp` parameter of `main(int argc, char **argv, char **envp)` is not populated in the affected configurations (evidence: `Linux arm64` via QEMU, `Windows` via Linux test loader, `macOS` by source inspection). | Use `getenv()` for individual live variables (does not replace a startup `envp` snapshot), or POSIX `environ` on Unix targets. Planned fix: `v0.5.159`. |
| `KI-158-ENV2` | Through `v0.5.158` | Windows (`win/x86_64`, `win/arm64`, default & `--via-tape`) | The global `environ` array is not usable on Windows (found by source inspection; not run on native Windows). | Use `getenv()` for individual live environment variables on Windows (does not replace a startup `environ` snapshot). Planned fix: `v0.5.159`. |
| `KI-158-ENV3` | `v0.5.100-v0.5.158` | `default x86_64` (refused on `default arm64`) | A program that defines its own `environ` object gets wrong values. | Rename the program's variable or use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-157-L1` | Measured on `v0.5.157`; still open in `v0.5.158` | Default backend, Linux ELF64 | Generated Linux ELF64 executables reserve an extra 64 MiB zero-filled virtual address space region (not extra on-disk file size). | Use `--via-tape` on tested Linux `x86_64` targets if the extra virtual reservation is unacceptable. Planned fix: `v0.5.159`. |
| `KI-157-P1` | `v0.5.99-v0.5.158` | `default x86_64` | Some accesses through a file-scope pointer `p` to `double`, `float` or `_Bool` read or write a wrong value without a message: `*(i + p)`, `(p)[i]`, `*(p) = v`, `*(p) += v`, `(p)[i]++`, `++*p`, `--*p`, and for `_Bool` also `*(p + i) = v`. For `double` and `float`, `p[i]` and `*p = v` are refused (`CXM-global-ptr-unproven`); do not add parentheses to avoid that message. | Copy the pointer to a local variable first (`double *q = p; q[i]`), or use `--via-tape`. Planned fix: `v0.5.159`. |
| `KI-156-S1` | `v0.5.155-v0.5.158` | Default backends (`x86_64` & `arm64`) | Large non-overlapping block-scope arrays accumulate in the frame, exceeding the stack limit and crashing (`SIGSEGV`). | Allocate large buffers on the heap or use `--via-tape`. Planned fix: `v0.5.159`. |

### Compile-time refusals and other open issues

- Two `_Generic` associations that differ only in the enumeration type (such as `enum A *` and `enum B *`) are refused at compile time on `default x86_64` and `--via-tape` (both `x86_64` and `arm64`, unchanged from `v0.5.157`). Workaround: list only one of the enumeration types in `_Generic`, or on `default arm64` bind to a named pointer first (`enum A *p = &s.x; _Generic(p, ...)`).
- Compound assignment through a file-scope pointer to `double` is refused on `default x86_64`.
- Calling a `void` function in certain expression contexts is refused on `default x86_64` (planned fix `v0.5.159`).
- `const`-qualified pointer typedefs (`const Text`) in certain declarations are refused on `default arm64` (planned fix `v0.5.159`).
- See `release/known-issues-v0.5.158.md` for the complete list of remaining open known issues and workarounds.
- KI-162-01: under `#pragma cx safe`, a `case` or `default` label inside a loop of its `switch` can hide a read of a local variable that was not written: there is no `CXM-E293`. A use after move or release (`CXM-E294`, `CXM-E296`) on such a path is missed too, so freed memory can be read. Give the variable a value at its declaration, and keep `case` and `default` labels out of loops. Details: `release/known-issues-v0.5.158.md`.
- KI-162-02: a `.cx` file can reach a function that a `.cx` module does not export by declaring it by hand, and a declaration with the wrong type gives a wrong result without a message. Export the function and use `#pragma cx use`; do not declare it by hand. Details: `release/known-issues-v0.5.158.md`.

## Platform status (auto-generated from run 52070511633)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| linux-x86_64 | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
