# cx v0.5.135 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.135`
- **Pre-freeze parent commit**: `de410aa5d2b157fc56700a374ce7c7d895b72a52`
- **Pinned `cx-pkgs` commit**: `220bbb4bb197581cc8bbf308d13027a079da0cef` (transitional tag `pin/sleep-stub-220bbb4b`; `cx-pkgs` `main` already includes the Plan B step 1 `snprintf` interface change and is deferred to `v0.5.136` alongside on-demand embedded libc compilation)
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed In

| Area | Change | Fixed In |
|---|---|---|
| Indirect-call ABI (x86_64 + ARM64) | Fixes floating-point (`float`/`double`) returns, struct-member function pointer calls, and mixed int/float variadic calls through function pointers across Linux, Darwin, and Windows. Expands x86_64 indirect calls up to 24 slots. | `v0.5.135` (`92d9187`, `913eee0`, `4586e52`, `098a6fd`) |
| `sleep()` / `usleep()` & builtin refusals | Implements `sleep()` and `usleep()` on all six targets in the default backend (eliminating the silent no-op `sleep()` on Linux x86_64 default backend) and refuses unimplemented direct POSIX builtins on Windows `--via-tape` at compile time (`CXM-unimplemented-builtin`) instead of returning `ENOSYS` at runtime. | `v0.5.135` (`f72a520`, `10c6293`, `e5c7782`) |
| Unified size-class arena allocator | Unifies Unix `malloc`/`free`/`realloc` across x86_64, ARM64 (Linux & Darwin), and Tape onto a single shared C size-class arena, eliminating per-allocation `mmap` overhead. | `v0.5.135` (`c4f4c4a`, `248777d`) |
| Windows UTF-8 `argv`, `O_EXCL`, & in-process `exit()` | Windows executables (both default and Tape) embed the UTF-8 `activeCodePage` application manifest (effective on Windows 10 1903+ and Windows Server 2022+) and populate `argc`/`argv` in Tape; the default backend translates Linux `O_EXCL` to UCRT `_O_EXCL` on Windows x64/arm64; in-process `cx -run` on Windows no longer returns from `exit()`/`_exit()`. | `v0.5.135` (`5958497`, `9c31fa4`, `e4d9d44`, `e1bda15`, `c88ba20`) |
| Object alignment (`alignas` / GNU `aligned`) | Supports `<stdalign.h>` macros, GNU `__attribute__((aligned(...)))` after declarators, static locals, and object alignment in Tape and default ARM64. | `v0.5.135` (`8ccbcce`, `9645625`, `8aa0d02`, `de410aa`) |
| Track L M1 (CXSH shared payload) | Self-contained `CXSH0001` tail with Unix Option A atomic `.sh` unpack, content-bound cache keys, and `cx_shared_lookup`. | `v0.5.135` (`1c42785`) |
| Trusting Trust & DDC gate | Adds Wheeler diverse double-compiling (`ddc`) gate verifying host-cc `cboot` output is byte-identical to self-hosted `g3`, plus `docs/TRUSTING-TRUST.md` and `docs/TRUSTING-TRUST_zh.md`. | `v0.5.135` (`6715f1c`) |
| Runtime & CI gates | Adds `rt-emit-allowlist` and `rt-behaviour-diff` gates, calibrates `ape-attribution` positive/negative boundary controls, caches pinned Zig/bootstrap downloads, and disables `actions/cache` on self-hosted runners. | `v0.5.135` (`02377bd`, `24574f5`, `e9e23bb`, `77a7767`, `f545cbc`) |

## Known Issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- **Indirect `snprintf` calls**: Calling `snprintf` through a function pointer is not covered by the direct-call fixes. Use a direct call where possible.
- **Argument count limits**: Default backend regular calls and definitions support up to 24 arguments; struct-member function pointer calls support up to 24 on x86_64 (12 for explicit native ABI) and 8 on arm64. Exceeding these limits fails at compile time (no silent wrong value); `--via-tape` supports up to 32.
- **Trailing member array bounds-check inconsistency**: The arm64 default backend traps (`SIGTRAP`) on out-of-bounds access to C89 flex-array struct hacks such as `char s[1]`, while x86_64 does not check. Use C99 `s[]` instead.

- **Default x86_64 struct-member function pointer with struct pointer argument**: Default x86_64 backend reports `CXM-fnptr-call` when passing a struct pointer argument through a struct member function pointer; workaround: assign the member function pointer to a local function-pointer variable before calling it (Fixed in `v0.5.136`).

- **ARM64 2048-function limit**: ARM64 targets reject programs exceeding 2048 functions (Fixed in `v0.5.136`, `05458c22`).
- **x86_64 `MAX_CODE` 2 MiB overflow**: Large x86_64 codegen exceeding 2 MiB overflows `MAX_CODE` with `SIGSEGV` (Fixed in `v0.5.136`, raised to 4 MiB).
- **macOS 26 Intel `__TEXT` `rwx` rejection**: On Intel Macs running macOS 26, `osx/x86_64` binaries and `cx.com` fail at launch (`Abort 6`) because `dyld` rejects `rwx` `__TEXT` (tracked for `v0.5.137`).

## Platform Status

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The final release is gated on native 6-target CI and Tape self-host verification on the frozen commit.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
