# cx v0.5.138 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.138`
- **Pre-freeze parent commit**: `b51c664557d7358262215cbf88b2d4d003dd173e`
- **Pinned `cx-pkgs` commit**: `e4219db4b0487cb9588a2dd617c96b66bd4f31e5`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- **`pragma m8` / `pragma m9` deprecation warning**: `#pragma m8` and `#pragma m9` now emit a named deprecation warning and will be refused starting in `v0.5.139`.
- **ARM64 default backend `_Alignas(32/64)` / `aligned(32)` refusal (`CXM-alignas`)**: On `lnx/arm64` and `osx/arm64` with the default backend, unsupported local over-alignment (`_Alignas(32/64)` and `aligned(32)` structs) is now rejected at compile time with `CXM-alignas` instead of silently misaligning the object (`x86_64` and `--via-tape` continue to support it).
- **Windows `--via-tape` UCRT runtime**: On Windows under `--via-tape`, `malloc`, `getenv`, `time`, and `abort` now call system UCRT directly (`abort` exits with status `3`, matching UCRT).

## Fixed In

| Area | Change | Fixed In |
|---|---|---|
| Windows `--via-tape` stack frames > 4 KiB missing `__chkstk` (P0) | Emits per-page `__chkstk` stack probing for fixed frames and VLAs > 4 KiB on `win/x86_64` and `win/arm64` under `--via-tape`, resolving `0xC0000005` / `0xC00000FD` crashes (closes `v0.5.137` Known Issue). | `v0.5.138` |
| `osx/x86_64` Tape images with embedded `__TEXT` section (P0) | Fixed `darwin_slots()` to account for `embed_macho_text_pages()` so GOT references land in `__got` rather than embedded `__TEXT` bytes (closes `v0.5.137` Known Issue). | `v0.5.138` |
| Linux ELF `W^X` enforcement | Eliminated `rwx` segments in Linux ELF outputs and cleared all 5 remaining baseline rows in `facts/wx-segments-baseline.tsv` (closes `v0.5.137` Known Issue). | `v0.5.138` |
| Parallel `cx` invocations sharing `TMPDIR` | Fixed interface cache write races when multiple `cx` processes share `TMPDIR` / `/tmp` (closes `v0.5.137` Known Issue). | `v0.5.138` |
| ARM64 default backend `_Alignas(32/64)` silent misalignment (P0) | Replaced silent misalignment on `lnx/arm64` and `osx/arm64` default backend with compile-time `CXM-alignas` refusal (closes `v0.5.137` Known Issue). | `v0.5.138` |
| macOS `--check` native execution | Fixed `cx run --check` execution on macOS (Darwin native fault entry and `scope=tape` POSIX ABI constants). | `v0.5.138` |
| `const` assignment diagnostics (x86_64 and `--via-tape`) | Rejects writes through `const`-qualified objects, including `typedef const struct` names, on `x86_64` and `--via-tape`. | `v0.5.138` |
| File-scope unary `~` on x86_64 default backend | Fixed x86_64 default backend rejecting unary `~` in file-scope constant expressions (closes `v0.5.137` Known Issue). | `v0.5.138` |

## New Features and Improvements

- **Windows `--via-tape` direct UCRT integration**: `malloc`, `getenv`, `time`, and `abort` link directly to system UCRT with consistent `atexit` and exit-code semantics.
- **Base-freeze debt & documentation gates**: Adds `facts/freeze-exceptions.tsv`, expands `tools/check-doc-state.cx` to cover all 27 `plans/*.md` files, and aligns `prd.md` roadmap with `F` clause milestones.

## Known issues

- **`lnx/arm64` default backend `const` assignment**: The `lnx/arm64` default backend still accepts some assignments to `const`-qualified objects; `x86_64` and `--via-tape` reject them properly (Tracked for `v0.5.139`).
- **macOS `getaddrinfo` hostname resolution**: On macOS (`osx/x86_64` and `osx/arm64`), `cx_shared_darwin_resolve` only resolves numeric IP addresses and `localhost`; other hostnames fail with `-4104` (Tracked for `v0.5.139`).
- **macOS `inet_ntop` / `inet_pton` `AF_INET6` silent failure**: On macOS (`osx/x86_64` and `osx/arm64`), the built-in `inet_ntop` and `inet_pton` checked Linux `AF_INET6` (`10`) instead of Darwin `AF_INET6` (`30`), causing IPv6 calls to silently return `NULL` / `0` (for example formatting IPv6 addresses as `?`). Linux (`AF_INET6=10`) and Windows (WinSock) are not affected (Tracked for `v0.5.139`).

## Freeze evidence

The pinned package sweep compared the public v0.5.137 compiler with the v0.5.138 candidate, using a clean `HOME` and four concurrent compiles. The candidate compiled 309 of 315 checks in both isolated `TMPDIR` and shared `/tmp`, with zero new refusals. The v0.5.137 baseline compiled 309 in isolation and 215 with shared `/tmp`; the 94 additional baseline refusals in `/tmp` all reported interface-cache write failures.

Both compilers refused these six checks in both environments: `pkgs/sqlite/check-db.cx`, `pkgs/vm/check-vm.cx`, `ports/grep/tests/check-grep.cx`, `std/libc/tests/check-snprintf-many-30.cx`, `std/sys/tests/check-ffi.cx`, and `std/sys/tests/check-win-proc-ffi.cx`.

Sweep receipt SHA-256: `b5436f9d51ca9e8d6211f3319cc3fed551c32be8314f6eea32ff7969901dbd71`.

## Platform Status

| Platform | Local package compilation | Native release qualification |
|---|---|---|
| Linux x86_64 | 305/311 checks compiled in each environment | Pending on the frozen commit |
| Linux ARM64 | Not part of the local package sweep | Pending on the frozen commit |
| macOS x86_64 and ARM64 | Not part of the local package sweep | Pending on the frozen commit |
| Windows x86_64 and ARM64 | 4/4 cross-compilation probes in each environment; not executed | Pending on the frozen commit |

Publication requires native qualification on all six targets and Tape self-host evidence on the frozen commit.
