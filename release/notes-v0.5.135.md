# cx v0.5.135 Release Notes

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

- **Indirect `snprintf` calls**: Calling `snprintf` through a function pointer is not covered by the direct-call fixes. Use a direct call where possible.
- **Argument count limits**: Default backend regular calls and definitions support up to 24 arguments; struct-member function pointer calls support up to 24 on x86_64 (12 for explicit native ABI) and 8 on arm64. Exceeding these limits fails at compile time (no silent wrong value); `--via-tape` supports up to 32.
- **Trailing member array bounds-check inconsistency**: The arm64 default backend traps (`SIGTRAP`) on out-of-bounds access to C89 flex-array struct hacks such as `char s[1]`, while x86_64 does not check. Use C99 `s[]` instead.

- **Default x86_64 struct-member function pointer with struct pointer argument**: Default x86_64 backend reports `CXM-fnptr-call` when passing a struct pointer argument through a struct member function pointer; workaround: assign the member function pointer to a local function-pointer variable before calling it (tracked for `v0.5.136`).

## Platform Status

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The final release is gated on native 6-target CI and Tape self-host verification on the frozen commit.
