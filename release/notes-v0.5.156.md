# cx v0.5.156 Release Notes

- **Version**: `v0.5.156`
- **Pinned `cx-pkgs` commit**: `af455e8838e8da67d7f70b3d3fb77cfb982cee05`
- Release tag: `v0.5.156` -> `25a101549931dc3bedc19ebbaa80ba42b387b4fb`
- Release assets (six targets): `cx.com` (6630416 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-26T06:44:39.2510000Z; run 51908545194, attempt 1
- Final SHA-256 checksums: `cx.com` `ff8385341cb0205536c743e0a5ed88c4b8c9c9f977e229909f44180bdb589b48`; `SHA256SUMS.txt` `ca63c5fff35e73aa7a7367997c002d9dbd5301307a584547970b66bf8370ef69`; `cx.com.prov.tsv` `7698500b11b747e643e24072fdb80e5468d5e773230c3a548a775d00362f075c`

## Who needs to recompile

Upgrading `cx` alone does not repair binaries already built by earlier
releases. Recompile and redeploy programs built with v0.5.155 or earlier if
they are affected by any of the following fixes:

- **Multi-threaded Linux programs** using heap allocation (`malloc`, `calloc`,
  `realloc`, `free`), shared standard streams, environment/exit-handler tables,
  large stack frames (`KI-155-14`), struct-by-value returns on default x86_64
  (`KI-153-05`), or `raise()`/`abort()` (`KI-155-RA1`).
- **Programs using `setjmp` in assignments** (`r = setjmp(jb)`,
  `if ((r = setjmp(jb)) == 0)`, `a = b = setjmp(jb)`) on default ARM64 or
  `--via-tape`, or huge heap allocation sizes (`malloc(SIZE_MAX)` / `realloc`).
- **Default Windows x86_64 programs** calling `ftell`/`fseek` on redirected
  `stdout` (`KI-155-WS2`), or programs using `gmtime`/`localtime` with years
  outside the 32-bit `int` range.
- **Default x86_64 programs using explicit-dereference function-pointer calls**
  (`(*p)(0)` family, including `(*o->v[i])(x)`) or `--via-tape` programs with
  external objects sharing runtime helper names.

## Behavior changes and new compile-time refusals

- **Computed-address lvalues assigned from `setjmp(env)` (new compile-time refusal, `KI-155-28a`, `KI-155-N03`):**
  Writing `a[i] = setjmp(jb)`, `*p = setjmp(jb)`, `s.b = setjmp(jb)`, or
  `ps->b = setjmp(jb)` is now refused cleanly at compile time across all
  backends with a named diagnostic and workaround hint instead of writing
  through a wrong address or crashing. Workaround: use a standalone condition
  (`if (setjmp(jb) == 0)`), which is standard ISO C99; initializing a local
  variable (`int r = setjmp(jb);`) and named scalar assignments
  (`r = setjmp(jb)`) are supported as `cx` extensions (not strict ISO C99).
- **Single-precision `<math.h>` functions on Linux x86_64, Linux ARM64, and Windows x86_64:**
  17 single-precision `<math.h>` functions (`fabsf`..`powf`, `sqrtf`) are now
  provided, allowing programs and `_Generic` math dispatch using them to
  compile and link cleanly.

## Fixed in v0.5.156

| ID | Summary | Affected targets |
| --- | --- | --- |
| KI-155-14 | Large stack frames in threads writing past stack end | Default Linux |
| KI-155-RA1 | `raise()` / `abort()` in threads targeting process instead of thread | Linux |
| KI-153-05 | Concurrent struct-by-value returns overwriting another thread's result | Default x86_64 |
| KI-155-28a / N03 | `setjmp(env)` in named scalar assignments / computed-address lvalues | Default x86_64/ARM64, `--via-tape` x86_64/ARM64 |
| KI-155-WS2 | `ftell` / `fseek` on redirected `stdout` dropping buffered output | Default Windows x86_64 |
| KI-155-ST2..ST6 | `stdio` multi-`ungetc`, Linux/macOS append position, `fdopen` mode, read-only write (macOS/Win x64), `fflush` input stream | Per item below |

### Compiler

- **Linux multi-threaded heap, streams, runtime tables, large stack frames, and thread-directed `raise`/`abort` (`KI-155-14`, `KI-155-RA1`):**
  Adds locking for `malloc`/`calloc`/`realloc`/`free`, shared standard streams,
  and environment/exit-handler tables in multi-threaded Linux programs; adds
  stack-probe handling for large stack frames in threads (`KI-155-14`); fixes
  `raise()` and `abort()` to target the calling thread rather than the whole
  process (`KI-155-RA1`); and fixes `stdio` edge cases: multi-`ungetc`
  pushback, append-mode stream position on Linux and macOS, `fdopen` invalid
  mode rejection, read-only stream write rejection on macOS and Windows x86_64
  (Linux x86_64 already matched GCC; Linux ARM64 was not separately tested),
  and `fflush` on input streams (without claiming POSIX-identical input-stream
  `fflush` semantics on Windows).
- **Default Windows x86_64 `ftell`/`fseek` on redirected `stdout` (`KI-155-WS2`):**
  Fixes silent loss of buffered output when calling `ftell` or `fseek` on a
  redirected `stdout` on the default Windows x86_64 backend.
- **Default ARM64 2D `void *` tables:**
  Fixes 2D `void *` tables on the default ARM64 backend, where local tables
  could crash, `sizeof` could return wrong values, and subscripted accesses
  were refused.
- **Huge heap allocation sizes (`malloc`, `calloc`, `realloc`):**
  Fixes size wrap-around on huge allocation requests (such as `malloc(SIZE_MAX)`
  and `realloc(old, SIZE_MAX)`): `malloc` and `calloc` now return `NULL`
  instead of a small block, and `realloc` returns `NULL` while leaving the
  existing allocation intact.
- **`setjmp` return value in named scalar assignments (`KI-155-28a`, `KI-155-N03`):**
  Fixes `setjmp(env)` in named scalar assignments (`r = setjmp(jb)`,
  `if ((r = setjmp(jb)) == 0)`, `a = b = setjmp(jb)`, supported as a `cx`
  extension beyond ISO C99) across default x86_64, default ARM64, and
  `--via-tape` x86_64/ARM64 so the second return after `longjmp` no longer
  silently yields `0`.
- **Multi-threaded struct return by value (`KI-153-05`):**
  Fixes concurrent struct-by-value returns across threads on default x86_64 so
  one thread's return value no longer overwrites another thread's result.
- **Default x86_64 indirect calls through dereferenced function pointers (`(*p)(0)` family):**
  Fixes crashes and wrong code on explicit-dereference indirect calls on
  default x86_64, including calls through struct-member array elements
  `(*o->v[i])(x)` (default ARM64 remains unchanged from v0.5.155; see
  `KI-155-13` under Known issues below).
- **Default x86_64 deeply nested `_Generic` controlling expressions compile-time slowdown:**
  Fixes exponential compile-time slowdown on default x86_64 when `_Generic`
  expressions are nested inside the controlling expression of another
  `_Generic` (depths 8-14), restoring fast compile times without changing
  generated values.
- **`--via-tape` runtime-library name isolation:**
  Fixes `--via-tape` library internal calls so external-linkage program objects
  sharing runtime helper names (such as `close`, `lseek`, `unlink`) no longer
  intercept calls made inside `cx`'s runtime library.
- **`--via-tape` calls into mapped / self-generated code:**
  Fixes `--via-tape` indirect calls targeting runtime-mapped executable code
  buffers.
- **Default x86_64 `environ` / `static` shadowing and nested function-pointer index crash:**
  Fixes default x86_64 symbol shadowing for `environ` and `static` objects, and
  fixes the default x86_64 segmentation fault on nested function-pointer
  indexing.
- **Pointer/array stride calculation:**
  Fixes stride calculation edge cases in pointer and array indexing.
- **Single-precision `<math.h>` functions (`fabsf`..`powf` and `sqrtf`):**
  Adds 17 single-precision `<math.h>` functions on Linux x86_64, Linux ARM64,
  and Windows x86_64.
- **Compile-time instruction count (`Valgrind Callgrind Ir`) reductions:**
  Reduces compiler instruction count (measured in Callgrind Ir instructions,
  not native wall-clock time) via three preprocessor/compiler fast-path
  optimizations plus a punctuation-token preprocessor fast path.

### Standard library and bundled packages (`cx-pkgs`)

- **`gmtime` / `localtime` calendar year range:**
  Fixes `gmtime` and `localtime` handling of timestamps whose calendar year
  falls outside the 32-bit `int` range (including Windows `--via-tape`).

## Known issues

See [known-issues-v0.5.156.md](known-issues-v0.5.156.md) for the complete
table. Open high-impact items remaining in v0.5.156 (planned for v0.5.157):

1. **Default x86_64 direct dereference of `c ? p : (void *)0` reads/writes only 1 byte (measured on Linux x86_64: loads/subscripts `v0.5.100-v0.5.155`, stores `v0.5.116-v0.5.155`, `sizeof *` wrong size `v0.5.111-v0.5.155`, `v0.5.117` not measured; carried over to v0.5.156, not re-verified across the same table; top-priority fix planned for v0.5.157):**
   On the default x86_64 backend, when `(void *)0` (including a custom `NULL`
   macro expanding to `((void *)0)`; `cx`'s own `NULL` is not affected) is the
   third operand of a conditional expression and the result is used directly
   with `*`, `[]`, or `sizeof *` (for example `*(c ? p : (void *)0)`), the
   compiler treats the pointed-to element as 1 byte without warning, silently
   producing truncated/wrong loads and stores. Workaround: write `c ? p : 0` or
   store the conditional result into a pointer variable of the same type
   (`T *q = c ? p : (void *)0;`) before dereferencing (accessing only when
   non-null).
2. **Default Linux x86_64 direct indexing or stepping of `environ` (`environ[i]`, `environ++`; measured `v0.3.0-v0.5.155` across 95 public releases and separately on v0.5.156 frozen source; planned for v0.5.157):**
   On the default Linux x86_64 backend, indexing or advancing `environ` directly
   (`environ[i]`, `*(environ + i)`, `environ++`, `environ += i`, `p - environ`)
   treats `environ` as a pointer to bytes instead of `char **`, silently
   producing wrong values or crashing (`sizeof **environ` gives `8` instead of
   `1`, `_Generic(environ, char **: 1, default: 0)` gives `0`, and `environ[i][j]`
   is refused; `getenv`/`setenv`/`unsetenv` are unaffected; not a regression in
   v0.5.156). Separately, a compiler built from the frozen v0.5.156 source gave
   the right result on Linux ARM64 in QEMU (not native hardware; earlier
   releases were not run for ARM64) for the tested loop, `environ[0]`,
   `environ + 1`, `sizeof`, and `_Generic` forms; macOS and Windows x86_64 are
   unverified. Workaround: copy `char **e = environ;` first and use `e` in the
   loop (measured `v0.5.99-v0.5.155`; re-copy after `setenv`/`unsetenv`/`putenv`),
   or build with `--via-tape` (from `v0.5.116`).
3. **Default x86_64 integer constant-expression precedence (`KI-156-C1`; measured on `lnx/x86_64` `v0.5.100-v0.5.155`, `v0.5.117` not measured, and a v0.5.156 source build; planned for v0.5.157):**
   On the default x86_64 backend, integer constant expressions evaluate `==`,
   `!=`, `<`, `>`, `<=`, `>=`, `&&`, and `||` left-to-right at a single
   precedence (`&`, `^`, `|` next to comparisons are also affected), silently
   producing wrong run-time values (`v0.5.103-v0.5.155`; `1 | 2 == 2`
   `v0.5.131-v0.5.155`), undersized arrays (risking out-of-bounds writes), and
   both false `_Static_assert` failures (`v0.5.100-v0.5.155`) and false
   `_Static_assert` passes (`v0.5.103-v0.5.155` / `v0.5.118-v0.5.155`).
   Run-time expressions and `#if` are unaffected; `mac/x86_64` and
   `win/x86_64` were not run (same backend). Workaround: put every comparison
   in parentheses (measured on `lnx/x86_64` `v0.5.118-v0.5.155` and the
   v0.5.156 source build for `enum`, static initializers, and `_Static_assert`;
   suggested, not measured, for array sizes, bit-field widths, and `case`
   labels), or build with `--via-tape` (measured right on the v0.5.156 source
   build only; older releases not measured).
4. **Windows `stdio` remaining `cx` defects (12 net new `oracle-diff-baseline.tsv` rows: 3 `cx` defects below + 9 system-library differences; `KI-155-WS2` is fixed in v0.5.156, and `KI-155-WS1` matches native Windows UCRT and has no baseline row):**
   - `KI-155-WS3` (default Windows x86_64): `popen(cmd, mode)` fails to execute
     the requested command (no workaround verified on native Windows; avoid
     `popen` on default Windows x86_64).
   - `KI-155-WS4` (Windows ARM64): after `fseek` on an append stream (`"a"`)
     and a write, `ftell` returns a wrong position although file contents are
     correct (workaround: `fseek(f, 0, SEEK_END)` after write, unverified on
     native Windows).
   - `KI-155-WS5` (Windows ARM64): `fputc`/`fputs`/`fwrite` on a read-only
     stream (`"r"`) report success instead of an error (workaround: track stream
     mode in the caller, unverified on native Windows).
5. **macOS `fprintf`/`vfprintf` with a libSystem `FILE *`, and macOS variadic calls / records with bit-fields (planned for v0.5.157):**
   - **Text may be written into another file that is open.** On macOS default
     backend (ARM64 and x86_64, measured `v0.5.144-v0.5.154`; carried over to
     v0.5.155 and v0.5.156, unverified), importing `fopen` from libSystem and
     passing that `FILE *` to `fprintf` (or `vfprintf` on macOS x86_64) sends
     output to a wrong file descriptor while the intended file stays empty and
     `fprintf` still returns a positive count. Under `--via-tape` on both macOS
     targets (measured `v0.5.143-v0.5.154`; carried over to v0.5.155 and
     v0.5.156, unverified), output is dropped and `-1` is returned. Workaround:
     use `cx`'s own `fopen` rather than passing a libSystem `FILE *` to `cx`'s
     `fprintf`.
   - Separate macOS variadic-call and bit-field record layout issues remain
     open. All macOS measurements above were obtained under a Linux Mach-O
     loader / QEMU and were not verified on native macOS.
6. **`--via-tape` compile-time limitations observed in v0.5.155 (`KI-155-TL1`, `KI-155-TL2`):**
   - `KI-155-TL1`: K&R old-style function definitions (`static int f(a) int a; { return a; }`)
     are refused at compile time (measured on `lnx/x86_64`; suggested
     workaround: use ANSI/ISO C prototype definitions).
   - `KI-155-TL2`: taking the address of `dlsym` itself (`p = dlsym`, `&dlsym`)
     is refused at compile time on targets with `dlsym` (measured on
     `lnx/x86_64`; suggested workaround: call `dlsym` directly or via a static
     wrapper function).
7. **Default ARM64 indirect calls through `(*f)(...)` returning a pointer (`KI-155-13`, v0.5.102-v0.5.156, v0.5.117 not measured; planned for v0.5.157):**
   On the default Linux ARM64 backend, calling a function pointer that returns
   a pointer via explicit dereference `(*f)(...)` causes a segmentation fault
   (for the tested default Linux ARM64 forms, calls returning `int` via
   `(*f)(...)`, `(**f)(...)`, and `(*tab[i])(...)` worked normally).
   Workaround (for the tested default Linux ARM64 forms): call directly without
   `*` (`f(...)`) or build with `--via-tape`.
8. **Function-pointer `_Generic` selection on default x86_64 and default ARM64 (`KI-155-17`, extended to v0.5.155 and v0.5.156; planned for v0.5.157):**
   - On default x86_64 (`v0.5.100-v0.5.156`, `v0.5.117` not measured),
     `_Generic` picks the wrong association for pointers to functions (for
     example, `void (*o)(int) = 0; _Generic(o, void (*)(int): 1, default: 2)`
     evaluates to `2` instead of `1`). Workaround: `--via-tape` works for
     tested plain function-pointer variable/pointer forms (not verified as a
     blanket workaround for unrelated derived or step forms).
   - On default ARM64 (measured `FP`: `v0.5.102-v0.5.155`, `FP*`:
     `v0.5.103-v0.5.155`, `v0.5.117` not measured; carried over with the same
     forms to v0.5.156), `_Generic` picks the wrong association when matching
     via a function-pointer `typedef`. Workaround: write the expanded
     function-pointer type directly in the `_Generic` association (measured
     from `v0.5.104`), or use `--via-tape` for tested plain forms (measured
     from `v0.5.116` for `FP` and `v0.5.137` for `FP*`; not verified for
     unrelated derived or step forms).
9. **Large disjoint block-scoped local arrays on default backends (measured in v0.5.155 and v0.5.156; earlier releases unverified; planned for v0.5.157):**
   On the default x86_64 and default ARM64 backends, non-overlapping block
   scopes are each assigned separate stack slots rather than sharing stack
   space (unlike GCC). When their combined size exceeds the tested 8 MiB Linux
   stack limit, the program crashes with a segmentation fault. In the tested
   over-limit v0.5.155 forms, a function could happen to run only when the
   large arrays were completely unused and the function made no calls; touching
   the arrays or making a call also crashed in v0.5.155. Workaround: build with
   `--via-tape` (all 7 tested forms pass on `lnx/x86_64` and `lnx/arm64`).
   Suggested workarounds (unverified): use `static` storage (only where shared,
   non-reentrant/non-thread-safe state is acceptable), use `malloc`, or split
   the blocks into separate functions so peak stack frames are not held
   simultaneously.
10. **Other deferred items (planned for v0.5.157):**
   Cross-file same-name `typedef` isolation and remaining carried-over items
   documented in [known-issues-v0.5.156.md](known-issues-v0.5.156.md).

## Verification and CI notes

- Added a cumulative absolute `compile-ir` guard (`<= +1.0%` cumulative
  instruction count over the fixed post-thread baseline) and final ratio check.
- Added `cx` output SHA256 verification for `oracle-diff-baseline.tsv`: new
  baseline entries require a SHA256 digest (after two identical native runs);
  only the 26 grandfathered rows may omit it.
- Expanded sharding and parallelism for CI verification (20 nightly mutation
  shards, sharded `tape-parity` with 2048-case capacity, parallel seed build).
- On a development candidate commit, the first run of the `linux-arm64`
  compile-time ratio check was red (`+1.22%`) because the default backend got
  faster (native `--via-tape` median `-0.07%`); it was approved after review
  with the ceiling unchanged, and the freeze candidate will be judged by its
  own run results.

## Platform status (auto-generated from run 51899731541)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| windows-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
