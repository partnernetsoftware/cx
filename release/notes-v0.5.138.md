# cx v0.5.138 Release Notes

- **Version**: `v0.5.138`
- **Pre-freeze parent commit**: `a8d8ae5db1d8e835fdd88d408636bd801785cdff` (update at freeze)
- **Pinned `cx-pkgs` commit**: `b572aed6374e7b3b6aa3346ab4c4b03ae8f9f400` (re-read `std.lock.tsv` at freeze)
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
- **Signing chain `macos-arm64` backup runner**: Adds explicit `mac_arm_runner` selection (`macos-15` default, `m4pro` and `macos-14` backups) in `release-sign-publish.yml` and `windows-signing.yml`.
- **Base-freeze debt & documentation gates**: Adds `facts/freeze-exceptions.tsv`, expands `tools/check-doc-state.cx` to cover all 27 `plans/*.md` files, and aligns `prd.md` roadmap with `F` clause milestones.

## Known issues

- **`lnx/arm64` default backend `const` assignment**: The `lnx/arm64` default backend still accepts some assignments to `const`-qualified objects; `x86_64` and `--via-tape` reject them properly (Tracked for `v0.5.139`).
- **macOS `getaddrinfo` hostname resolution**: On macOS (`osx/x86_64` and `osx/arm64`), `cx_shared_darwin_resolve` only resolves numeric IP addresses and `localhost`; other hostnames fail with `-4104` (Tracked for `v0.5.139`).

## Freeze evidence

<!-- FREEZE_SWEEP_RECEIPT: populated at freeze with cx-pkgs full compile sweep receipt -->

## Platform Status

<!-- GENERATED_PLATFORM_SECTION: populated at freeze from 6-target native CI and Tape self-host verification -->

The release targets Linux, macOS, and Windows on x86_64 and ARM64. The final release is gated on native 6-target CI and Tape self-host verification on the frozen commit.
