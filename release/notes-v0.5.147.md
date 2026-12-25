# cx v0.5.147 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.147`
- **Pinned `cx-pkgs` commit**: `a51cca11c42fefc95b731b57076b5545ac3a8e8a`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Fixed In

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| On macOS ARM64, programs that read directories could abort at startup because dyld could not resolve `__getdirentries64`. Both backends were affected. Rebuild affected programs to import `___getdirentries64`. | v0.5.146 | v0.5.147 |

## Behaviour Changes

- Linux Tape: `exit()` from a non-main thread now ends the whole process with the requested status. Previously it ended only the calling thread. Returning normally from a thread still ends only that thread.
- Windows Tape supports Win32 calls with up to 20 arguments, including mixed floating-point and stack arguments. Winsock calls now report UCRT errors: a nonblocking receive with no data returns -1 with `EWOULDBLOCK` (140).
- On Windows, invalid file descriptors now return -1 with `EBADF` instead of terminating the process. Both backends use `_wrmdir`; removing a nonempty directory reports `ENOTEMPTY` (41).
- On Windows and POSIX, `cx_rmtree_under` refuses deletion with status 3 if it cannot determine or resolve the current directory. It preserves the error and leaves the tree intact. On Windows this includes a UNC current directory; use a drive-letter working directory instead.
- Both backends support `__builtin___clear_cache` (p12). For real signal handling (q09), unsupported default-backend calls now report `CXM-real-signal-legacy`; use `--via-tape` on supported Unix targets.
- `cx_rmtree_under` on Windows: drive-less `\\?\` paths no longer skip the cwd guard. For a mapped working directory without a usable final drive path, deletion requires evidence that it is on another volume and that none of its parent directories is the deletion root.
- Linux Tape supports `pread` and `pwrite` and resolves compatible user declarations of runtime functions. Program-defined library functions take precedence over built-ins; external definitions of reserved names produce a warning.
- On macOS ARM64, the default backend handles block-scope declarations of imported functions such as `setpgid` and preserves negative integer results across compilation units.

## Size report

In a matched Linux ARM64 self-build, folding deferred immediates reduced the Tape code segment by 447,652 bytes (about 447 KB). The image fell from 5,739,016 to 5,280,264 bytes. The native same-host benchmark geomean went from 1.1235 to 1.1323; this was a size improvement, not a measured speedup.

The unsigned six-target `cx.com` grew from 5,325,344 to 5,453,760 bytes across the release, including expanded Windows host support. The mini bootstrap grew from 732,784 to 750,768 bytes.

The bootstrap compiler is temporarily pinned to v0.5.145 to avoid the v0.5.146 macOS directory-reading regression. The pin will move to v0.5.147 after publication.

## Known issues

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

## Verification

All 13 previously recorded pointer-width refusals were resolved without extending their deadlines. The Linux x86_64 width matrix matched all 400 cases. The backend comparison now checks the module inventory: 151 modules across six targets, with 897 dual successes, seven registered splits and two known dual failures. CI retired Namespace runner labels in favor of GitHub-hosted runners.

## Freeze evidence

The generated table describes the verified mapped-directory fix `af87e757` (same tree as version head `5ddd0689`), not the subsequent freeze commit.

## Platform status (auto-generated from run 50738793096)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
