# cx v0.5.155 Release Notes

- **Version**: `v0.5.155`
- **Pinned `cx-pkgs` commit**: `5f416af65fbc4a46f52bfb28a38e95b428dbe9c3`
- Release tag: `v0.5.155` -> `b55a6098419ccbb67f8a50af1b36d102cd515775`
- Release assets (six targets): `cx.com` (6388784 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-25T10:55:57.1850000Z; run 51773688557, attempt 1
- Final SHA-256 checksums: `cx.com` `53b0c903386020d6e99b7b4cb8415cff6d5faf86dff05c5a3b585acad0fad222`; `SHA256SUMS.txt` `ea9d4396a9e2316c634c8b077a2ddacfb9398663a29161ca7ba0f9019a7a907d`; `cx.com.prov.tsv` `dd58ebba7a5384bab1131963d44e00d8bfda1d0858b8b14de7992e33989b0f69`

## Who needs to recompile

Upgrading `cx` alone does not repair binaries already built by earlier
releases. Recompile and redeploy programs built with affected releases if they
fall into any of the following groups:

- **Windows x86_64 programs** (default backend, `v0.5.140-v0.5.154`, and
  `--via-tape` programs that take the address of string functions).
- **ARM64 programs** (default backend): programs with local/parameter function
  pointers named like C/POSIX library or system functions (`v0.5.91`,
  `v0.5.97-v0.5.116`, `v0.5.118-v0.5.154`; file-scope `static` from `v0.5.102`;
  `v0.5.117` was not published), or external objects sharing a runtime helper
  name (`v0.5.115-v0.5.154`, excluding `v0.5.117`).
- **x86_64 programs** (default backend, `v0.5.100-v0.5.154`, excluding
  `v0.5.117`) that use file-scope `extern` scalar declarations (such as
  `extern double x;`), file-scope scalar `typedef` globals (such as
  `typedef double D; D g;`), or `_Generic` on file-scope variables, as well as
  Linux `--via-tape` programs that declare `strtod`/`atof` without a header.

## Behavior changes

- `long double` constants with the `L` suffix (such as `1.5L`, `0.1L`, and
  `0x1.8p0L`) are now accepted on `--via-tape` Linux ARM64 and Windows ARM64,
  and constant comparisons such as `1.5L < 2.5L` are accepted on default Linux
  ARM64 (`KI-154-LD1`). Previously these were refused at compile time with
  `cx: CXM-m2-fp-uninitialized` and exit status 2.
- An `enum` without negative enumerators is now `unsigned int` on `--via-tape`
  and ARM64 (`KI-154-E1`).
- `__attribute__((aligned(N)))` placed after a `typedef` name (`KI-154-E4a`):
  on default x86_64, programs that previously compiled with a wrong layout
  value are now refused at compile time with `CXM-alignas typedef-alignment`
  (under `--via-tape`, the layout is now computed correctly, e.g. `48`).
  Workaround on default x86_64: place `__attribute__((aligned(N)))` between
  `}` and the `typedef` name.
- Calling the 13 string runtime functions (`strcat`, `strncat`, `strncpy`,
  `strchr`, `strrchr`, `strstr`, `strpbrk`, `strspn`, `strcspn`, `strncmp`,
  `strtok`, `memchr`, `memmove`) through a function pointer under `--via-tape`
  now passes arguments using the platform calling convention (on Windows
  x86_64, macOS x86_64, and Linux x86_64 with `dlopen`/`dlsym`; verified
  natively on Windows x86_64 and Windows ARM64; not verified on macOS x86_64).
  Using the address of these functions in a static initializer is still refused
  at compile time.
- Compile-time instruction count (`Valgrind Callgrind Ir` on a fixed Linux
  x86_64 source benchmark compared with v0.5.154): default backend +4.38%
  (`25,492,737,502` -> `26,608,665,452`) and `--via-tape` +4.00%
  (`21,875,098,870` -> `22,750,460,681`). Compile-time instruction count
  reduction is planned for v0.5.156.
- Deeply nested `_Generic` controlling expressions compile slower than in
  v0.5.154 (depth 8: ~0.2 s, depth 10: ~1.1 s, depth 11: ~3.2 s, depth 14:
  >12 s, compared with ~0.03 s in v0.5.154; generated values remain correct,
  and nesting inside association branches is unaffected). Workaround: store the
  inner `_Generic` result in a variable first. Fix planned for v0.5.156.
- `float` generic math macros on Linux x86_64 and Windows x86_64: programs that
  compiled and produced usable results in v0.5.154 now report missing symbols
  in v0.5.155 for 17 `float` math functions not yet provided by `cx-pkgs`
  (`fabsf`, `ceilf`, `floorf`, `roundf`, `truncf`, `copysignf`, `fmaxf`,
  `fminf`, `fmodf`, `ldexpf`, `expf`, `logf`, `log10f`, `sinf`, `cosf`,
  `tanf`, `powf`; `sqrtf` likewise if referenced without a definition).
  Workaround: use the `double` function in the `float` branch (for example
  `float: sin`). Completing these `float` math functions in `cx-pkgs` is
  planned for v0.5.156.

## Fixed in v0.5.155

### Compiler

- **Default Windows x86_64 calling imported functions (`write`, `read`, `lseek`, `open`, and 101 imported functions) through a function pointer:**
  Fixes the default Windows x86_64 security bug (`v0.5.140-v0.5.154` for
  `write`/`read`/`lseek`; `v0.5.154` for `open` with a mode) where calling an
  imported function through a function pointer passed a wrong third argument,
  allowing `write` to expose process memory, `read` to overwrite memory past
  the buffer, `lseek` to seek to the wrong position, and `open` with a mode to
  create files with wrong permissions. Verified natively on Windows x86_64 and
  Windows ARM64. **Windows programs built with an affected release must be
  recompiled after upgrading to v0.5.155.**
- **Default ARM64 function-pointer variable or parameter named like a system function (`KI-155-11f`):**
  Fixes the default ARM64 issue warned about on the v0.5.154 release page where
  calling a function-pointer variable or parameter whose name matches a C/POSIX
  library or system function and whose argument count matches that function
  (such as `unlink`, `remove`, `rename`, or `open`) could invoke the system
  function instead of the pointer, risking deletion or modification of user
  files (measured on default Linux ARM64 in `v0.5.91`, `v0.5.97-v0.5.116`, and
  `v0.5.118-v0.5.154`; file-scope `static` from `v0.5.102`; `v0.5.117` was not
  published). **ARM64 programs built with affected releases must be recompiled
  after upgrading to v0.5.155.**
- **Default ARM64 direct call of a returned function pointer (`pick()(1, 9)`, `KI-154-AC2b`):**
  Fixes default ARM64 argument passing and conversion when calling a returned
  function pointer directly (previously affected `v0.5.102-v0.5.154`; refused
  in `v0.5.100-v0.5.101`).
- **Default x86_64 file-scope non-`static` function pointer initialized to a `static` function (`P g = f`, `KI-154-OP4`):**
  Fixes silent miscompilation of file-scope non-`static` function-pointer
  variables initialized to a `static` function on both Windows x86_64 and
  Linux x86_64 programs that load host libraries (previously affected
  `v0.5.143-v0.5.154`; verified natively on Windows x86_64).
- **`--via-tape` calling 13 string runtime functions through a function pointer:**
  Fixes argument passing when calling `strcat`, `strncat`, `strncpy`, `strchr`,
  `strrchr`, `strstr`, `strpbrk`, `strspn`, `strcspn`, `strncmp`, `strtok`,
  `memchr`, or `memmove` through a function pointer under `--via-tape` on
  Windows x86_64, macOS x86_64, and Linux x86_64 with `dlopen`/`dlsym` by
  providing a platform-convention entry (static initializers with such
  addresses are still refused at compile time; verified natively on Windows
  x86_64 and Windows ARM64; macOS x86_64 not verified).
- **Non-negative `enum` signedness on `--via-tape` and ARM64 (`KI-154-E1`):**
  Fixes `enum` types without negative enumerators to be `unsigned int` on
  `--via-tape` and ARM64.
- **GNU/C extension fixes (`KI-154-E2`, `KI-154-E3`, `KI-154-E4a`, `KI-154-E4b`):**
  - Empty `case` ranges (`KI-154-E2`) and empty array initializers `int a[] = {}`
    with `sizeof` 0 (`KI-154-E3`): work correctly on default x86_64 and are
    accepted with correct results on both `--via-tape` architectures (default
    ARM64 still refuses them).
  - `__attribute__((aligned(N)))` after a `typedef` name (`KI-154-E4a`):
    `--via-tape` now computes the alignment/size correctly (e.g. `48`);
    default x86_64 now refuses with `CXM-alignas typedef-alignment` instead of
    producing a wrong value (workaround: place `aligned` between `}` and the
    `typedef` name).
  - Alignment attribute case `KI-154-E4b`: `--via-tape` now produces the
    correct value (`16`); default backends continue to refuse it.
- **Trailing backslash `\` line splicing in `//` comments (`KI-155-24b`):**
  Fixes `//` comment line continuation across a trailing backslash `\`.
- **ARM64 `long double` constants (`KI-154-LD1`):**
  Fixes compile-time refusal (`CXM-m2-fp-uninitialized`, exit 2) for
  `L`-suffixed `long double` constants on `--via-tape` Linux ARM64 and Windows
  ARM64, and for `long double` constant comparisons on default Linux ARM64.
- **Default ARM64 `snprintf` pointer and floating-point argument conversion:**
  Fixes default ARM64 pointer and floating-point argument conversion in
  `snprintf` calls.
- **Windows host `execl` refusal (`KI-154-WH1`):**
  Fixes the Windows host `execl` refusal carried over from v0.5.154.
- **Default ARM64 internal runtime calls invoking a user object with the same name:**
  Fixes default ARM64 runtime-library internal calls (`v0.5.115-v0.5.154`,
  excluding `v0.5.117`) where a program object sharing a runtime name could be
  called instead of the runtime helper (for example, `fclose()` invoking a
  program's `close` pointer on `v0.5.154`; `unlink` affected macOS only).
  **Affected ARM64 programs must be recompiled after upgrading to v0.5.155.**
- **Taking the address of a user function named `environ`:**
  Fixes calling a program-defined function named `environ` through its address on default ARM64 (it crashed in v0.5.154). Not fixed on default x86_64, where any call to such a function crashes, or on `--via-tape`, where a direct call is refused by the Tape parser and a call through its address crashes. Workaround: rename the function.
- **`--via-tape` `strtod`, `strtof`, and `atof` declared without a header:**
  Fixes `--via-tape` programs that declare `strtod`, `strtof`, or `atof`
  themselves without including a header: previously calling `strtod` or `atof`
  could overwrite the caller's local variables (for example `int k = 5; double a = strtod("1", 0);`
  corrupting `k` to `0`, affecting `v0.5.154` on Linux), and declaring `strtof`
  was refused on Linux (`CXM-tape-extern-proto`) or imported from
  `kernel32.dll` on Windows x86_64. Fixed on Linux x86_64, Linux ARM64, and
  Windows x86_64 (macOS still refuses `strtof` by name with
  `CXM-tape-unsupported symbol=strtof`). **Affected Linux `--via-tape` programs
  must be recompiled.**
- **Default x86_64 file-scope type loss family (`extern`, scalar `typedef` globals, `_Generic`, `KI-155-10d`):**
  Fixes silent wrong values (compiled without warning, e.g. producing `0`) on
  default x86_64 (`v0.5.100-v0.5.154`, excluding `v0.5.117`) for file-scope
  `extern` declarations (such as `extern double x;`), file-scope scalar
  `typedef` globals (such as `typedef double D; D g;` and `float`,
  `signed char`, `int8_t`), and `_Generic` on file-scope variables. **Affected
  x86_64 programs must be recompiled after upgrading to v0.5.155.**
- **`--via-tape` indirect-call fixes (3-commit bundle):**
  Fixes specific `--via-tape` indirect-call bugs (including compiler `SIGSEGV`
  on indirect calls of returned function-typedef pointers and targeted
  multi-level function-pointer call cases; deeper pointer forms that are still
  refused remain refused).
- **`--via-tape` dereferencing a pointer to an array of function pointers:**
  Fixed in v0.5.155: `--via-tape` crashed when a pointer to an array of
  function pointers was dereferenced (`(*r)[1](7, 3)`, `(**table)(7, 3)`,
  `(*table)[1](7, 3)`). Affected: `v0.5.116` and `v0.5.118-v0.5.154` (and
  `v0.5.103-v0.5.108` on `lnx/arm64` for `(**table)`). Verified on `lnx/x86_64`
  and on `lnx/arm64` under QEMU; compiled only for macOS and Windows.

### Bundled packages (`cx-pkgs` `5f416af6`)

- `mail.smtp` 0.1.2 (`#643`): refuse addresses that would inject another SMTP
  command.
- `sec.redact` 0.1.1 (`#644`): close credential shapes that previously passed
  through unredacted.
- `http.httpc` 0.11.2, `http.h2client` 0.1.1 (`#645`): harden HTTP response
  framing (last transfer coding, space before colon, and trailers).
- `p2p.gsub` 0.6.1 (`#650`): refuse to create a router when system randomness
  is unavailable.
- `p2p.lpnoise` 0.1.1, `p2p.host` 0.9.1, `cxemu` (`#642`): stop when the system
  has no randomness.

## Known issues

See [known-issues-v0.5.155.md](https://github.com/partnernetsoftware/cx/blob/main/release/known-issues-v0.5.155.md) for the complete
table carried over from v0.5.154 plus newly recorded items. The highest-impact
open issues (not fixed in v0.5.155; fixes planned for v0.5.156) are summarized
below:

1. **macOS variadic calls (`fprintf`/`vfprintf` with libSystem `FILE *`) and records with bit-fields (not fixed in v0.5.155; fix planned for v0.5.156):**
   **Text may be written into another file that is open.** On macOS (ARM64 and
   x86_64, `v0.5.144-v0.5.154`), if a program imports `fopen` from libSystem
   and passes that `FILE *` to `fprintf` (or `vfprintf` on macOS x86_64), the
   default backend sends the text to a wrong file descriptor while the intended
   file stays empty and `fprintf` still returns a positive count. Workaround:
   use `cx`'s own `fopen` rather than mixing a libSystem `FILE *` with `cx`'s
   `fprintf`.
2. **Linux multi-threaded heap, streams, and runtime tables can overwrite memory (not fixed in v0.5.155; fix planned for v0.5.156):**
   In Linux programs with multiple threads (including `pthread_create` and
   C-library-started callback threads), `malloc`/`calloc`/`realloc`/`free` have
   no lock and can corrupt free lists and overwrite memory belonging to another
   object; concurrent reads of a shared standard stream or concurrent updates
   to environment / exit-handler tables can read past buffers, crash, or lose
   handlers. Workaround: let only one thread call heap allocation functions
   (`malloc`, `calloc`, `realloc`, `free`, `fopen`, `strdup`, etc.) and avoid
   concurrent access to shared streams or environment/exit tables.
3. **`setjmp` return value after `longjmp` can overwrite memory (not fixed in v0.5.155; fix planned for v0.5.156):**
   In `v0.5.145-v0.5.154`, assigning, adding, or passing `setjmp(env)` directly
   (such as `a[i] = setjmp(env)`) can store the second return through a wrong
   address into another object. Workaround: initialize a new variable
   (`int r = setjmp(env);`) or use `setjmp(env)` alone in a condition
   (`if (setjmp(env) == 0)`).
4. **Huge heap allocation sizes (`malloc(SIZE_MAX)` / `realloc`), multi-threaded struct return (`KI-153-05`), and calls through a cast address (not fixed in v0.5.155; fix planned for v0.5.156):**
   Huge size arguments to `malloc`/`realloc` can wrap and overwrite heap
   memory; returning a struct by value across threads (`KI-153-05`) can
   overwrite another thread's result; calling through a cast function address
   can return a wrong value or crash. Workaround for `KI-153-05`: pass a
   pointer to the result object into the function instead of returning the
   struct by value (do not rely on `--via-tape` as a workaround).
5. **Large stack frames in a thread can write past the end of the thread stack (`KI-155-14`, not fixed in v0.5.155; fix planned for v0.5.156):**
   On the Linux default backend (`v0.5.149-v0.5.154`; macOS uses the same code
   and was not measured), a function with large local variables in a thread can
   write past the end of that thread's stack into other memory without a
   message. Workaround: give each thread its own static buffer, or pre-allocate
   the buffer on the main thread before starting worker threads (do not call
   `malloc` from worker threads while the Linux heap is unlocked).
6. **`raise()` and `abort()` in a thread can deliver signals to another thread (`KI-155-RA1`, not fixed in v0.5.155; fix planned for v0.5.156):**
   `raise(sig)` and `abort()` send the signal to the process rather than the
   calling thread; handlers can run on another thread, concurrent calls can
   coalesce, and `abort()` from a worker thread can exit with status 134
   instead of `WIFSIGNALED(SIGABRT)`.
7. **`--via-tape` library functions can call a program's external function pointer sharing a runtime name (not fixed in v0.5.155; fix planned for v0.5.156):**
   Programs built with `--via-tape` that define an external-linkage function
   pointer named like an internal runtime helper (measured: `close`, `lseek`,
   `unlink`) can intercept calls made inside `cx`'s library (e.g. `fclose`
   calling the program's `close` pointer instead of closing the descriptor).
   Workaround: rename the function pointer or give it `static` linkage.
8. **Default ARM64 known issues:**
   Includes default ARM64 unnamed bit-field union layout, 2D `void *` / `void **`
   matrix layout (`KI-154-FP3`), 2D function-pointer `sizeof *tab` (`KI-154-FP2`),
   and related ARM64 default-backend issues documented in
   [known-issues-v0.5.155.md](https://github.com/partnernetsoftware/cx/blob/main/release/known-issues-v0.5.155.md).
9. **Deeply nested `_Generic` controlling expressions compile slowly (not fixed in v0.5.155; fix planned for v0.5.156):**
   Nesting `_Generic` inside the controlling expression of another `_Generic`
   compiles slower than in v0.5.154 (8 levels: ~0.2 s, 10 levels: ~1.1 s,
   11 levels: ~3.2 s, 14 levels: >12 s vs ~0.03 s in v0.5.154). Generated
   values are unaffected, and nesting inside association branches is not
   affected. Workaround: bind the inner result to a variable before passing it
   to the outer `_Generic`.
10. **`float` generic math macros missing 17 `float` math symbols on Linux x86_64 and Windows x86_64 (not fixed in v0.5.155; planned for v0.5.156 in `cx-pkgs`):**
    Programs using `_Generic`-based `float` math macros that compiled and
    produced usable results in v0.5.154 now report missing symbols in v0.5.155
    for 17 `float` math functions (`fabsf`, `ceilf`, `floorf`, `roundf`,
    `truncf`, `copysignf`, `fmaxf`, `fminf`, `fmodf`, `ldexpf`, `expf`, `logf`,
    `log10f`, `sinf`, `cosf`, `tanf`, `powf`; `sqrtf` likewise if referenced
    without a definition). Workaround: dispatch the `float` branch to the
    `double` function (e.g. `float: sin`).
11. **Indirect calls through dereferenced function pointers (`(*p)(0)` family) (not fixed in v0.5.155; fix planned for v0.5.156):**
    Explicit dereference calls can crash at runtime: on default ARM64,
    `(*f)(x)` crashes when `f` returns a pointer; on default x86_64, calling
    through a struct member array element (`(*o->v[i])(x)`) crashes.
    Workaround: call directly without `*` (`f(x)`, `o->v[i](x)`) or load the
    function pointer into a local variable first and call `p(x)`.
12. **Windows `--via-tape` `gmtime` / `localtime` with years outside `int` range (not fixed in v0.5.155; fix planned for v0.5.156):**
    On Windows `--via-tape`, `gmtime` and `localtime` mishandle timestamps
    whose year exceeds the 32-bit `int` range.
13. **Remaining `_Generic` cases (`_Generic(1.0f, ...)` and function return values of type `long long` or `signed char`) (not fixed in v0.5.155; fix planned for v0.5.156):**
    `_Generic` can still select the wrong association for float literals such
    as `_Generic(1.0f, ...)` and for function calls returning `long long` or
    `signed char`. Workaround: bind the expression to a typed variable before
    passing it to `_Generic`.
14. **Other carried-over v0.5.154 known issues:**
    `strlen` unsigned (`KI-154-01`), ARM64 bit builtins (`KI-154-02`), >=16 MB
    stack frames on default ARM64 (`KI-154-03`), `__builtin_bswap16`/`htons`/`ntohs`
    promotion (`KI-154-04`), `__builtin_return_address(0)` with VLA on Windows
    `--via-tape` (`KI-154-05`), non-negative `enum` signedness on default
    x86_64 only (`KI-154-E1`; fixed on `--via-tape` and ARM64 in v0.5.155),
    `strtol` 32-bit truncation (`KI-154-AC3`), and stdin read-ahead loss on
    exit (`KI-154-ST1`).

## Development and verification

- Split `backend-split` into two 45-second shards (`0/2` and `1/2`, 966 total
  cells) with `min(8, nproc)` concurrency cap and failure timing/reason output.
- Enforced `no-test-shrink` policy gate.
- Enabled public-only manual `workflow_dispatch` on `lane/*` branches in
  `nightly-full.yml` and 12-shard host-sized nightly mutation workers.

## Items still missing real-host measurement

- Native Windows execution of the `v0.5.154` red baseline for the Windows
  x86_64 imported function-pointer bug to update the published Known issue
  advisory.
- Native macOS ARM64 execution of `fprintf` samples to update the macOS
  `fprintf` Known issue.
- Native macOS x86_64 verification of `--via-tape` 13-string-function indirect
  calls.
- Pre-freeze direct comparison of the freeze candidate on the reference host
  with a freeze receipt.
- Native Windows ARM64 runtime probes for items verified by cross-compilation
  or Windows x86_64 loader only.

## Release evidence

All six workflows passed on their first attempt on version branch commit `6e6ce40242eade90e48551f8fc0d320aaf627d1d`. Of 89 jobs, 83 ran and passed and six were skipped. These results precede the freeze commit and do not cover signing or verification of the published assets.

| Workflow | Run | Passed | Skipped |
| --- | --- | ---: | ---: |
| Compile instruction budget | [51766959208](https://github.com/partnernetsoftware/cx/actions/runs/51766959208) | 1 | 0 |
| CX APE Matrix & Release | [51766958989](https://github.com/partnernetsoftware/cx/actions/runs/51766958989) | 14 | 5 |
| CX Behavioural Gate (push/PR, 6 Native Targets) | [51766958943](https://github.com/partnernetsoftware/cx/actions/runs/51766958943) | 9 | 1 |
| Nightly full gates | [51766959408](https://github.com/partnernetsoftware/cx/actions/runs/51766959408) | 55 | 0 |
| Modsys P0 Bootstrap Gate (gcc & clang seed -> g1 -> g2 == g3) | [51766959086](https://github.com/partnernetsoftware/cx/actions/runs/51766959086) | 1 | 0 |
| Old Windows | [51766959078](https://github.com/partnernetsoftware/cx/actions/runs/51766959078) | 3 | 0 |

## Platform status (auto-generated from run 51766958943)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
