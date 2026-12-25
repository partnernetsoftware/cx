# cx v0.5.143 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.143`
- **Pinned `cx-pkgs` commit**: `54d9f8638295b6124aab4de12ebd332e71e60876`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

The release uses the same filenames as v0.5.142: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Behaviour Changes

- Both backends reject user identifiers beginning with `__cx_` (`CXM-reserved-prefix`). Rename them. The F11 override `--cx-internal` is for runtime builds and tests only; it is not inherited by child compilations.
- Qualified `#pragma cx dock` directives are now errors (`CXM-pragma-dock-removed`), not warnings. Use bare `#pragma cx dock` instead.
- On Darwin, use `#pragma cx import "libSystem" fcntl` with a matching C prototype to request a library binding. Only the declaring translation unit opts in. Other units retain their inline system calls. Conflicting prototypes and unpatched Mach-O thunks are rejected.
- On glibc Linux x86_64, programs naming `dlopen` or `dlsym` use the System V ABI for indirect host calls and callbacks on both backends (S3). Passing a variadic CX callback is rejected with `CXM-sysv-variadic-callback`; internal variadic calls are unchanged.

## Fixed In

| Issue | Affected releases | Fixed in |
|---|---|---|
| On Windows x86_64, a structured exception raised through a Tape callback could crash the process before reaching the host handler. Tape now unwinds these frames correctly. | v0.5.142 | v0.5.143 |

## New Features and Improvements

- Darwin lowers plain `errno` reads through the thread-local error accessor. Both backends preserve the value in nested expressions, including functions with an odd number of eight-byte stack locals.
- The first two pure C library batches move string and character operations, integer conversion, string duplication, environment and temporary-file helpers into `base/libc/`. Tape now supports `strpbrk` from `<string.h>`.
- The Linux x86_64 host ABI checks are mandatory; `facts/o1-host-observed.tsv` has no outstanding cases. The boundary suite checks both backends against GCC and rejects variadic callbacks.

## Known issues and scope

- Run host library code on the main thread. S3 does not cover musl or Linux arm64.
- Track L M2 remains partial. It ships on `lnx/x86_64` and `osx/x86_64`. The remaining three slices (`win/x86_64`, `lnx/arm64` and `osx/arm64`) are scheduled for v0.5.144.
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

## Verification changes

- `tools/check-base.cx` checks plain C99 compilation, compares results with the host libc and rejects stubs. Dedicated `pkgs-check/**` pushes test a pinned package revision against a selected APE artifact without starting the regular compiler workflows.
- Tape timing alternates default-first and Tape-first pairs (ABAB sampling). Each benchmark uses the pooled median of paired Tape/default ratios. Independent medians remain diagnostic. The freeze check retains 138 samples and the 1.06 geometric-mean ceiling.
- Mutation shard 6 uses eight workers. The rounding mutation keeps the exact halfway cases and uses 2,000 generated cases; the separate million-case check remains in place.

## Size report

`SIZE_BUDGET` reports growth rather than rejecting a build on size alone. Invalid package layouts, corrupt data and failed source restoration still block release. These are unsigned build measurements, not signed download sizes.

| Component (bytes) | v0.5.142 | v0.5.143 | Change |
|---|---:|---:|---:|
| Standalone x86_64 ELF | 2,585,144 | 2,675,200 | +90,056 |
| Standalone arm64 ELF | 3,183,904 | 3,285,152 | +101,248 |
| APE | 5,049,296 | 5,209,664 | +160,368 |
| Windows x86_64 slice | 2,550,784 | 2,636,288 | +85,504 |
| Linux x86_64 slice | 577,552 | 596,770 | +19,218 |
| Linux arm64 slice | 586,161 | 604,329 | +18,168 |
| macOS x86_64 slice | 598,816 | 617,471 | +18,655 |
| macOS arm64 slice | 617,924 | 636,719 | +18,795 |
| Linux arm64 shared ELF before compression | Not tracked | 3,194,624 | Not comparable |
| Mini bootstrap | 678,688 | 702,976 | +24,288 |

The S3 step added 104,736 bytes to the APE. Every host compiler carries the Linux x86_64 code generator for cross-compilation. The Windows slice stores that code uncompressed; Linux and macOS slices are compressed. The S3 increase in the mini bootstrap came from embedded compressed sources, not its native launchers. Darwin imports and the other compiler changes account for the remaining net growth.

## Freeze evidence

The generated table below describes the pre-freeze Batch 4 candidate `e09764d7` (tree `2535bf13`). It is not a sign-off on the freeze commit. Final qualification and signed checksums are recorded separately.

## Platform status (auto-generated from run 50612995066)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
