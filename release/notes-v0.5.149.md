# cx v0.5.149 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.149`
- **Pinned `cx-pkgs` commit**: `b03ff8ee8830679db8a0e577d469fe4370a685d2`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Fixed In

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| On the default x86_64 backend, calling an inline-declared function-pointer parameter returning `double` or `float` (for example `double g(double (*f)(double))`) could silently return a wrong value. Verified workaround on affected releases: compile with `--via-tape` (v0.5.116 and v0.5.118–v0.5.148). | Linux x86_64: v0.5.10, v0.5.30, v0.5.91, v0.5.100–v0.5.116, v0.5.118–v0.5.148 (mixed-parameter form also v0.5.96–v0.5.99); Linux ARM64 (QEMU): v0.5.134 | v0.5.149 |
| On the default x86_64 backend, `float`-returning function pointers passed with a structure argument, via a function typedef (`typedef float FN(double); FN *cb`), or stored in a structure passed by value could silently return a wrong value. | Linux x86_64: v0.5.91, v0.5.100–v0.5.116, v0.5.118–v0.5.148 (struct-by-value from v0.5.106); Linux ARM64 (QEMU): v0.5.102–v0.5.103; Windows x86_64 default (emulated): callback parameter form wrong in v0.5.102–v0.5.116 and v0.5.135–v0.5.148 (compile-refused in v0.5.118–v0.5.134) | v0.5.149 |
| On the default x86_64 and ARM64 backends, structure-member function pointers (`s.h(x)` / `p->h(x)`) and ternary callee expressions (`(k ? f : g)(x)`) dropped return and argument type conversions, including integer-to-floating conversions on the call result. | Linux x86_64: v0.5.99–v0.5.116, v0.5.118–v0.5.148; Linux ARM64 (QEMU): v0.5.102–v0.5.116, v0.5.118–v0.5.134 | v0.5.149 |
| Passing a floating-point argument to a function declared without a prototype and defined in a separate source file could pass raw bits instead of converting. | Linux x86_64 default: v0.5.10, v0.5.30, v0.5.91, v0.5.116, v0.5.118–v0.5.148; Tape: x86_64 v0.5.10, v0.5.30, v0.5.91, v0.5.116, v0.5.118; ARM64 (QEMU) v0.5.116, v0.5.118 | v0.5.149 |
| On the default x86_64 and ARM64 backends, assigning or returning a floating-point value as an integer without a cast, calling through a visible prototype before definition, calling named function-pointer variables/parameters with argument conversions, and passing floating-point arguments to libc/builtin/syscall functions could pass raw floating-point bits or skip `_Bool` / `uint64_t` / integer conversions. | Linux x86_64: v0.5.10, v0.5.30, v0.5.91, v0.5.96–v0.5.116, v0.5.118–v0.5.148 (prototype-first from v0.5.99); Linux ARM64 (QEMU): typedef local/param v0.5.134–v0.5.148 | v0.5.149 |
| On the default x86_64 backend, calling a function returning signed `long` or `long long` with an unsigned argument expression (`unsigned`, `unsigned long`, or cast to `(unsigned char)`, `(unsigned short)`, or `(_Bool)`) caused the return value to be treated as unsigned when converted to or compared with floating-point. | Linux x86_64 default: v0.5.100–v0.5.116, v0.5.118–v0.5.148 (not observed on ARM64) | v0.5.149 |
| On the default Windows x86_64 backend, calling a function pointer (static, local, assigned, or structure-member) with a structure or other non-scalar parameter before a `float` parameter passed `0.0f` for the `float`. | Windows x86_64 default (emulated): v0.5.140–v0.5.148 (all pointer forms) | v0.5.149 |
| On the default x86_64 backend, calling a structure-member function pointer taking an opaque structure pointer or `enum` `typedef` parameter was refused at compile time. | Published releases through v0.5.148 | v0.5.149 |
| On the default x86_64 backend, incrementing or decrementing a `static` or global `float` (`static float g = 4; g++;`) produced a wrong value; converting an `unsigned long` parameter, structure member or dereferenced pointer with bit 63 set to `double` or comparing it with `double` treated it as signed; initializing a `static float` or `static double` directly with `9223372036854775808ULL` flipped the sign. | Linux x86_64 default: `static`/global `float` `++`/`--` v0.5.103–v0.5.116, v0.5.118–v0.5.148; `unsigned long` to `double` v0.5.98–v0.5.116, v0.5.118–v0.5.148; `static` `9223372036854775808ULL` v0.5.100–v0.5.116, v0.5.118–v0.5.148 | v0.5.149 |
| On the default x86_64 backend, return narrowing (`unsigned f(void) { return g; }`), narrow parameters as right-hand operands (`3 + p`, `1 > p`), assigning or stepping narrow/`_Bool` parameters, assignment expression result narrowing (`i = *(&c) = n`, `(u = val) + 1`, `++(unsigned)-1`), and `++`/`--` on 4- or 8-byte integer `typedef` parameters (stepping by 8 instead of 1) could produce wrong values. | Linux x86_64 default: return narrowing v0.5.10, v0.5.30, v0.5.91, v0.5.96–v0.5.116, v0.5.118–v0.5.148; narrow right-hand operand v0.5.10, v0.5.30, v0.5.91, v0.5.96–v0.5.97, v0.5.108–v0.5.116, v0.5.118–v0.5.148; narrow/`_Bool` parameter assign/step and `typedef` parameter `++`/`--` v0.5.100–v0.5.116, v0.5.118–v0.5.148 | v0.5.149 |
| On the default x86_64 backend, modifying a signed `int` parameter via compound assignment (`+=`, `*=`, `/=`, `|=`, `^=`) to a negative value lost sign extension when widened to 64-bit, converted to `double`, or used as a negative array index `m[p]` (causing wrong values or crashes); storing directly through `*&x = v` (for example `*&s.c = 300`) wrote 8 bytes regardless of target type and overwrote adjacent memory. | Linux x86_64 default: `int` parameter compound assignment v0.5.112–v0.5.116, v0.5.118–v0.5.148; `*&x = v` 8-byte store v0.5.100–v0.5.116, v0.5.118–v0.5.148 | v0.5.149 |
| On the default ARM64 backend, returning an `unsigned int` or `long` value outside `short` range from a `short` function did not narrow before returning; a ternary expression `c ? 9223372036854775808ULL : b` mixing `uint64_t` and `_Bool` dropped unsignedness; prototyped function-type parameters (`int cb(float)`) or cast calls (`((int (*)(float))p)(x)`) dropped cross-precision and integer/boolean conversions. | Linux ARM64 (QEMU): `short` return v0.5.91, v0.5.96–v0.5.116, v0.5.118–v0.5.148; `uint64_t`/`_Bool` ternary v0.5.98–v0.5.102, v0.5.111–v0.5.116, v0.5.118–v0.5.148; cross-precision callbacks v0.5.134–v0.5.148 | v0.5.149 |
| With `--via-tape`, passing a `float` or `double` directly to a declared integer, pointer or `_Bool` parameter (including libc and builtin wrappers) could pass raw floating-point bits instead of converting. | Linux x86_64 Tape: v0.5.10, v0.5.30, v0.5.91, v0.5.96–v0.5.98, v0.5.116, v0.5.118–v0.5.148; Linux ARM64 (QEMU) Tape: v0.5.116, v0.5.118–v0.5.148 | v0.5.149 |
| With `--via-tape`, `fprintf` with field-width or precision padding (for example `fprintf(f, "%6d", 1)`) could crash or corrupt output. | Linux x86_64 and Linux ARM64 (QEMU) `--via-tape`: v0.5.148; Windows x86_64 (emulated) `--via-tape`: v0.5.140, v0.5.142, v0.5.144–v0.5.148 | v0.5.149 |
| On Windows, `sys.fs`'s `sy_fstat` could report an incorrect `st_mtime` when `TZ` differed from the system time zone, and `localtime`, `mktime` and `sy_local_fmt` on the default backend could use UTC when `TZ` was unset. | Published releases through v0.5.148 | v0.5.149 |
| On Linux ARM64 with the default backend (QEMU), local function-pointer calls with a `register float v` or `float (v)` parameter passed `0.0f` when given a `double` literal. | v0.5.135–v0.5.148 (v0.5.134 affected plain `float`, `const float` and `double` too) | v0.5.149 |

## Behaviour changes

- **Tape performance**: dense `switch` statements lower to O(1) PIC jump tables across ELF, Mach-O, PE64 and CXTB; Tape expression-stack scanning skips non-push lines and multi-unit CX builds reuse Tape prelude state.
- **Default x86_64 `int` parameter call speed**: calls with `int` parameters can be slower than in v0.5.148 (`fib` +14%, `qsort` +4%, `sieve` +3% instructions; `hash` and `matmul` unchanged); an improvement is planned for v0.5.150.
- **Unknown build target rejection**: unknown `--target` / `-b` values are explicitly refused instead of falling back.

## Known issues

- **Tape calls to machine code generated at run time**: on Linux x86_64, programs built with `--via-tape` in v0.5.148 and v0.5.149 can return silently wrong results when calling machine code generated at run time through a function pointer. Workaround: build programs that make these calls with the default backend instead. A Tape fix is planned for v0.5.150.
- **Remaining rare default-backend edge cases (planned for v0.5.150)**:
  - Default x86_64: calling `((int (*)(_Bool))p)(0.5)` returns `0` instead of `1`; inside a `for` loop, assigning `((ULL_const - i) % 2) >> 1` to a `_Bool` can give a wrong value (since v0.5.111); a user global variable sharing the name of a built-in constant (such as `int F_OK = 99;`) silently reads the built-in constant (`0`) instead of the variable (observed on v0.5.111 and v0.5.148; workaround: rename the variable or use `--via-tape`); using a ternary expression directly as an `if`/`while`/`?:` condition when the selected arm is a 64-bit integer `0` and the else arm is an integer comparison can take the wrong branch (observed on v0.5.148; workaround: use `!!` or `--via-tape`).
  - Default ARM64: passing a `float` through an unprototyped function pointer `int cb()` to a function expecting `double` gives a wrong value; calling a function pointer returned via a pointer `typedef` (for example `typedef int (*K)(..., float); K pick(int); pick(1)(..., 0.5)`) drops the trailing `float` conversion.
  - For the unprototyped ARM64 callback receiving a `float`, the verified workaround is to compile with `--via-tape` (v0.5.116, v0.5.118–v0.5.149).
- **Tape named refusals for floating-point arguments on 13 libc functions**: `--via-tape` explicitly refuses floating-point arguments to the following 13 libc/system functions rather than silently passing raw bits: `fgets`, `fstat`, `fsync`, `getcwd`, `inet_ntop`, `inet_pton`, `isblank`, `openat`, `qsort`, `raise`, `setenv`, `setpgid`, `unlinkat`.
- **Linux ARM64 default `dup2(fd, fd)`**: on Linux ARM64 with the default backend, `dup2(fd, fd)` with equal descriptors lowers to `dup3` and returns `-1` (`EINVAL`) instead of `fd` (and `EBADF` for an invalid descriptor; observed on v0.5.101–v0.5.116, v0.5.118–v0.5.148; workaround: guard with `if (a != b) dup2(a, b);` or use `--via-tape`).
- **Rare callback parameter syntax edge cases (planned for v0.5.150)**:
  - Default ARM64 silent wrong value: In Linux ARM64 tests under QEMU, calls through a function pointer passed a `double` argument incorrectly when the parenthesized parameter name was `int8_t`, `uint8_t`, `int16_t`, `uint16_t`, `int32_t`, `uint32_t`, `uint64_t`, `intptr_t`, `uintptr_t`, or `ptrdiff_t` and no corresponding typedef was in scope; `double (size_t)`, `double (FILE)`, and `float (intptr_t)` followed by a `float` parameter in a `double`-returning callback were also observed wrong. Removing the parentheses or renaming the parameter worked in tests with `int8_t` and `intptr_t`.
  - Default Windows x86_64 silent wrong value (emulated): calls through a function pointer with a parenthesized `float` parameter whose name matches a standard type name that is not declared in scope (observed for `intptr_t`, `size_t`, `uint8_t`, `ptrdiff_t`, `FILE`, `int32_t`, and `ssize_t`) followed by another `float` parameter passed the argument incorrectly (regardless of return type). Workaround: remove the parentheses or use a different parameter name.
  - Default ARM64 compile-time refusals: `double (N)[3]` (name >= 64 chars), `double ((int))` / `double ((void))` / `double ((T))` / `double (((T)))`, and `register` parameters before `...` in function-parameter callbacks (workaround: remove `register`, remove redundant parentheses, or shorten the name).
  - Default x86_64 compile-time refusals: `double ((v)[3])` (workaround: remove redundant parentheses) and `__signed__ char v` (workaround: use `signed`).
- **Input read ahead is lost for the next program.** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input, as in `(./first_line; cat) < file`, misses up to 8192 bytes. No error is reported. Call `fclose(stdin)` before the program ends. Introduced in v0.5.148. See KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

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

## Size report

The unsigned six-target `cx.com` from [APE run 51032070591](https://github.com/partnernetsoftware/cx/actions/runs/51032070591) is 5,929,952 bytes. The mini bootstrap is 808,128 bytes. Both exceeded their report-only limits.

## Pre-freeze evidence

These measurements and the platform table cover `ae5b63ff192ad4dfbdfe6e96c1a69124e3aade8d`, not the subsequent freeze commit. On Linux ARM64 (Neoverse N2, `0xd49`), the Tape compilation-time ratio was 1.511769441 (limit 1.535) and the image-size ratio was 1.307679725 (limit 1.323).

[Tape self-hosting](https://github.com/partnernetsoftware/cx/actions/runs/51032070553) produced three identical generations. [Compile instruction checks](https://github.com/partnernetsoftware/cx/actions/runs/51032070468) passed. On Windows x86_64 the first run exceeded the 500 ps function-pointer benchmark limit (548.8 ps). The second run measured 280.9 ps and completed the five remaining checks.

## Platform status (auto-generated from run 51032070516)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-x86_64 | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
