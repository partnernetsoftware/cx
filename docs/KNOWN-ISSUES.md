# cx Known Issues

Cumulative list of known issues in public cx releases. Each section names the affected
releases, the targets, a workaround and the release that fixes it. Releases from v0.5.98 on
also list their issues in `release/notes-v<VERSION>.md`; this file covers every release,
including v0.3.0 to v0.5.97, which have no notes file.

Evidence: release assets downloaded from GitHub and checked against `SHA256SUMS.txt`, then run
on Linux x86_64 (natively) and Linux arm64 (under QEMU). "Sampled" means not every release in
the range was run.

## 1. Same-name `static` across modules is merged (silent wrong value)

- **Affected:** every public release from v0.3.0 to v0.5.135. Measured on Linux x86_64:
  all of v0.5.100 to v0.5.135 (v0.5.117 has no asset), and sampled v0.3.0, v0.3.10, v0.4.6,
  v0.5.4, v0.5.12, v0.5.20, v0.5.28, v0.5.96 and v0.5.99. v0.5.42 and v0.5.49 crash while
  compiling such a program instead (no output binary).
- **Fixed in:** Fixed in v0.5.136.
- **What happens:** two modules joined with `#pragma cx use`, or a module and the main file,
  each define a `static` with the same name. The compiler keeps one definition instead of one
  per module, and every module calls or reads that one copy. No diagnostic is printed.

  ```c
  /* lib/ma.cx */                         /* lib/mb.cx */
  #pragma cx module ma                    #pragma cx module mb
  #pragma cx export ma_g                  #pragma cx export mb_g
  static int f(void) { return 1; }        static int f(void) { return 2; }
  int ma_g(void) { return f(); }          int mb_g(void) { return f(); }
  ```

  `ma_g()` and `mb_g()` both return 1 (v0.5.135, x86_64).

- **By construct and target:**

  | Construct | x86_64 | arm64 |
  |---|---|---|
  | `static` function | merged | merged |
  | `static` global variable | merged | refused at compile time from v0.5.130 (`incompatible or duplicate object definition`); merged in v0.5.100 |
  | `static` global pointer to a string | merged | refused at compile time from v0.5.130; merged in v0.5.100 |
  | function-local `static` inside same-name `static` functions | merged (one shared counter) | merged |
  | main file `static` vs module `static` of the same name | merged | merged |

  Which definition wins changed between releases: up to v0.5.107 the first definition is
  kept for variables, from v0.5.108 the last one. Do not rely on either.
- **Targets:** Linux x86_64 and Linux arm64 were run. macOS x86_64 and Windows x86_64 compile
  the same program with the same x86_64 back end; they are expected to behave like Linux
  x86_64 but were not run. macOS arm64 and Windows arm64 refuse the variable case like Linux
  arm64. `--via-tape` (v0.5.135) refuses the program (`CXM-tape-unsupported`).
- **Workaround:** give every `static` name a module prefix (`ma_f`, `mb_f`), so no two
  modules, and not the main file, share a `static` name.

## 2. x86_64 struct-member function pointer called with a struct pointer argument

- **Affected:** v0.5.135. Also refused (with `x86_64 codegen error`) by sampled older releases:
  v0.3.0, v0.3.10, v0.4.6, v0.5.4, v0.5.12, v0.5.20, v0.5.28, v0.5.42, v0.5.49, v0.5.96.
  v0.5.99 to v0.5.134 compile and run it correctly (v0.5.117 has no asset).
- **Fixed in:** Fixed in v0.5.136.
- **What happens:** the default x86_64 back end refuses `t.cb(&s)`, where `cb` is a struct
  member of type `int (*)(struct S *)`. v0.5.135 reports `CXM-fnptr-call`. The program is
  refused at compile time; no wrong value is produced.
- **Workaround:** copy the member into a local function-pointer variable and call that:
  `int (*cb)(struct S *) = t.cb; cb(&s);`.

## 3. Indirect `snprintf` calls

- **Affected:** listed in the notes of v0.5.133, v0.5.134 and v0.5.135.
- **Fixed in:** Fixed in v0.5.136 on the default back ends; `--via-tape`
  refuses the program instead.
- **What happens:** `snprintf` called through a function pointer (local, global, static or
  array element) did not get the direct-call fixes: for example `%hhd` of 300 printed `300`.
- **State in v0.5.136** (`tools/check-snprintf-fnptr.cx`): the default x86_64 and arm64 back ends
  format it byte-for-byte like a direct call (checked against gcc output); `--via-tape` cannot
  take the address of a builtin formatter and refuses the program with
  `CXM-tape-unsupported` (a compile error, not a wrong value).
- **Workaround:** call `snprintf` directly.

## 4. Argument count limits

- **Affected:** listed in the notes of v0.5.134 and v0.5.135.
- **Fixed in:** not yet fixed (documented limit).
- **What happens:** default back end regular calls and definitions support up to 24
  arguments. Struct-member function pointer calls support up to 24 on x86_64 (12 with the
  explicit native ABI) and 8 on arm64. Exceeding a limit fails at compile time (no silent
  wrong value). `--via-tape` supports up to 32.
- **Workaround:** pass extra arguments in a struct.
- **From v0.5.159:** Tape is the only back end and the limit is 127 arguments in one call on every
  target. It is the same for regular calls, calls through function pointers, and variadic calls,
  where the named arguments count too. A call with more is refused at compile time.

## 5. `cx_runv_timeout` ignores the limit and reports a signal death as 0 (silent wrong value)

- **Affected:** every public release from v0.3.0 to v0.5.135. Measured on Linux x86_64: all
  of them (v0.5.117 has no asset). Linux arm64 (QEMU): v0.5.118 to v0.5.135; v0.5.42 to
  v0.5.100 return -1 for both calls below, and v0.5.101 to v0.5.116 and v0.3.0 to v0.5.28
  refuse the program at compile time. `--via-tape` sampled on v0.5.125, v0.5.130, v0.5.135.
- **Fixed in:** Fixed in v0.5.136.
- **What happens:** the POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)`
  does not enforce `secs` (a hung child hangs the caller) and returns `(status >> 8) & 255`,
  so a child killed by a signal reads as a successful exit 0.

  ```c
  char *a1[] = {"/bin/sh", "-c", "kill -9 $$", 0};
  char *a2[] = {"/bin/sleep", "3", 0};
  char *out = 0; size_t n = 0;
  int rs = cx_runv_timeout(a1, 5, &out, &n);   /* 0, expected 137 */
  int rt = cx_runv_timeout(a2, 1, &out, &n);   /* 0 after 3 s, expected 124 after 1 s */
  ```

  In v0.5.136 a signal death returns 128+N, and at the limit the
  child's process group gets SIGTERM, then SIGKILL, and the call returns 124.
- **Targets:** Linux x86_64 and Linux arm64 were run. macOS x86_64 and macOS arm64 use the
  same POSIX code and were not run. Windows has its own implementation, which honours the
  limit, and is not affected.
- **Workaround:** do not trust a 0 from `cx_runv_timeout`. Wrapping the child in `timeout(1)`
  bounds the time, but if `timeout` itself (or the shell running it) is killed by a signal the
  call still reads 0. Either spawn the child yourself with `fork`/`execvp`/`waitpid` and check
  `WIFSIGNALED(status)` (and enforce the limit with `alarm` or a `kill` from the parent), or
  have the child print a final marker line and treat a 0 without that marker as a failure.

## 6. Trailing member array bounds check differs between arm64 and x86_64

- **Affected:** listed in the notes of v0.5.134 and v0.5.135; `--via-tape` up to v0.5.144.
- **Fixed in:** Fixed in v0.5.145.
- **What happened:** the arm64 default back end trapped (`SIGTRAP`) on an out-of-bounds access
  through a C89 flexible-array struct hack such as `char s[1]`, and `--via-tape` died with a bare
  `SIGSEGV` on every target; x86_64 does not check.
- **Now:** a struct's trailing member array of one element (`char s[1]`) or zero elements
  (GNU `char s[0]`) is indexed like a flexible array member, without a bounds check, on
  `--via-tape` and the arm64 default back end. Any other member array is still checked: a
  trailing `char s[2]` traps. A failing `--via-tape` check (bounds, stack or arena) prints
  `cx: <reason> at <file>:<line>` and exits with status 125. The x86_64 default back end refuses
  `s[0]` by name (`CXM-array-extent`).
  For an out-of-bounds access, Tape writes `cx: bounds check failed at <file>:<line>` to stderr and exits with status 125; legacy Linux x86_64 raises `SIGILL` (shell status 132).
- **Workaround (older releases):** declare the trailing member as a C99 flexible array member,
  `char s[];`.

## 7. ARM64 2048-function limit (`v0.5.135`)

- **Affected**: `v0.5.135` on ARM64 targets (`lnx/arm64`, `osx/arm64`, `win/arm64`).
- **Symptom**: Programs with more than 2048 functions are rejected at compile time.
- **Status**: Fixed in `v0.5.136` (`05458c22`).

## 8. x86_64 `MAX_CODE` 2 MiB overflow (`v0.5.135`)

- **Affected**: `v0.5.135` on x86_64 targets.
- **Symptom**: Large x86_64 translation units exceeding the 2 MiB `MAX_CODE` buffer overflow and crash with `SIGSEGV`.
- **Status**: Fixed in `v0.5.136` (`MAX_CODE` raised to 4 MiB).

## 9. macOS 26 Intel Mach-O `__TEXT` `rwx` rejection

- **Affected**: All active public releases through `v0.5.136` on Intel Macs running macOS 26.
- **Symptom**: `osx/x86_64` binaries and `cx.com` fail to launch (`Abort trap: 6`) because `dyld` rejects Mach-O `__TEXT` segments marked `rwx`.
- **Status**: Tracked for `v0.5.137`.

## 10. Unsized array initializer miscounted (silent wrong size)

- Affected: x86_64 in all public releases up to and including `v0.5.136`; arm64 starting from `v0.5.115` (`--via-tape` is not affected).
- Detail: Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137.
- Workaround: Specify the explicit array length or build with `--via-tape`.
- Status: tracked for `v0.5.137`.

## 11. `win/x86_64 --via-tape` UCRT import stub argument register mapping (silent wrong value)

- Affected: public releases with `win/x86_64 --via-tape` prior to `v0.5.137`.
- Symptom: UCRT import stubs map argument registers incorrectly under `--via-tape` on `win/x86_64` (for example, `calloc` does not zero-initialize memory and `_write` returns `-1`).
- Workaround: Build `win/x86_64` targets without `--via-tape` (default backend).
- Status: tracked for `v0.5.137`.

## 12. Legacy x86_64 backend `sizeof(T) % 8 != 0` struct copy/indexing uses `slots * 8` stride (silent wrong value)

- Affected: public releases up to and including `v0.5.136` (legacy x86_64 backend).
- Symptom: Initializing a struct from another (`struct T a = src;`) or indexing an array of `struct T` computes stride as `slots * 8` instead of `sizeof(T)`, silently reading wrong elements whenever `sizeof(T) % 8 != 0`.
- Workaround: Pad `struct T` to a multiple of 8 bytes, use explicit `memcpy`, or index via `char *` pointer arithmetic.
- Status: tracked for `v0.5.137`.

## 13. Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) in a single function (silent wrong value)

- Affected: public releases up to and including `v0.5.136` (legacy x86_64 and arm64 backends).
- Symptom: When a single function contains more than 64 `goto` statements or more than 32 labels, excess `goto` statements or labels are silently skipped without a diagnostic.
- Workaround: Split large functions so each function stays within 64 `goto` statements and 32 labels.
- Status: tracked for `v0.5.137`.

## 14. Default x86_64 backend drops row type on 2D/3D arrays used as values (`sizeof *m` / `m + 1`, silent wrong value / crash)

- Affected: confirmed on `v0.5.136`, `v0.5.130`, and `v0.5.120` (default x86_64 backend; `sizeof(*m)` evaluates to `4` instead of `12` for `int m[2][3]`); earlier public releases untested, may be affected.
- Symptom: When a 2D/3D array is used as a value on the default x86_64 backend, its row type is lost, causing `sizeof *m` and `m + 1` to produce wrong values and potentially crash.
- Workaround: Use explicit element indexing (`m[i][j]`) or build with `--via-tape`.
- Status: tracked for `v0.5.137`.

## 15. Array length with cast treated as VLA and negative length accepted

- Affected: confirmed on `v0.5.136`; earlier public releases (`v0.5.130`, `v0.5.120`, and earlier) untested for the full cast/negative-length matrix, may be affected.
- Symptom: An array length containing a cast (e.g., `(int)N`) is treated as a VLA instead of an integer constant expression, and negative array lengths can be accepted.
- Workaround: Use plain integer constant expressions without casts for array lengths and ensure lengths are positive.
- Status: tracked for `v0.5.137`.

## 16. Structures passed by value through function pointers with `--via-tape` on Windows x86_64

- **Affected:** `--via-tape -b win/x86_64`. The default back end does not have this limit.
- **Fixed in:** v0.5.159.
- **What happens:** one call through a pointer whose structure copies, together with the
  temporaries of the expression, need more than 16 KiB of stack is refused
  (`CXM-win64-fnptr`). A structure of more than about 16,300 bytes can be refused, depending
  on those temporaries.
- **Workaround:** pass a pointer to the structure, or build with the default back end (up to v0.5.158).
- **From v0.5.159:** the 16 KiB limit is gone. Calls with structures of up to 300,000 bytes were
  tested. `--via-tape` has no effect up to v0.5.162 and is refused from v0.5.163: leave it out.

## 17. A declaration that lists several functions is refused

- **Affected:** measured on v0.5.153: the default back ends for Linux x86_64, Windows x86_64 and
  Linux arm64; `--via-tape` for the last form only.
- **Fixed in:** v0.5.159 for the first four forms; the last form is not yet fixed.
- **What happens:** one declaration that names several functions can be refused at compile time:

  | Form | Default x86_64 | Default arm64 | `--via-tape` |
  |---|---|---|---|
  | `extern int f(int), g(int);` | compiles | refused | compiles |
  | `int f(int), g(int);` at file scope | refused | refused | compiles |
  | `static int f(int), g(int);` | refused | refused | compiles |
  | `int f(int), g(int);` inside a function | refused | compiles | compiles |
  | `int v, f(int);`, a variable and a function | refused | refused | refused |

- **Workaround:** declare each function on its own.
- **From v0.5.159:** the first four forms compile on every target. A declaration at file scope that
  names both a variable and a function, such as `int v, f(int);`, is still refused at compile time.
  Declare them separately.

## 18. `--via-tape` limits the structures in one variable argument list

- **Affected:** `--via-tape` on every target. The default back end does not have this limit.
- **Fixed in:** v0.5.159.
- **What happens:** a call that passes structures through `...` is refused
  (`CXM-variadic-record`) when their copies, together with the temporaries of the expression,
  need more than 4,088 bytes.
- **Workaround:** pass a pointer to the structure, or use the default back end (up to v0.5.158).
- **From v0.5.159:** the 4,088-byte limit is gone. Calls with structures of up to 300,000 bytes were
  tested. `--via-tape` has no effect up to v0.5.162 and is refused from v0.5.163: leave it out.
