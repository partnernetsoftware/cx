# cx v0.5.159 Release Notes

- **Version**: `v0.5.159`
- **Pinned `cx-pkgs` commit**: `418220c9e9ff36ab5103cff44400d020cec7c282` (`std.lock.tsv`)
- Release tag: `v0.5.159` -> `d151e68ac220f68bb4b6acfb3ca72826822e1c9c`
- Release assets (six targets): `cx.com` (6483280 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-29T18:39:40.1060000Z; run 52587584472, attempt 1
- Final SHA-256 checksums: `cx.com` `84609d8369c8f65d3ebaf68fb0d813dd10e0b454bf128003655c0ae47b0a6fed`; `SHA256SUMS.txt` `cd610bf7acc17c7b7e95f1a736387faefebfd3192c3d4be06bc0f8d3f998d7e9`; `cx.com.prov.tsv` `0818caeedd70ec64ea4d1124f7c62c6919208d3ce15b10ed853a5d4014c4f4cf`

## Who needs to recompile

Upgrading `cx` alone does not repair binaries already built by earlier
releases. Recompile and redeploy programs built with affected releases if they
were affected by any of the silent wrong values or crashes fixed in `v0.5.159`
(see "Fixed known issues" below), or if they rely on the Tape back end now
serving as the default across all six targets.

## Compiler performance

- **Static initializer packing and ELF data mapping (`2724a0b1`, `d94d48f6`)**:
  Large static initializer tables are packed into data pages instead of being
  emitted at startup, eliminating startup stalls and shrinking output files.
- **Name pool and hash lookup (`bbcf2138`, `29847e44`)**: Assembler label/fix
  names are stored in a unified string pool and program symbols are looked up
  by hash rather than linear scan.
- **Compile instruction count and memory usage (`845169fa`, Run `52565991384`; the freeze commit has the same compiler sources)**:
  - Self-compile (`TAPE_BUILD_IR`): `11,743,706,095` instructions vs `16,047,742,893` in `v0.5.158` (`-26.82%`); minor page faults `5,295` vs `9,711` (`-45.47%`).
  - Fixed sources (`COMPILE_IR_ABS`, Cachegrind): `lnx/x86_64` `17,133,846,267` (`-4.64%` against the recorded ceiling), `lnx/arm64` `15,566,024,804` (`-7.11%`).
  - Tool/bench compile IR (`COMPILE_IR`): `bench/fib.c` `-54.96%`, `bench/count-errors.cx` `-6.89%`, `bench/count-triggers.cx` `-10.57%`, `tools/check-cross-gen.cx` `-21.87%`.

Three commits raised a limit on the number of instructions that the compiler executes, for a time. All three raises ended before this release; the limits in force are the ones from before, or lower.

- `114fef7b`: compiling the fixed sources with Tape, Linux x86_64 and ARM64. Ended by `60e263f0`.
- `37c743f3`: the same limit, when Tape began to compile the compiler itself. Ended by `9d9208b0`.
- `f6dab3793`: building with Tape against the previous public release, 8% more in place of 5%. Ended by `9d9208b0`, back at 5%.

## Added

- **60 C99 standard library functions (`b2945430`)** (and C99 7.1.4p2 self-declared library functions without including headers):
  - `<math.h>` (58): `acosf`, `asinf`, `atanf`, `acosh`, `acoshf`, `asinh`, `asinhf`, `atanh`, `atanhf`, `coshf`, `sinhf`, `tanhf`, `exp2`, `exp2f`, `expm1`, `expm1f`, `ldexpf`, `log10f`, `log1p`, `log1pf`, `log2`, `log2f`, `cbrtf`, `erf`, `erff`, `erfc`, `erfcf`, `lgamma`, `lgammaf`, `tgamma`, `tgammaf`, `nearbyint`, `nearbyintf`, `rint`, `rintf`, `lrint`, `lrintf`, `llrint`, `llrintf`, `lround`, `lroundf`, `llround`, `llroundf`, `remainder`, `remainderf`, `remquo`, `remquof`, `copysignf`, `nan`, `nanf`, `nextafter`, `nextafterf`, `nexttoward`, `nexttowardf`, `fdim`, `fdimf`, `fma`, `fmaf`
  - `<string.h>` (2): `strcoll`, `strxfrm`
- **C99 6.10.3.4p2 preprocessor macro expansion (`4c747a87`)**: A macro name met in its own expansion stays unexpanded, also after it has gone through an argument of another macro.
- **Wide format specifiers**: `%ls` / `%lc` support in the `printf` family.
- **Attributes and assembler names**: Attributes and assembler names that `--via-tape` previously refused are now accepted (`d3a19954`).

## Behavioral changes

Starting with `v0.5.159`, all six targets (`lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, `osx/arm64`, `win/x86_64`, `win/arm64`) use the Tape back end by default, and the legacy back ends have been removed.

Compared with `v0.5.158`, the following user-visible behaviors change.

### Previously accepted -> now refused (stricter rejections)

| Construct | Previously (`v0.5.158`) | Now in `v0.5.159` | Reason / Replacement |
|---|---|---|---|
| Raw `__syscall6` on Windows and macOS | Accepted | **Refused** (`CXM-unimplemented-builtin` on Windows; `CXM-tape-unsupported` with `unsupported Darwin operation or ABI` on macOS) | Raw Linux syscall numbers are not portable to Windows or macOS; use the `std` `sys.*` modules instead. |
| Floating-point arguments to `__syscall6` | Accepted | **Refused (`CXM-fp-arg-unknown`)** | Syscall registers carry integer operands only; pass integer arguments. |
| Functions placed in `.init_array` via section attribute | Accepted, but the function never ran | **Refused (`CXM-tape-section-unsupported`)** | Use `__attribute__((constructor))`, which is supported across targets. |
| Out-of-range values in contexts requiring a constant expression (such as an array length `(int)1e20`) | Accepted on the three x86_64 targets (silently yielded `0` on `lnx/x86_64`); already refused on the three arm64 targets | **Refused (`CXM-constant-range`)** | Prevents silent wrong values in constant-expression contexts; keep constant values within the target type range. |
| Two definitions of the same structure or union tag in one scope | Accepted on the x86_64 targets, refused on the arm64 targets | **Refused (`CXM-record-redefinition`)** on every target | C99 6.7.2.3 allows one definition. A header without an include guard that is included twice is the usual cause: add a guard or `#pragma once`. |
| Incompatible `no_split_stack` and VLA arena combinations | Accepted | **Refused (`CXM-tape-no-split-stack`)** | Avoid combining `no_split_stack` with VLAs that require the VLA arena. |
| Unprototyped or ABI-incompatible macOS `#pragma cx import` | Accepted (could silently miscompile) | **Refused (`CXM-import-abi`, `CXM-import-no-proto`, `CXM-import-target`)** | Provide an explicit, ABI-compatible prototype for imported `libSystem` functions on macOS. |
| Mismatched `extern` library prototypes | Accepted | **Refused (`CXM-tape-extern-proto`)** | Common legacy redeclarations (unprototyped `malloc`/`strcpy`, `long`/`long long`, `const`, `char *`/`void *`) remain accepted; fix genuinely incompatible library prototypes. |
| Unsupported POSIX calls on Windows (`kill`, `getdents64`, `CXM-signal-no-native`) | Accepted on `win/x86_64` only (compiled into stubs returning `-1` at run time); `win/arm64` already refused it | **Refused at compile time** | Fails fast instead of silently returning `-1` at run time. (`dup2` is supported on Windows.) |
| Wide format specifiers `%ls`, `%lc`, `%l[` in the `scanf` family | Accepted, but stored wrong values (for example `sscanf` reading `"ab"` gave `25185` for the first character instead of `97`) | **Refused at compile time** | Prevents silent wrong values from unimplemented wide `scanf` conversions. Read with `%s` and a width that fits the buffer, such as `char s[64]` with `%63s`, then convert the characters. |

- A static or global object with `__attribute__((aligned(N)))`, N above 4096, is refused at compile time on every target (`CXM-tape-alignment`). v0.5.158 compiled such a program but did not align the object: on Linux, an object with `aligned(8192)` stood at a multiple of 8 or 16 only. Alignments up to 4096 are now kept. Workaround for more: take a larger buffer and round a pointer up at run time.
- A zero-length array with `section(".text")` is refused at compile time on every target (`invalid data record or data limit`). v0.5.158 accepted it on the three x86_64 targets and refused it on arm64. Without the section attribute it works.

### Runtime diagnostics, ABI layout, exit status, and compiler footprint

- **Windows callbacks without explicit `ms_abi` accepted**: On Windows targets (`win/x86_64`, `win/arm64`), passing a plain C function pointer as a callback without an explicit `ms_abi` attribute is no longer refused at compile time (checked natively in run `52469341146`, with the earlier candidate `f583abb3`).
- **Windows unnamed bit-field union layout follows MSVC**: On Windows targets (`win/x86_64`, `win/arm64`), unions containing unnamed bit-fields now follow the MSVC ABI layout (previously followed MinGW layout on the `v0.5.158` legacy back ends).
- **`long double` on `win/x86_64`**: programs that the default back end of `v0.5.158` refused now compile: a function that returns `long double`, static data of type `long double`, and a `long double` format literal. Arithmetic keeps the 64-bit mantissa that `LDBL_MANT_DIG` states: `(2^53 + 1) - 2^53` gives `1`. Checked natively on windows-2025 in run `52474933744`, with the earlier candidate `0aa17832`; static data and precision again in run `52565991310`, with candidate `845169fa`.
- Two files that declare a structure with the same tag but different members, and pass it to each other through a function, have undefined behaviour (C99 6.2.7). v0.5.158 refused such programs on the three arm64 targets, and on the three x86_64 targets when the structure was the result of the function. v0.5.159 accepts them on all six targets without a message; cx does not check that the two declarations agree. An `extern` object declared with such an unlike structure is refused on all six targets; v0.5.158 refused it only on the three arm64 targets.
- An initializer can have at most 256 levels of braces inside each other. A deeper one is refused at compile time. v0.5.158 accepted more by default (3000 levels were tried on x86_64). C99 asks for 63 levels of nested structures; Clang stops at 256 brackets by default.
- Large local objects of all active calls together can use at most 16 MiB on every target. A program that needs more is refused, or stops with `arena limit exceeded`. A larger `ulimit -s` does not help.
- **Function argument limit (`127`)**: The argument limit is now `127` on every target.
- **Runtime bounds-check exit status (`125` with `file:line`)**: Runtime array bounds violations exit with status `125` and print the source file and line to `stderr` (previously exit status `132` / `SIGILL`).
- **Linux stack overflow exit status (`125` with one-line message)**: On Linux, stack overflow now prints a single diagnostic line and exits with status `125` (previously `SIGSEGV` / exit status `139`).
- **Basename-only runtime abort messages (without directory)**: Under normal compilation, runtime `stack`, `bounds`, `arena`, and `switch` abort messages print only the source filename and line number, omitting the directory path so identical sources produce byte-identical binaries and do not leak build directories. Rebuild with `--check` if full source paths are needed.
- **Compiler binary size**: `cx.com` was `6,920,176` bytes in `v0.5.158` and is about `6,470,000` bytes in `v0.5.159` (about `6.5%` smaller).
- **Programs that include `<math.h>` take longer to compile than in v0.5.158, and can be larger**: a small program that calls `sqrt`, `sin` and `printf` compiled in about 27 ms instead of 21 ms on Linux x86_64, and its file was 53 KB instead of 47 KB. `cx -run` of the same program after a change of its source took about 28 ms instead of 23 ms. The results are the same. The cause is the larger C99 math library; an improvement was planned for v0.5.160, but it is not in that release. A small program without `<math.h>` got faster: about 5.5 ms instead of 8.5 ms, and its file was 6.5 KB instead of 29 KB.

## Removed options

With the legacy back ends removed in `v0.5.159`, the following compiler options and environment variables have been removed:

- CLI options (stop with a message explaining why): `--legacy-codegen`, `--count-fd3`, `--count-l4-dyn`
- Environment variables (stop with the same message): `CX_COUNT`, `CX_COUNT_L4_DYN`, and `CX_MUTATION_BACKEND` when it is `--legacy-codegen`; other values of `CX_MUTATION_BACKEND` are ignored

## Fixed known issues

The known-issues list of v0.5.158 has 168 rows. All of them were checked again for this release:

- 167 rows are fixed: none of them gives a wrong result without a message any more. In three rows a part of the programs is refused or stopped with a message instead: more than 16 MiB of local objects (KI-154-03), very many structures passed by value through a pointer from `dlsym` (KI-155-01d), and `%ls`, `%lc` and `%l[` in the `scanf` family (KI-155-29). All other examples give the right result. Linux x86_64 results come from native runs. Linux ARM64 examples ran under QEMU, and the test suite of cx also ran natively. macOS and Windows rows were checked natively, or on Linux for faults of the compiler itself. The known-issues document names the run or the head for each row.
- KI-158-56 is withdrawn. Its example did not set `SA_RESTORER`, which Linux on x86_64 needs. With the flag set, v0.5.158 and v0.5.159 both give the right result.

Some of the faults that could give a wrong result without a message:

- `strlen`, `__builtin_bswap32` and `__builtin_ctz` used directly in arithmetic on ARM64 (KI-154-01, KI-154-02)
- a macro that names itself and is passed to another macro was expanded again (KI-155-12c)
- large structures passed by value through a pointer from `dlsym` (KI-155-01d)
- the sign of `NAN` (KI-155-21a)
- constants such as `F_SETLK` and `SO_BROADCAST` had their Linux values on macOS x86_64 and Windows x86_64 (KI-158-39)
- static data above 32 MiB on macOS ARM64 (KI-158-63)

## Open known issues

- On macOS, a program run with `--check` that is ended by a `SIGSEGV` or `SIGBUS` which another process sent can be reported as `invalid-access`, `null-dereference` or `bus-error`, although it made no invalid access. On ARM64 it can then exit with status 120 instead of ending by the signal. Programs that run without `--check` are not affected. The check that causes it was added in v0.5.159 (KI-159-01). **Fixed in v0.5.161: upgrade `cx` and compile the program again.**
- **KI-161-01**: One declaration names several functions and starts with the `constructor` or `destructor` attribute, for example `__attribute__((constructor)) void f(void), g(void);`: only the first function runs, with no message. Declare each function in a declaration of its own. Details: `release/known-issues-v0.5.159.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- **KI-161-03**: A function returns a pointer to an array, and one of its parameters declares an enumeration constant or a structure tag with a name that the array bound also uses: the bound takes the parameter name instead of the outer one, with no message. Rename the constant or tag in the parameter, or declare the array type first with `typedef`. Details: `release/known-issues-v0.5.159.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- KI-160-03: a module without an export list has an enumeration constant with the name of a function of the program: `p = name` gets the value of the constant without a message, and a call through that pointer can crash. Rename one of the two. Details: `release/known-issues-v0.5.159.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.**
- **KI-161-04**: A program uses a module that gives it a function (for example `fb`) and defines its own `static` function `fb` below the first call: calls above the definition run the module function while calls below run the program's own function, with no message. Declare the function above its first use (`static int fb(void);`). Details: `release/known-issues-v0.5.159.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again. Some uses are now refused; see `release/notes-v0.5.162.md`.**
- **KI-161-05**: A function prototype outside a function that takes an incomplete structure or union by value (defined below) is refused with `Tape parser stopped near`. Define the structure or union above the prototype. Details: `release/known-issues-v0.5.159.md`. **Fixed in v0.5.162: upgrade `cx` and compile the program again.**
- On Windows x86_64 and ARM64, after `dup2` puts a file on descriptor 0 or 1, a child process that the program then starts can fail to use it: the child's output does not reach the file, or the child cannot read its input. In the native test a child's error output on descriptor 2 did reach the file. Workaround: declare `void _set_app_type(int);` and call `_set_app_type(1)` at the start of `main`. This was measured for descriptor 1 on both targets, not for descriptor 0 (KI-159-02). **Fixed in v0.5.160: upgrade `cx` and compile the program again.**
- When a program starts threads through the operating system (`CreateThread`, `pthread_create`, or its own `clone` code) and two of them use large local arrays (about 4096 bytes and more) at the same time, the values can be wrong without any message. The same can happen between coroutines in one thread. On Linux such a program can also stop with the message `cx: missing execution context` or `cx: large locals of another stack are in use`. Workaround on Windows and macOS: take these buffers from `malloc` (KI-159-03). **Fixed in v0.5.160: upgrade `cx` and compile the program again.** KI-159-03 also affects v0.5.158 with `--via-tape`.
- When a program imports single functions of modules, some uses can be wrong without any message (KI-159-04). This also affects v0.5.158; the second case also affects earlier releases. **Fixed in v0.5.160: upgrade `cx` and compile the program again.** Two cases:
  - Two modules define functions with the same names, and the program takes one from each (`#pragma cx use a::add` and `#pragma cx use b::sub`): a call can reach the function of the other module. Workaround: give the functions different names in the modules.
  - A function is imported under another name (`#pragma cx use a::add as g`): other uses of the word `add` in the program, such as a local variable or a structure field, are also read as `g`. Workaround: import it without `as`.
- **KI-159-05**: When a module and the file that uses it, or two modules, include the same header of the program (not one of the C library), a structure or union from that header cannot be passed, returned or copied by value between them: the compiler refuses the program. Pass a pointer instead.

C features that cx v0.5.159 refuses at compile time, as v0.5.158 did:

- an array index written in front of the array, such as `i[p]`; write `p[i]`
- `_Thread_local`
- the headers `<complex.h>`, `<tgmath.h>` and `<pthread.h>`
- `wprintf`
- KI-162-01: under `#pragma cx safe`, a `case` or `default` label inside a loop of its `switch` can hide a read of a local variable that was not written: there is no `CXM-E293`. A use after move or release (`CXM-E294`, `CXM-E296`) on such a path is missed too, so freed memory can be read. Give the variable a value at its declaration, and keep `case` and `default` labels out of loops. Details: `release/known-issues-v0.5.159.md`.
- KI-162-02: a `.cx` file can reach a function that a `.cx` module does not export by declaring it by hand, and a declaration with the wrong type gives a wrong result without a message. Export the function and use `#pragma cx use`; do not declare it by hand. Details: `release/known-issues-v0.5.159.md`.

The new limits of this release are listed under "Behavioral changes": alignment above 4096 bytes, a zero-length array in `.text`, 256 levels of braces in an initializer, and 16 MiB for the local objects of all active calls. A call through a pointer from `dlsym` that passes very many structures by value, for example 12 structures of 24 bytes, stops with exit status 125 and a message; the default back ends of v0.5.158 refused it at compile time.

## Deprecated option

`--via-tape` has no effect now, because Tape is the only back end. v0.5.159 still accepts it, so old scripts work. Please remove it from your scripts; a later release will refuse it.

## Platform status (auto-generated from run 52565991310)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| plan-matrix | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |

This is attempt 2 of the run, at commit `845169fa`; `bb3658fa` on the version branch has the same tree. In attempt 1 the job `windows-arm64` failed: the sign of `0.0 / 0.0` in the reference program depends on the machine, and the result of `cx` was the same in both. The test no longer compares that sign on Windows.
