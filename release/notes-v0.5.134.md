# cx v0.5.134 Release Notes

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
