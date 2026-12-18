# cx v0.5.137 Release Notes

- **Version**: `v0.5.137`
- **Pre-freeze parent commit**: `eeae0aa860403d44f06dce0ce80a30e4ab939393`
- **Pinned `cx-pkgs` commit**: `49456b3711a55c2073b586c6f76ee19d4a100644`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- **Implicit function declaration refusal (`CXM-implicit-decl`)**: Calling a function before its declaration or prototype now fails at compile time with `CXM-implicit-decl`. Fix: add a forward declaration/prototype before the call site. Note: `cx-pkgs` `testx.check < 0.2.13` is affected and requires upgrading or adding prototypes.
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
- **ARM64 legacy `const-assign`**: Rejecting assignment through `const`-qualified objects on the legacy ARM64 backend is deferred to `v0.5.138`.
- **x86_64 default backend unary `~` in file-scope constant expressions**: The x86_64 default backend rejects unary `~` in file-scope constant expressions (tracked for `v0.5.138`).

## Platform Status

<!-- GENERATED_PLATFORM_SECTION: populated at freeze from 6-target native CI and Tape self-host verification -->

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The final release is gated on native 6-target CI and Tape self-host verification on the frozen commit.
