# cx v0.5.145 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.145`
- **Pinned `cx-pkgs` commit**: `ae5535cc01ff4114ce31a5965764f0c51c578183`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Fixed In

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| Default backends could silently misinterpret large enum constants. Values from 2^31 through UINT_MAX now use unsigned int when the enum fits. Wider or mixed ranges requiring a wider type are rejected with `CXM-enum-range` rather than truncated. | v0.5.144 | v0.5.145 |
| Windows Tape could use data addresses one page too low when the entry jump pushed the unwind table across a 4 KiB boundary. This affected ARM64 page-relative references and x86_64 DIR64 references. Recompile affected programs. | v0.5.143, v0.5.144 | v0.5.145 |

## Behaviour Changes

- Tape supports wide enum values, including implicit increments beyond 32 bits. It diagnoses overflow and ranges that cannot share a supported integer type.
- Tape bounds, stack and arena traps report a source location or internal function name and exit with status 125, even without stdio. Tape and the ARM64 default backend recognize trailing one-element arrays used as flexible storage. Fixed two-element arrays retain bounds checks.
- Tape no longer moves a conditional array check ahead of the branch guarding the access. This fixes a false trap in SQLite when a deeper B-tree requires rebalancing. The regression inserts and counts 300,000 rows.
- Windows Tape now lays out the entry jump before fixing addresses. A change in section or import RVAs between passes stops output with `CXM-pe-layout-drift`.
- Tape and the ARM64 default backend use the shared C implementation of `strcat`. Taking the address of `strlen` now works on both backends. Nested `pclose` calls wait for the matching child.
- C99 7.13 is **partial**. Both backends implement `setjmp` and `longjmp`, including the zero-to-one return rule. This is not a claim of complete C99 library support.
- Tape can place constant integer objects in executable, read-only `.text` sections (p13). The tested machine-code entry takes no arguments. Rebuild cached Tape objects: the codec and lowerer build ID is now `cx_tape_codec:14a19302b9630c98+cx_lower_x64:1854f8fcdd02954e`.
- Linux ARM64 rejects unsupported dynamic loading with `CXM-dynamic-elf-target`. For local alignment above 16 bytes the default backends recommend `--via-tape`.

## Base probe checkpoint and scope

On Linux x86_64, a pass required exit status zero and stdout byte-identical to the host C compiler's output. The default backend passed 7/13 and Tape passed 10/13. Both passed q07, q19, p13, p10, q16, q08 and q20. Only Tape passed p08, q09 and q10. These results do not imply the same coverage on other targets.

Both backends intentionally reject p05 (`CXM-thread-local-unsupported`) and q18 (`CXM-pthread-unsupported`). The remaining probe, p12, still fails on `__builtin_return_address`.

W2a now tests Linux join after the worker has already exited and cleared its thread ID, in addition to the blocking case. Windows stack work remains open under `C1-W2a-win-stack-145` for v0.5.146. The base library seal remains deferred to v0.5.147.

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

## Size report

Unsigned sizes in bytes. The Windows slice is uncompressed; Unix slices are compressed.

| Component | v0.5.144 | v0.5.145 | Change |
|---|---:|---:|---:|
| cx.com | 5,185,600 | 5,275,168 | +89,568 |
| Windows x86_64 | 2,607,616 | 2,654,208 | +46,592 |
| Linux x86_64 | 589,594 | 599,314 | +9,720 |
| Linux arm64 | 597,384 | 607,229 | +9,845 |
| macOS x86_64 | 609,172 | 620,409 | +11,237 |
| macOS arm64 | 629,006 | 640,601 | +11,595 |
| Mini bootstrap | 710,416 | 724,112 | +13,696 |

The first batch added 12,624 bytes to cx.com. Enum, trap, runtime and PE changes in the second added 50,992 bytes. The final batch, including non-local jumps and callable runtime functions, added 25,952 bytes. These are package deltas, not isolated function sizes. The mini bootstrap also carries compressed compiler source.

## Freeze evidence

The generated table covers the pre-freeze version head `353d091d`. It is not a sign-off on the freeze commit.

## Platform status (auto-generated from run 50671642251)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| plan-matrix | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
