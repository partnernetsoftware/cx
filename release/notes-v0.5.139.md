# cx v0.5.139 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.139`
- **Pre-freeze parent commit**: `e775e7c65620cb03e881f8aed7bfd4877ac32f04`
- **Pinned `cx-pkgs` commit**: `1f9dbe2910994c5ef1391faf48fdcb8950c9f7b0`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- **Deprecated `#pragma cx` forms (`m8` / `m9`)**: `#pragma cx dock` qualifiers and malformed `#pragma cx use` tokens still emit named deprecation warnings in this release; they are not hard refusals.
- **Private runtime & standard-library symbol isolation (`__cxrt_*` / `__cxstd_*`)**: Internal compiler runtime and libc helper symbols are renamed into reserved `__cxrt_*` and `__cxstd_*` namespaces (with pinned-seed bootstrap compatibility preserved), reducing symbol collisions with user code.
- **Preprocessor `#undef` of predefined macros (`M1 pp-undef-predef`)**: `#undef` of predefined macros now follows C99 / host preprocessor semantics consistently across targets.

## Fixed In

| Area | Change | Fixed In |
|---|---|---|
| `lnx/x86_64` and `osx/x86_64` `section(".text")` / `section("__TEXT,__text")` static `const` blob regression (P0, `rc=139`) | Restored executable placement for `section(".text")` and `section("__TEXT,__text")` static `const` machine-code blobs under `W^X` segmentation on `lnx/x86_64` and `osx/x86_64` default backends (`062f4208` / `9fd8806b`; closes `v0.5.138` and `v0.5.137` Known Issues). | `v0.5.139` |
| Old Windows (`ltsc2016`) `cx_rmtree_under` read-only file removal | Fixed `cx_rmtree_under` to clear read-only attributes before unlinking files on Windows (`ltsc2016` compatibility). | `v0.5.139` |
| macOS `getaddrinfo` hostname resolution | Replaced the numeric-only Darwin resolver with libSystem `getaddrinfo` on `osx/x86_64` and `osx/arm64`, resolving live hostnames instead of returning `-4104` (closes `v0.5.138` and `v0.5.137` Known Issues). | `v0.5.139` |
| macOS `inet_ntop` / `inet_pton` `AF_INET6` silent failure | Imported libSystem `_inet_pton` and `_inet_ntop` on `osx/x86_64` and `osx/arm64`, fixing silent `NULL` / `0` returns on Darwin `AF_INET6` (`30`) (closes `v0.5.138`, `v0.5.137`, and `v0.5.136` Known Issues). | `v0.5.139` |
| `fopen(..., "r+b")` update-mode handling | Fixed `fopen` `"r+b"` open-mode flags so read/write binary files open and seek properly without truncation. | `v0.5.139` |
| Windows default backend `chmod()` hardcoded `0x0180` (silent wrong value) | Fixed Windows `chmod(path, mode)` on `win/x86_64` and `win/arm64` default backends so `mode` (such as `0444`) is respected instead of hardcoding `0x0180` (`_S_IREAD \| _S_IWRITE`), which previously left files writable (closes `v0.5.118`..`v0.5.138` Known Issue). | `v0.5.139` |
| `lnx/arm64` default backend `const` assignment (`B6` / `q10`) | Tightened `const`-assignment diagnostics and over-alignment (`check-tape-alignas`) verification across targets (closes `v0.5.138` Known Issue). | `v0.5.139` |
| Windows `--via-tape` file I/O (`W1`) | Implemented UTF-8 wide-path file I/O (`fopen` / `fseek` / `ftell`) on `win/x86_64` and `win/arm64` under `--via-tape`, verified natively with `TAPE_FILE_IO PASS`. Native `TAPE_W1_ORACLE` also verifies `unlink`, POSIX-style `rename` replacement of an existing destination, and `ftruncate` shrink and growth on both Windows architectures. | `v0.5.139` |
| Darwin SDK headers (`M2`) & SQLite amalgamation | Verified Darwin SDK header compatibility (`DARWIN_SDK_HEADERS_NATIVE PASS`, `imports=3/3` on `osx/x86_64` and `osx/arm64`) and SQLite amalgamation (`24/24`). | `v0.5.139` |
| CI scratch directory isolation | Eliminated 46 hardcoded `/tmp` paths in CI workflows and gates to prevent cross-invocation collisions on shared/self-hosted runners. | `v0.5.139` |

## New Features and Improvements

- **ABI & libc-bridge matrix coverage (`O-1` & Windows column)**: Expanded cross-target ABI verification (`O-1` ABI matrix) and completed the Windows column in the `libc-bridge` matrix.
- **Prepush CPU slot budgeting & `mutation-anchors` CI gate**: Reserved 4 CPU slots (`procs=4`) for `cross-gen` to eliminate contention timeouts, added sharded Nightly mutation receipt parsing (`8/8` shards), and added the sub-second `mutation-anchors` CI gate (`tools/check-mutation.cx -- --check-anchors`) so drifted mutant anchors are caught before push.
- **Configurable self-hosted CI runners (`CX_RUNNER_*`)**: Added `CX_RUNNER_OSX_X64`, `CX_RUNNER_OSX_ARM64`, and `CX_RUNNER_LNX_ARM64` repo-variable support for non-PR, non-freeze/main/tag lanes, while locking `pull_request`, `main`, `lane/freeze-v*`, `v*` tags, `macos-26-x86_64`, and the signing chain to hosted runners.

## Known issues

- **Win64 unannotated external function pointers**: On `win/x86_64`, calling non-`cx` code or passing callbacks through a function pointer without an explicit calling convention annotation (for example a cast `GetProcAddress` result) can crash (`0xC0000005`). Workaround: annotate the function pointer with `__attribute__((ms_abi))` or call through `FARPROC`. `--via-tape` rejects unannotated external function-pointer calls explicitly rather than silently miscompiling (Tracked for `v0.5.140`).
- **Windows `--via-tape` `localtime` runtime support**: On Windows (`win/x86_64` and `win/arm64`) under `--via-tape`, `localtime` is not yet implemented and is refused with `CXM-tape-no-runtime` (Tracked for `v0.5.140`; SQLite on Windows temporarily uses Windows-only `-DSQLITE_OMIT_LOCALTIME=1`, `expires=v0.5.140`).

## Freeze evidence

- Thin slice: M1 pending (target v0.5.140), shared 0%
- Intel Mac `sdk-clang-warmup` samples: 5550 ms, 3170 ms, 3073 ms, and 12037 ms (4/5). After the fifth sample, tighten the budget to 1.5 times the maximum, capped at 25 s.

Pending freeze package sweep on the frozen commit.

## Platform Status

| Platform | Local package compilation | Native release qualification |
|---|---|---|
| Linux x86_64 | Pending on the frozen commit | Pending on the frozen commit |
| Linux ARM64 | Not part of the local package sweep | Pending on the frozen commit |
| macOS x86_64 and ARM64 | Not part of the local package sweep | Pending on the frozen commit |
| Windows x86_64 and ARM64 | Pending on the frozen commit | Pending on the frozen commit |

Publication requires native qualification on all six targets and Tape self-host evidence on the frozen commit.
