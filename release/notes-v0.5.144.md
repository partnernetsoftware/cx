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
