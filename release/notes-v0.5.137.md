# cx v0.5.137 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.137`
- **Pre-freeze parent commit**: `13130ff00b535a2f7ae9319d4f50d5cb2334eda9`
- **Pinned `cx-pkgs` commit**: `cf477bf84ef4948d3fb6a7e965a460b957c4d249`
- Release tag: `v0.5.137` (`a9245e0e`)
- Release assets (six targets): `cx.com` (5,206,208 bytes, SHA-256 `2b79482024d9056fd0baa1e4f175942a393e4044be4aec4018768d9587ab0eda`)
- Windows Authenticode signing: Verified (`partnernetsoftware/cx` `v0.5.137`)
- Final SHA-256 checksums: Published on GitHub Release `v0.5.137`

## Behaviour Changes

- **Implicit function declaration refusal (`CXM-implicit-decl`)**: Calling a function before its declaration or prototype now fails at compile time with `CXM-implicit-decl`. Add a declaration or prototype before the call site. The pinned `cx-pkgs` includes the forward declarations for `pkgs/proxy`, `pkgs/dbus`, `pkgs/mail`, and `pkgs/rfb`; older `testx.check` versions below 0.2.13 also need an upgrade or forward declarations.
- **`assert` respects `NDEBUG`**: `assert(expr)` now compiles out when `NDEBUG` is defined, matching C99 behaviour.
- **Memory safety `--check` mode**: Adds opt-in compile-time and runtime memory safety checking under `--check` (covering `heap-guard`, `uninit`, and `borrow`).

## Fixed In

| Area | Change | Fixed In |
|---|---|---|
| `win/x86_64` and `win/arm64` `--via-tape` UCRT import stubs (P0) | Fixed argument register mapping in `--via-tape` UCRT import stubs on Windows (`calloc` not zero-initializing memory and `_write` returning `-1`). | `v0.5.137` |
| Legacy x86_64 struct copy and array indexing stride (P0) | Fixed `struct T a = src;` and struct array indexing using `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0`. | `v0.5.137` |
| Legacy x86_64/arm64 `goto` / label cap silent drop (P0) | Fixed legacy backends silently dropping `goto` statements beyond 64 or labels beyond 32 in a single function. | `v0.5.137` |
| Unsized array initializer element count (P0) | Fixed default backend miscounting elements (and thus `sizeof`) in unsized array initializers containing comments with commas/quotes/braces, `','` character literals, calls with comma-separated arguments, trailing-comma comments, or strings ending in `\\`. | `v0.5.137` |
| `assert` ignoring `NDEBUG` (P0) | Fixed `assert` not respecting `NDEBUG` (`assert-ndebug`). | `v0.5.137` |
| `osx/arm64` and `win/arm64` `#if` character constant signedness | Fixed preprocessor `#if` character constant signedness handling on `osx/arm64` and `win/arm64`. | `v0.5.137` |
| Sixth syscall argument (`B1`) | Fixed handling of the 6th syscall argument. | `v0.5.137` |
| macOS 26 Intel Mach-O `W^X` | Removed `rwx` `__TEXT` permissions on `osx/x86_64` Mach-O outputs and `cx.com`, resolving `dyld` `Abort 6` launch failures on macOS 26 Intel Macs. | `v0.5.137` |
| Default x86_64 array row types and constant extents | Preserved the row type of multidimensional arrays under decay, preserving `sizeof *m` and `m + 1` semantics. Cast integer constant extents are folded with their types, and negative extents are rejected. | `v0.5.137` |
| SQLite Tape front end and Windows x86_64 addressing | Fixed compilation of SQLite-derived declaration and initializer cases under Tape, and corrected RIP-relative addresses of data, BSS and functions in Win64 Tape output. | `v0.5.137` |

## New Features and Improvements

- **`embed-blob` (`G6`)**: Supports embedding binary blobs directly into compiled outputs.
- **Dynamic function table (`G26`)**: Replaces the fixed 2048-function table limit with on-demand growth, removing the ARM64 2048-function cap.
- **Memory safety (`--check`)**: Introduces three memory safety checks: `heap-guard`, `uninit`, and `borrow`.

## Known issues

- **Linux ELF `W^X`**: Enforcement of `W^X` on Linux ELF outputs is deferred to `v0.5.138` (retains the 5 baseline rows in `facts/wx-segments-baseline.tsv`).
- **`const` assignment diagnostics**: Rejecting assignment through `const`-qualified objects on the legacy ARM64 backend, including the related `typedef const struct` writes on x86_64 and under `--via-tape`, is deferred to `v0.5.138`.
- **x86_64 default backend unary `~` in file-scope constant expressions**: The x86_64 default backend rejects unary `~` in file-scope constant expressions (tracked for `v0.5.138`).
- **Parallel `cx` invocations sharing `TMPDIR`**: Parallel `cx` invocations sharing the same `TMPDIR` can race when writing interface cache files (`cannot write the interface ...`). Set a per-process `TMPDIR` as a workaround (tracked for `v0.5.138`).
- **Existing Linux x86_64 package-check compile refusals**: Both v0.5.136 and v0.5.137 refuse six checks with the pinned `cx-pkgs`: `pkgs/sqlite/check-db.cx`, `ports/grep/tests/check-grep.cx`, `std/libc/tests/check-snprintf-many-30.cx`, `std/sys/tests/check-ffi.cx`, `std/sys/tests/check-win-proc-ffi.cx`, and `tools/check-no-test-shrink.cx`. These checks are tracked for `v0.5.138`.
- **osx/x86_64 Tape images with an embedded `__TEXT` section (P0)**: On `osx/x86_64` with `--via-tape` (including `cx run --via-tape` on Intel Macs), a program that embeds a `__TEXT,*` section through `--embed section:__TEXT,NAME=FILE` or `#pragma cx embed section "__TEXT,NAME" "FILE"` addresses its GOT slots (imports, globals, BSS and function addresses) inside the embedded bytes instead of `__got`. Such images crash at startup or call through addresses taken from the embedded data. The default backend and `osx/arm64` are not affected. Workaround: build these images with the default backend, or place the data in a non-`__TEXT` segment (for example `section:__CX,__blob`). Tracked for `v0.5.138`.
- **Windows `--via-tape` stack frames > 4 KiB missing `__chkstk` (P0)**: On `win/x86_64` and `win/arm64` under `--via-tape`, functions with local stack frames larger than 4 KiB do not emit per-page `__chkstk` stack probing and can crash with an access violation (`0xC0000005`) or stack overflow (`0xC00000FD`). Workaround: keep local stack frames <= 4 KiB, allocate large buffers on the heap, or build with the default backend. Tracked for `v0.5.138`.
- **ARM64 default backend local `_Alignas(32/64)` and `aligned(32)` struct misalignment (P0)**: On `lnx/arm64` and `osx/arm64` with the default backend, local `_Alignas(32)` / `_Alignas(64)` variables and `aligned(32)` structs are silently placed at the wrong alignment. `x86_64` and `--via-tape` are not affected. Workaround: build with `--via-tape` or align heap allocations manually. Starting in `v0.5.138`, unsupported over-alignment is rejected with `CXM-alignas` (Tracked for `v0.5.138`).
- **macOS `getaddrinfo` hostname resolution**: On macOS (`osx/x86_64` and `osx/arm64`), `cx_shared_darwin_resolve` only resolves numeric IP addresses and `localhost`; other hostnames fail with `-4104` (Tracked for `v0.5.139`).
- **macOS `inet_ntop` / `inet_pton` `AF_INET6` silent failure**: On macOS (`osx/x86_64` and `osx/arm64`), the built-in `inet_ntop` and `inet_pton` checked Linux `AF_INET6` (`10`) instead of Darwin `AF_INET6` (`30`), causing IPv6 calls to silently return `NULL` / `0` (for example formatting IPv6 addresses as `?`). Linux (`AF_INET6=10`) and Windows (WinSock) are not affected (Tracked for `v0.5.139`).

## Numbers

- **Base surface escapes (`facts/base-escapes.tsv`, `v0.5.137`, `kind=escape`)**: `0`
- **Base surface mismatch fixes (`facts/base-escapes.tsv`, `v0.5.137`, `kind=mismatch-fix`)**: `11` (`63f0d221` prelude reclassification + 10 `v0.5.137` compiler/front-end/emitter mismatch fixes)

## Platform Status

<!-- GENERATED_PLATFORM_SECTION: populated at freeze from 6-target native CI and Tape self-host verification -->

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The final release is gated on native 6-target CI and Tape self-host verification on the frozen commit.
