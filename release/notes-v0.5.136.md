# cx v0.5.136 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.136`
- **Pre-freeze parent commit**: `729f71ca2855a328e73c96b307d2fb8d6bd7f8cd`
- **Pinned `cx-pkgs` commit**: `e4e3fd3dd4f937016dd5c52ce9df586facedd733`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed In

| Area | Change | Fixed In |
|---|---|---|
| Cross-unit `static` linkage refusal (`05458c22`) | Referencing a `static` function or object defined in another translation unit is now rejected at compile time per the C standard with diagnostic `CXM-static-cross-unit`. Fix: remove `static` and declare the symbol in a shared header (C), or export it with `#pragma cx export` (CX). | `v0.5.136` |
| Implicit declaration of later-defined `static` functions (`05458c22`) | Calling a `static` function before its declaration or definition now fails at compile time with `CXM-implicit-function-declaration`. | `v0.5.136` |
| POSIX `cx_runv_timeout` exit status (`25453719`) | On POSIX targets, `cx_runv_timeout` now returns `128 + signal` when the child terminates by signal, `124` on timeout, and `127` on `exec` failure (previously signal termination was misreported as `0` and the timeout was ignored). | `v0.5.136` |
| Unknown and target-unsupported angle-bracket system headers (`b4f44ab2`) | Compile-time refusal is enforced for unknown (`CXM-pp-include-unknown`) and target-unsupported (`CXM-pp-include-target`) `#include <...>` headers, derived from `facts/base-surface.tsv` (verified with zero new failures across the 822-cell `cx-pkgs` matrix). | `v0.5.136` |

## New Features and Improvements

- **C99 one-past-the-end `&a[N]` (`83cbb733`, G25)**: Taking the address `&a[N]` one element past the end of an array no longer traps, via shared `fe_bounds_limit`.
- **Older Windows compatibility (`74a9748f`, `8deaec65`, `419377c6`)**: Supports Windows 10 1607 / Windows 7 `kernel32` import floor by resolving the precise clock dynamically at runtime and falling back to Vista file ID classes when extended classes are unavailable.
- **Arena 128 KiB threshold and Linux `mremap` (`fbca1f16`, `87bc391a`)**: Raises the direct-`mmap` threshold to 128 KiB with a 4-slot / 16 MiB cache and Linux `mremap`, lowering the R4 Tape self-compile ratio to ~1.03 and tightening the `minflt` ratchet (`3082 -> 2657` milli).
- **Per-unit preprocessor state reset (`7145cf0b`)**: Resets the macro table and `#pragma once` guard state per translation unit in place, tagging only user `#include` headers as `from_inc`.
- **`std.lock` upgrade (`0ad979eb`, `cx-pkgs` `e4e3fd3d`)**: Brings in G22 `vt` multi-combining marks, G1 Windows ConPTY, G24 `tx_dtoa_shortest` (`d8cc511`) shortest float formatting, G12 X11, G9 `font`, and `proxy-static`.

## Known issues

- **Tape backend out-of-bounds dereference `a[n]`**: The `--via-tape` backend does not yet trap on out-of-bounds array dereference `a[n]` (scheduled for `v0.5.137`, T3a hard gate).
- **x86_64 default backend `&s.a[i]` bounds check**: The x86_64 default backend does not yet bounds-check `&s.a[i]` (and `dim2` / `struct_id` cases; scheduled for `v0.5.137`).
- **`cxsh` heredoc intermittent timeout on macOS**: `cxsh` in `cx-pkgs` can intermittently time out on heredoc tests on macOS (scheduled for `v0.5.137`).
- **Historical `cx_runv_timeout` bug (Rule 4 backfill)**: Prior public releases misreported POSIX signal exits as `0` and ignored the timeout in `cx_runv_timeout` (fixed in `v0.5.136`; workaround on affected releases: inspect child output or manage `fork`/`waitpid` directly). Backfill across affected historical releases is tracked together with the cross-unit `static` linkage Known Issues backfill.
- **macOS `inet_ntop` / `inet_pton` `AF_INET6` silent failure**: On macOS (`osx/x86_64` and `osx/arm64`), the built-in `inet_ntop` and `inet_pton` checked Linux `AF_INET6` (`10`) instead of Darwin `AF_INET6` (`30`), causing IPv6 calls to silently return `NULL` / `0` (for example formatting IPv6 addresses as `?`). Linux (`AF_INET6=10`) and Windows (WinSock) are not affected (Tracked for `v0.5.139`).

## Numbers

- **Base surface escapes (`facts/base-escapes.tsv`, `kind=escape`)**: `1`
- **Base surface mismatch fixes (`facts/base-escapes.tsv`, `kind=mismatch-fix`)**: `3` (`b4f44ab2` header allowlist alignment, `25453719` POSIX `cx_runv_timeout`, `05458c22` `static` linkage isolation)
- **Accepted compile-Ir increases (`facts/compile-ir-accepted.tsv`, `v0.5.136`)**:
  - `std.lock-e68b8534`: `+4.2%` (`4200` milli across `fib`, `refuse_ratchet`, `libc_parity`, `cross_gen`; `cc`, `2026-12-17`)
  - `arena-unified`: `+2.0%` (`2000` milli across `fib`, `refuse_ratchet`, `libc_parity`, `cross_gen`; `cc`, `2026-12-17`)
  - Sum of accepted Ir increases: `+6.2%`; effective gate ceiling `min(5.0% + 6.2%, 8.0%) = 8.0%` (single-version hard cap)

- **macOS 26 Intel `__TEXT` `rwx` rejection**: On Intel Macs running macOS 26, `osx/x86_64` binaries and `cx.com` fail at launch (`Abort 6`) because `dyld` rejects `rwx` `__TEXT` (tracked for `v0.5.137`).

## Platform Status

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The final release is gated on native 6-target CI and Tape self-host verification on the frozen commit.

## Freeze evidence

With `cx-pkgs` pinned to `e4e3fd3dd4f937016dd5c52ce9df586facedd733`, `proxy.chain` and `proxy.config` compiled successfully on all six targets (12/12, exit status 0, an output artifact for every build). The artifacts were not executed in this check.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; confirmed on this release). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted. See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
