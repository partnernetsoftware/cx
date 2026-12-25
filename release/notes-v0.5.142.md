# cx v0.5.142 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.142`
- **Preflight source**: `5765b25741761ba4ffe0692a47a020ccb86fb791`
- **Pinned `cx-pkgs` commit**: `54d9f8638295b6124aab4de12ebd332e71e60876`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- Base surface: escapes 0, nonconformance fixes 0.
- On macOS, `localhost` now resolves in libSystem order. IPv6 `::1` may come before IPv4 `127.0.0.1`. If a service listens on only one address, try the returned addresses in order or request the required address family.

## Fixed In

| Issue | Affected releases | Fixed in |
|---|---|---|
| A regression introduced in v0.5.140 caused the x86_64 default backend to reject calls through a cast function pointer whose parameter list included an inline function-pointer declaration. Nested callbacks now compile, including calls through arrays and record fields. | v0.5.140 to v0.5.141 | v0.5.142 |
| In Linux containers, `cx_rmtree` could mistake a regular file on overlayfs for a mount point and refuse to clean up a directory. Cross-device directories are still refused. | Since v0.5.129 | v0.5.142 |
| The default Windows x86_64 backend rejected casts to host function pointers returning records. It now handles the hidden structure-return pointer (sret). | v0.5.140 to v0.5.141 | v0.5.142 |
| The default ARM64 backend lacked `cfmakeraw`. Both default macOS backends now also match the host library's handling of the high bits of `c_lflag`. | Affected ARM64 and macOS builds | v0.5.142 |
| On macOS, Tape now accepts `st_atimespec`, `st_mtimespec` and `st_ctimespec` in `struct stat`. | Earlier macOS Tape builds | v0.5.142 |
| After `cx --install`, invoking `cx` through `PATH` could miss its CXSH0001 sidecar and fail to compile with `--via-tape`. | v0.5.140 to v0.5.141 | v0.5.142 |

## New Features and Improvements

- Both backends now identify an output file still in use and tell you to stop the running program before rebuilding it.
- The libc-pull scanner avoids pulling unused library code into the compiler. The six-target guard now checks the `scanf` family as well as numeric conversion helpers.
- The Windows x86_64 default-backend function-pointer benchmark replaces the temporary relative limit with a permanent 500 ps per-call limit on added indirect-call cost. It compares matched layouts over five rounds each and takes the median across eight layouts. This is a benchmark limit, not a latency guarantee.
- Track L M2 is **partial**. Linux x86_64 and Intel macOS now compile floating-point literals from a shared, compressed Tape payload. The other three shipped slices still use native code. Windows x86_64 unwind metadata and explicit ARM64 instruction-cache synchronization remain outstanding.

## Known issues

- The Tape backend on Windows x86_64 cannot reliably unwind structured exceptions (SEH) through Tape frames. Use the default backend for these callbacks. A fix is planned for v0.5.143.
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

### Windows x86_64: calling `write`, `read` or `lseek` through a function pointer can expose or overwrite memory

**Security impact.** With the default back end on Windows x86_64, a program that takes the address of `write`, `read` or `lseek` and calls it through the pointer gets a wrong third argument. cx gives no message when it compiles the program.

- `write` can write more bytes than asked. The extra bytes are memory of the process. They go to the file, pipe or other program that the descriptor is connected to, and can contain passwords, keys or other private data.
- `read` can store more bytes than asked and overwrite memory after the buffer.
- `lseek` can move to a wrong position, so that later reads and writes use the wrong part of the file.

**What to do.** Call the function by its name. When a pointer is needed, take the address of a small wrapper function of your own that calls `write`, `read` or `lseek` by name. When the pointer is a variable outside a function, declare the pointer `static`: without `static`, v0.5.140 to v0.5.154 have another error for such pointers (KI-154-OP4). `--via-tape` is not a way around: it refuses the address of `write`.

If a program built with an affected release already runs and uses such a pointer, rebuild it with this change. Find the files, pipes and logs that it wrote through the pointer, check who can read them, and replace passwords and keys that may have been written there.

**Releases.** `write`, `read` and `lseek` called through a function pointer are affected in v0.5.140 to v0.5.154 (not affected in v0.5.100 to v0.5.116 or v0.5.118 to v0.5.139; `open` with a mode is affected in v0.5.154 only). Calls by name are not affected in any of these releases. Other system functions with three or more arguments may have the same error; not all of them were tried.

**How it was checked.** All programs were compiled with `-b win/x86_64` and run in a Windows program loader on Linux. Nothing was run on Windows itself. v0.5.117 was not available and was not tried. Windows arm64 was not run.

**Status:** Fixed in v0.5.155. Recompile affected programs with v0.5.155; upgrading the compiler alone does not fix existing binaries.

## Freeze evidence

- Thin slice: M1 done (v0.5.140); M2 partial (v0.5.142: lnx/x86_64 + osx/x86_64; rest v0.5.143).
- `check-thin-slice` output: `Thin slice: M1 done (target v0.5.140), shared 2%`
- Batch 4 APE run 50576333024: four shared entries, 113,936 shared bytes, zero alerts. The unsigned package was 5,049,296 bytes. All six targets verified the same digest.
- The installed payload matched native conversion on 1,000,000 Linux x86_64 cases and 100,000 Intel macOS cases with seed `0x123456789abcdef1`. Both targets detected the ties-to-even rounding mutation and passed read-only cache, concurrent cold start, cache repair and missing or corrupt sidecar checks.
- Behavioural run 50576332935: native specifications passed on all six targets. The Windows x86_64 benchmark measured 220.6 ps of additional cost per call.

## Platform Status

Final platform results and checksums are recorded after qualification and signing.
