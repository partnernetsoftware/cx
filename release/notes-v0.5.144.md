# cx v0.5.144 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.144`
- **Pinned `cx-pkgs` commit**: `ae5535cc01ff4114ce31a5965764f0c51c578183`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Fixed In

| Issue | Affected releases | Fixed in |
|---|---|---|
| The reserved-name check rejected `#ifdef __cx__` in user code. Both backends now accept the check and predefine `__cx__` as 1. | v0.5.143 | v0.5.144 |

## Behaviour Changes

- Use `#ifdef __cx__` or `#if defined(__cx__)` to select cx-specific code. The `__cx_` prefix remains reserved for internal names.
- On macOS, calls in a unit declaring a libSystem import bind to libSystem even when another unit defines the same name. Importing and defining the same function in one unit is rejected with `CXM-import-defined-locally`. Prototypes are compared by ABI width and floating-point class, not typedef spelling. Linux arm64 now ignores inactive Darwin import pragmas like Linux x86_64.
- Tape now recognizes `ENOTSUP`. Both backends use the target value: 95 on Linux, 45 on macOS and 129 on Windows. This also corrects the default x86_64 backend on macOS and Windows.

## Track L and startup

M2 is complete on all five shipped slices. Windows x86_64, Linux arm64 and macOS arm64 join Linux and macOS x86_64 in sharing the floating-point literal parser. Concurrent cold starts publish cache entries atomically.

M3-1 moves the PE emitter into one shared payload. Startup verifies the directory, including every payload digest. Each payload is verified before use. A damaged PE payload stops Windows compilation before output is written but no longer prevents Linux compilation.

## Size report

Unsigned package sizes, in bytes. The Windows slice is uncompressed; the Unix slices are compressed.

| Component | v0.5.143 | v0.5.144 | Change |
|---|---:|---:|---:|
| cx.com | 5,209,664 | 5,185,600 | -24,064 |
| Windows x86_64 | 2,636,288 | 2,607,616 | -28,672 |
| Linux x86_64 | 596,770 | 589,594 | -7,176 |
| Linux arm64 | 604,329 | 597,384 | -6,945 |
| macOS x86_64 | 617,471 | 609,172 | -8,299 |
| macOS arm64 | 636,719 | 629,006 | -7,713 |
| Mini bootstrap | 702,976 | 710,416 | +7,440 |

M2 completion and the other changes before M3-1 brought the package to 5,230,544 bytes. Sharing PE code then saved 44,944 bytes (43.9 KiB), including the cost of the shared payload and directory. The mini bootstrap carries compressed compiler source, so removing duplicate native code does not give it the same savings.

In the M3-1 prototype, gzip compressed the PE payload to 33,811 bytes versus 85,337 native bytes removed (ratio 0.396). The integrated payload is 33,677 bytes with gzip -9n and 34,498 bytes in the package. Lazy verification reduced startup work. Prototype instruction counts fell 6.01% for W1 and 2.10% for warm W2. A cold W2 cache adds about 318 million instructions once (report-only).

## Known issues and scope

- The base library seal is deferred to v0.5.147.
- Linux arm64 does not yet support `dlopen` host interoperation. A dedicated diagnostic is planned for v0.5.145 and the port for v0.5.146.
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

The generated table below covers the pre-freeze version head `d68daeda`. It is not a sign-off on the freeze commit.

## Platform status (auto-generated from run 50642063070)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| windows-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
