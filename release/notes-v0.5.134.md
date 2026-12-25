# cx v0.5.134 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.134`
- **Pre-freeze parent commit**: `54bc45fb7f02ff64a7713e21f82627d8f90d9a7d`
- **Pinned `cx-pkgs` commit**: `d2069f396e08f480516f68597e4d10c300acbb39`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed In

| Area | Change | Fixed In |
|---|---|---|
| B1: Unlimited stack | Supports `ulimit -s unlimited`. The x86_64 Tape lowerer only fuses `cmp` and `jumpz` when the comparison result is not live afterward. | `v0.5.134` (`9b66527b`) |
| #7: Default backend `atexit` | Runs registered exit handlers both when `main` returns and when the program calls `exit()`. | `v0.5.134` (`63f7840f`) |
| #9: Tape `switch` limit | Removes the fixed case-count limit in Tape `switch` lowering. | `v0.5.134` (`d293956`, `dfa6226`) |
| APE size checks | Applies a 1% allowance to each of the five APE slices while enforcing the `cum_max` caps. APE attribution uses the same limits and is covered by Lane-APE. | `v0.5.134` (`459f684`, `1fa6510`) |
| CI bootstrap pin | Release downloads use the checked-in bootstrap pin and verify its SHA-256. Windows behavioural CI reads the same pin. | `v0.5.134` (`be3f511`, `8df6296`, `1d91c80`, `8ca9dee`) |
| Windows `fopen` append | Append conformance now requires `PASS` on both Windows x86_64 and Windows ARM64; the known-break exemption is removed. | `v0.5.134` (`13b612fe`) |
| P0: Windows import shim return values | On x86_64 and ARM64, import shims sign-extend signed 32-bit results and zero-extend unsigned 32-bit results; 64-bit and pointer results are unchanged. ARM64 framed import thunks have their own unwind records. | `v0.5.134` (`54bc45fb`) |
| Host C library ABI | Corrects x86_64 nested-call stack alignment, Darwin x86_64 indirect `double` returns, x86_64 host variadic register counts, and Darwin ARM64 host variadic argument placement. | `v0.5.134` (`6dacf8d`) |

## Known Issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- **Indirect `snprintf` calls**: Calling `snprintf` through a function pointer is not covered by the direct-call fixes. Use a direct call where possible.
- **Darwin and Linux ARM64 allocation overhead**: The default runtime's `malloc` on Darwin and Linux ARM64 can issue a separate `mmap` per allocation, increasing overhead for workloads that make many small allocations.
- **Windows narrow `argv`**: Characters outside the active Windows code page may not survive in narrow command-line arguments.
- **x86_64 SysV mixed variadic calls through function pointers**: Indirect calls to host variadic functions can pass incorrect values when integer and floating-point arguments are mixed. The fix is scheduled for Plan B Step 3 in `v0.5.135`.
- **Argument count limits**: Default backend regular calls and definitions support up to 24 arguments; struct-member function pointer calls support up to 6 on x86_64 (12 for explicit native ABI) and 8 on arm64. Exceeding these limits fails at compile time (no silent wrong value); `--via-tape` supports up to 32.
- **Trailing member array bounds-check inconsistency**: The arm64 default backend traps (`SIGTRAP`) on out-of-bounds access to C89 flex-array struct hacks such as `char s[1]`, while x86_64 does not check. Use C99 `s[]` instead.
- **Struct-member function pointer calls returning floating-point values**: On x86_64 and ARM64 default backends, calling a struct-member function pointer that returns a floating-point value produces a silent wrong value with no diagnostic (e.g. `a.f(2, 1.5) * 2.0` returns garbage instead of `7.0`); fixed in `v0.5.135`.
- **Tape Windows `argc`/`argv` handling**: Programs compiled with `--via-tape` on Windows do not properly populate `argc`/`argv` from the Windows command line; fixed in `v0.5.135`.
- **Silent no-op `sleep()` on Linux x86_64 default backend**: Calls to `sleep()` compiled with the Linux x86_64 default backend are silently turned into a no-op returning `0` without sleeping and with no compiler diagnostic; fixed in `v0.5.135`.
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- **Windows `--via-tape` direct POSIX file calls**: Calling POSIX file functions directly under `--via-tape` on Windows returns `ENOSYS` at runtime instead of failing at compile time; changed to compile-time refusal (`CXM-unimplemented-builtin`) in `v0.5.135`.

## Platform Status

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The pre-freeze parent passed the native APE probe on all six targets. The final release is gated separately on native CI for the frozen commit.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
