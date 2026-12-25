# cx v0.5.150 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.150`
- **Pinned `cx-pkgs` commit**: `b03ff8ee8830679db8a0e577d469fe4370a685d2`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

**Before upgrading**, import macros and enum constants explicitly with `#pragma cx use` when sharing them between `.cx` files. On default x86_64, check enum countdown loops and rebuild every component that shares structures containing enum or array typedefs. Existing binary data may need migration.

## Fixed In

Release numbers in the tables abbreviate `v0.5.N`. Ranges include published builds only; there was no release 117. They describe observed failures, not necessarily the first affected version. Historical Linux ARM64 and Windows x86_64 results below use QEMU and Windows emulation respectively, not native runs. “149” alone does not rule out earlier versions.

### Names, expressions and calls

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| Default x86_64 could read a built-in constant instead of a user global such as `int F_OK = 99;`. It now reads `99`. | Linux and Windows x86_64: 100, 110–116, 118–120, 130, 140, 147–149 | v0.5.150 |
| A conditional such as `if (flag ? value64 : a < b)` could branch on the wrong result when the selected arm was a 64-bit zero. | Linux and Windows x86_64 default: 113–116, 118–120, 130, 140, 147–149 | v0.5.150 |
| In a `for` loop, assigning `((ULL_const - i) % 2) >> 1` to a `_Bool` could produce a nonzero value. | Default x86_64: 111–116, 118–149 | v0.5.150 |
| Cast function pointers now preserve declared parameter conversions on default x86_64. For example, `((int (*)(_Bool))p)(0.5)` passes `1`, not `0`. Unsigned 64-bit conversions are also preserved. | `_Bool` case on Linux and Windows x86_64: 100, 110–116, 118–120, 130, 140, 147–149 | v0.5.150 |
| A numeric macro or enum constant could change a same-name object, array or function reference in another source file, depending on input order. Default x86_64 also stops using a macro after `#undef` and no longer treats part of an unresolved expression as a constant. | Cross-file cases: Linux x86_64 and ARM64 default, 100–116, 118–149; distinct Tape failures include 116, 118–149. Windows x86_64 default: 149. | v0.5.150 |
| A local enumerator could resolve to a file-scope variable. Tape also respects local variables and typedefs hiding enumerators in variable-length array bounds. | Linux ARM64 default: 102–116, 118–149; Linux ARM64 and x86_64 Tape: 116, 118–149 | v0.5.150 |
| Callback declarations now distinguish multiply parenthesized names from types. Default x86_64 accepts `int (Step)`, `int p(Step)` and `int ((void))` in the reported callback cases. Default ARM64 accepts `double ((int))`, `double ((void))`, `double ((T))` and `double (((T)))` for a declared type `T`. Single-parenthesis limitations remain below. | 149 | v0.5.150 |
| On default x86_64, a named structure passed by value could corrupt subsequent variadic arguments before `va_arg` read them. | Linux and Windows x86_64: 149 | v0.5.150 |

### Data layout, storage and arithmetic

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| A later structure-returning call could overwrite an earlier argument in the same expression. Default x86_64 now saves the result in the caller's frame. This covers nine small results as well as repeated large results; see the concurrency limitation below. | Nine-result probe on Linux and Windows x86_64: 101–116, 118–149 | v0.5.150 |
| On default x86_64, `*(p + 1) = r` now copies the record, not its address. Dereferenced stores copy the exact size without overwriting adjacent bytes and reject writes through pointers to const records. | Linux and Windows x86_64: 113–116, 118–149 | v0.5.150 |
| Default x86_64 preserves the record type behind pointer aliases in casts, globals, members, return types and function pointers. `*(TP)v = x` and `*((T *)v + k) = x` copy the record. With `typedef T *TP;`, file-scope `static TP S[3];` no longer causes compiler division by zero. | Alias store on Linux and Windows x86_64: 103–116, 118–149; inline offset cast: 149 | v0.5.150 |
| Default x86_64 enum aliases now have four-byte width and pointer stride, with the signedness of the enum. Tagged enum, pointer and array aliases are accepted. File-scope array typedef members now use the element alignment. | Linux and Windows x86_64: 101–116, 118–149 | v0.5.150 |
| Default x86_64 preserves the width, signedness, initializer conversion and floating-point storage of scalar `for` declarations. `for (double t = 0; t < 1; t += 0.25)` now runs four times. | `float`: Linux and Windows x86_64, 101–116, 118–149. Integer/`double`: Linux, same range; Windows, 102–116, 118–149. | v0.5.150 |
| Default backends now support power-of-two stack alignments through 4096 bytes on all six targets. Windows x86_64 preserves unwind information for realigned frames. ARM64 initializes and accesses the same aligned address. Tape still rejects automatic alignment above 64 bytes. | 149 | v0.5.150 |

### System interfaces and Windows runtime

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| Linux ARM64 default `dup2(fd, fd)` returns the valid descriptor or reports `EBADF` for an invalid one. Windows ARM64 and Windows `unistd.h` provide `F_OK`, `X_OK`, `W_OK` and `R_OK`. | Linux ARM64 `dup2`: 101–116, 118–149 | v0.5.150 |
| Default x86_64 no longer scales integer arithmetic on `pipe`, `stat`, `lstat` or `fstat` results as pointer arithmetic. It uses unsigned `getuid` and `umask` results, full-width `write`, `readlink`, `send`, `recv` and `getdents64` results, and a pointer for `mmap`. Raw `__mmap` remains signed. | Linux x86_64: 149; scaling also observed in macOS cross-compiled code | v0.5.150 |
| Default x86_64 respects visible `long` and `unsigned long` return declarations before a definition. An explicit declaration overrides the implicit system-call type for width, comparisons and division. | 149 | v0.5.150 |
| Both default backends accept up to 21 mixed floating-point, integer and pointer values after the destination, capacity and format in `cx_fmt`. Fewer than three total arguments are rejected at compile time. Taking its address gives a variadic function. User-defined functions of the same name keep their own calling convention. | Direct calls on Linux and Windows x86_64: 100–116, 118–149. Indirect calls on Linux ARM64: 134–149. | v0.5.150 |
| Windows ARM64 `getenv` no longer overwrites an earlier result after two more lookups. Each exact name spelling has its own storage, and lookups reflect updates and removals. | 149, identified in source rather than by native execution of that release | v0.5.150 |
| Both default Windows backends raise the PE `.bss` limit from 32 MiB to 64 MiB and diagnose larger requests. The macOS limit remains 32 MiB. | 149 | v0.5.150 |
| Both Windows backends now preserve empty arguments, whitespace, quotes and trailing backslashes in `cx_runv_timeout`. The serialized ANSI command line may contain 32,766 bytes excluding the terminator. At 32,767 bytes or more the call returns `-1` without launching a child. | Windows x86_64 truncation: default 101–116, 118–149; Tape 147–149. Quoting: default 137–149; Tape 147–149. | v0.5.150 |

The eight base capabilities are frozen **without exceptions**. Windows static storage was the last exception. Native probes passed for all eight capabilities on each of the six targets with both backends (12 of 12 combinations).

## Behaviour and ABI changes

### Import macros and enum constants explicitly in multi-file CX builds

On both the default and Tape backends, listing a file on the command line no longer makes its macros or enum constants visible in another `.cx` file. For example, `cx m2.cx helper.cx` previously produced a program that printed `9` when `m2.cx` read a macro from `helper.cx` without importing it. That build is now rejected. Add `#pragma cx use helper` in `m2.cx` before using the macro or enum constant. Structure typedefs, functions with visible prototypes and global variables remain usable across files.

### Integer performance and overflow

Compared with v0.5.149, CI measured fewer instructions on default x86_64 for `fib` (8.2%), `sieve` (13.8%), `matmul` (5.6%) and `qsort` (4.0%); `hash` was essentially unchanged. Tape instruction counts were unchanged. These are instruction counts, not elapsed times. The default backend now extends 32-bit parameters once in registers, shortens common 32-bit local operations and avoids unnecessary work on zero-argument indirect calls.

Do not rely on signed multiplication wrapping. With `int a = 65536, b = -40000; long l; (unsigned)(l = a * b);`, the observed `l` changed from `1673527296` to `-2621440000`. The `int` multiplication overflows before the outer cast, so C does not define the result. Use `l = (long)a * b` for the wider product or `l = (unsigned)a * (unsigned)b` for modulo arithmetic.

### Enum countdowns can loop forever

On default x86_64, an enum whose values are all nonnegative can have an unsigned representation. In `for (E e = LAST; e >= 0; e--)`, decrementing zero wraps to a positive value, so the condition never becomes false. This affects `typedef enum` variables declared either inside or outside the loop header and `enum T` variables declared in the header. A tagged `enum T` variable declared outside the header already behaved this way in v0.5.149.

Use `for (int e = LAST; e >= 0; --e)` when the values fit in `int`. If the variable must retain its enum type, test `(int)e >= 0` on this target. Default ARM64 and Tape still use signed `int` for this example, so the loop exits. Windows `--via-tape` under emulation and MSVC also differ from default x86_64. Do not rely on enum signedness for portable countdowns.

### Rebuild and migrate affected records

Default x86_64 now matches GCC for the affected layouts. An enum typedef previously occupied eight bytes and pointer indexing could advance by only one byte; both are now four bytes. For `typedef float V[3];`, `struct { V a; V b; }` now occupies 24 bytes rather than 32 because `V` is aligned to four bytes rather than eight.

Do not mix v0.5.149 object files with v0.5.150 objects that exchange affected structures. Rebuild every producer and consumer, including libraries and callers that embed these records in other types. For persisted binary records, read the old layout with the old definitions and write the fields in the new layout. Recompiling alone does not convert existing files.

## Known issues

- **Variable-length array bounds.** On default x86_64, a bound can use an enum constant instead of a local variable or parameter that hides it. With `enum { N = 5 }; int f(int N) { int a[N]; return sizeof a; }`, `f(2)` returns `20` instead of `8`. If `N` exceeds five, writing all `N` elements can overrun the array. This also affects v0.5.149. Rename the variable or use `--via-tape`. Default ARM64 and Tape use the correct bound.
- **User-defined file-type predicates.** Both default backends can substitute a built-in file-mode test for a call to a user-defined `S_ISREG`, `S_ISDIR`, `S_ISLNK`, `S_ISFIFO`, `S_ISSOCK`, `S_ISCHR` or `S_ISBLK`, even without including a system header. In the Linux x86_64 and ARM64 probes, all seven functions were defined to return `n + 1`, but calling each with `4` returned `0` instead of `5`. Rename the functions or use `--via-tape`.

- **Macro restoration (`pop_macro`, six x86_64 cases).** Six previously rejected cases now compile but produce wrong results. After temporarily defining a macro, `#pragma pop_macro` can leave the temporary value visible when the original name was undefined and is then reused for a variable. Avoid reusing the temporary macro name for an object.
- **Concurrent record returns.** On default x86_64, another thread or a signal handler returning a record can overwrite shared return storage between the return and the caller's copy. The same-expression fix does not close this window. Use caller-owned output buffers for concurrent or reentrant calls.
- **Nested statement expressions.** On default x86_64, nested GNU `({ ... })` expressions that reuse local names can silently return the wrong value. This includes `MAX(MAX(a,b),c)` with fixed-type temporaries such as `int _a` and `int _b`. Tape and default ARM64 reject these examples. A nested `MAX` using `__typeof__(a)` is a separate compile-time rejection, not the silent error. Prefer an inline function.
- **File-scope floating-point array members.** On default x86_64, integer initializers for `float` or `double` array members such as `static struct { float p[3]; } s = {{1, 2, 3}};` can silently produce values that print as zero. Floating-point literals can be rejected instead. Use `--via-tape` or assign the elements at run time.
- **Array typedef members.** On default x86_64, `typedef int V[]; struct S { int n; V tail; };` compiles, but indexing `tail` can crash the generated program at run time (exit status 139). `--via-tape` works for this case. With a fixed bound, as in `typedef float Vec[3]; struct P { Vec p; };`, indexing `p` can be rejected at compile time. Spell out the dimensions directly. The alignment fix does not fix indexing.
- **Windows Tape bit-fields.** Windows x86_64 `--via-tape` can use Linux bit-field packing. For `struct { float p[3]; unsigned a:3; unsigned char m[6]; unsigned b:5; short s; }`, the size and offsets of `m` and `s` are 24, 13 and 20 instead of 32, 16 and 28 with MSVC, MinGW and the default backend. Use the default backend for these Windows library interfaces. Windows ARM64 has not been verified for this issue.
- **Input read ahead is lost for the next program.** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input, as in `(./first_line; cat) < file`, misses up to 8192 bytes. No error is reported. Call `fclose(stdin)` before the program ends. Introduced in v0.5.148. See KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

### Issues carried over from v0.5.149

- **Calls to run-time-generated machine code.** The Linux x86_64 `--via-tape` wrong-result bug reported in v0.5.148 and v0.5.149 is **not fixed in this release**. Calls through a function pointer can return incorrect values even when the program exits successfully. Use the default backend.
- **ARM64 floating-point callbacks.** On Linux ARM64 under QEMU, default code still returns `0` instead of `3` when a `float` is passed through unprototyped `int cb()` to a function expecting `double`. Calling a function pointer returned through a typedef, as in `pick(1)(h,g,0.5)`, still loses the trailing `float` conversion (`10` instead of `12`). `--via-tape` produced the expected result in both examples.
- **Single-parenthesis callback names.** Without an in-scope typedef, a name such as `double (intptr_t)` can still cause wrong arguments on default ARM64. The Linux reproductions include `int8_t`, `uint8_t`, `int16_t`, `uint16_t`, `int32_t`, `uint32_t`, `uint64_t`, `intptr_t`, `uintptr_t`, `ptrdiff_t`, `size_t` and `FILE`. A `float (intptr_t)` followed by another `float` is also affected. On default Windows x86_64 under emulation, the two-`float` cases using `intptr_t`, `size_t`, `uint8_t`, `ptrdiff_t`, `FILE`, `int32_t` or `ssize_t` returned `5` instead of `20`. Remove the parentheses or rename the parameter.
- **Callback declarations still rejected.** Default ARM64 rejects `double (N)[3]` with a parameter name of 64 or more characters and `register` parameters before `...` in function-type callbacks. Shorten the name or omit `register`. Default x86_64 rejects `double ((v)[3])`, `__signed__ char v` and named `int p((void))`. Use `double v[3]`, `signed char v` and `int p(void)`. The unnamed `int ((void))` case is fixed.
- **Floating-point arguments to system functions.** On Linux x86_64 and ARM64, `--via-tape` still reports `CXM-fp-arg-unknown` for the tested floating-point arguments to `fgets`, `fstat`, `fsync`, `getcwd`, `inet_ntop`, `inet_pton`, `isblank`, `openat`, `qsort`, `raise`, `setenv`, `setpgid` and `unlinkat`. Convert the argument to its declared type before the call.

### Linux dynamic loading

On Linux, `--via-tape` can reject a program that uses both `dlopen` and `signal`. Use the default backend. A fix is planned for v0.5.151.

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

The unsigned six-target `cx.com` from [APE run 51180642643](https://github.com/partnernetsoftware/cx/actions/runs/51180642643) is 5,942,448 bytes. The mini bootstrap is 814,272 bytes.

## Pre-freeze evidence

The size measurements and platform table cover `831d45eeff547b0478d1bfe09ee447e6472077b5`. [Tape self-hosting and performance](https://github.com/partnernetsoftware/cx/actions/runs/51181580295) and the [compile instruction budget](https://github.com/partnernetsoftware/cx/actions/runs/51180642560) passed. On Windows x86_64 the indirect-call timing check measured 990.1 ps against a 500 ps limit on the first attempt and 270.8 ps on the second.

## Platform status (auto-generated from run 51180642518)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-x86_64 | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| linux-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
