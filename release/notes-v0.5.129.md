# cx v0.5.129

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `0ee3e101` (`std.lock.tsv` -> `cx-pkgs` `14c91ad6`)
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.129

| Area | Change |
|---|---|
| P0 array-extent refusal (`CXM-array-extent`) | Fixed default `x86_64` `x64_field_extent` and global array extent parsing to reject non-constant expressions (such as `static const int`) and non-positive extents (`<= 0`, preserving C99 flexible array members `[]`) with `CXM-array-extent` instead of silently laying out length `1`. |
| P0 built-in `cx_rmtree` / `cx_rmtree_under` safety guards | Implemented built-in `cx_rmtree` repository/root boundary guard on POSIX and guarded `cx_rmtree_under` across POSIX and Windows (on Windows, legacy `cx_rmtree` continues to refuse with `3`, while `cx_rmtree_under` implements guarded recursive deletion, verified on both `win/x86_64` and `win/arm64`: `WIN_RMTREE_UNDER PASS cases=31 short83=tested`). |
| L0b SHA-256 Tape assembly kernel | Added `.sha256_block` Tape intrinsic (`__cx_sha256_block`) with on-demand x86_64 runtime `cpuid` SHA-NI + register-resident scalar fallback and ARM64 kernel, verified by `tools/check-tape-sha256.cx` (NIST FIPS 180-4 4/4 vectors + 1-byte mutation negative control on x64 and ARM64 QEMU). |
| A3b atomic builtins & PE64 `--versioninfo` | Landed A3b atomic builtin support with split dual-gate verification (`builtins-support` + native stress receipts) and PE64 `--versioninfo` resource emission. |
| Tape performance & sieve regression fix | Landed Tape store/codegen optimizations and fixed the `sieve` regression; remote CI measured Intel Xeon 6975P-C `geomean = 1.0756` on pre-sieve-fix `229f8130` and Intel Xeon 8370C `geomean = 0.9140` / `R4 = 1.0937` on `4006d19c` (both well within the `<= 1.12` / `<= 1.40` v0.5.129 targets). |
| Windows & Darwin prelude/table parity | Restored `realpath` / `canonicalize_file_name` on `win/x86_64` and `win/arm64` (`CreateFileW(FILE_FLAG_BACKUP_SEMANTICS)` + `GetFinalPathNameByHandleW`), restored `inet_ntop`, `strerror`, and `abort` on ARM64 targets, fixed Darwin `struct stat` `st_atimespec`/`st_mtimespec`/`st_ctimespec` aliases and `fstatat` syscall number (`469 -> 470`), and added the 27-symbol 6-target `prelude-six-target` gate. |
| Default `x86_64` frontend fixes (`gptr` + `gstr2`) | Allowed proven-width file-scope scalar pointer arithmetic (shrinking 2 `pointer-matrix` refusals) and comma-separated file-scope array initializers (string/braced/scalar-first with strict bounds and comma validation). |
| CI sharding, single-source `cum_max`, `std.lock.tsv` & `no-test-shrink` | Added Linux x64 3-shard CI execution, switched `tools/size-breakdown.cx` to read `cum_max=` from `facts/size-baseline.tsv`, upgraded `std.lock.tsv` to `cx-pkgs` `14c91ad6` (`unix4-must28`), and cleared both `v0.5.116` and `v0.5.128` `no-test-shrink` audit tables. |

## Known issues in earlier releases fixed here

- `v0.5.127`, `v0.5.128`: Built-in `cx_rmtree` on POSIX did not enforce repository/root boundary guards before recursive deletion (fixed in `v0.5.129` with guarded `cx_rmtree` on POSIX and `cx_rmtree_under` across POSIX and Windows).
- `v0.5.127`, `v0.5.128`: Non-constant or `static const` struct/global array extents were silently laid out with wrong length instead of being rejected, risking out-of-bounds memory writes (fixed in `v0.5.129` with `CXM-array-extent` refusal for non-constant or `<= 0` extents).
- `v0.5.128`: `realpath` / `canonicalize_file_name` was missing on `win/x86_64` and `win/arm64` (restored in `v0.5.129`).
- `v0.5.128`: Darwin `fstatat` used syscall number `469` instead of `470` (fixed in `v0.5.129`).
- `v0.5.128`: `win/arm64` was missing `strerror` and `abort` in the prelude (restored in `v0.5.129`, along with `abort` on `osx/arm64` and the 27-symbol 6-target `prelude-six-target` gate).

## Build and package

- The bootstrap compiler is pinned to the signed public `v0.5.127` release (`build/bootstrap-pin.tsv`).
- `std.lock.tsv` is pinned to `cx-pkgs` `14c91ad6` with generated headers and `build/seed-ifaces.h` verified.
- Final signed APE size and SHA-256 checksums will be populated at release promotion.

## Platform status (6-target native CI)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-x86_64 | pending | PENDING | To be populated from freeze commit CI run |
| windows-arm64 | pending | PENDING | To be populated from freeze commit CI run |
| macos-arm64 | pending | PENDING | To be populated from freeze commit CI run |
| linux-x86_64 | pending | PENDING | To be populated from freeze commit CI run |
| linux-arm64 | pending | PENDING | To be populated from freeze commit CI run |
| macos-x86_64 | pending | PENDING | To be populated from freeze commit CI run |

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- `cx run --check` is a runtime check for UAF and double-free on Linux `lnx/x86_64` and `lnx/arm64` only; `cx build` artifacts do not carry runtime heap checks, and macOS/Windows `--check` currently refuses with exit code `2`.
- Guard-page `heap-oob` detection and static borrow/alias analysis remain planned for subsequent releases.
- The default x86_64 backend can return the wrong value for `__builtin_expect_with_probability`: `(long)__builtin_expect_with_probability(x == 7, 1, 0.9)` can yield `0` when `x` is `7`. Fixed in v0.5.130.
- On macOS x86_64, the default backend's launch-vector accessor returns null for environment and `apple[]` entries after `argv`. This can prevent the bundled filesystem module from finding the executable path; ordinary `getenv` uses a separate environment pointer.
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
