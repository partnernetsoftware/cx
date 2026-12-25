# cx v0.5.146 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.146`
- **Pinned `cx-pkgs` commit**: `ae5535cc01ff4114ce31a5965764f0c51c578183`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Fixed In

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| Windows used Linux values for EBADMSG and EOVERFLOW (74 and 75) instead of UCRT values (104 and 132), along with 34 other mismatches. | v0.5.145 | v0.5.146 |

## Behaviour Changes

- Linux ARM64 (`lnx/arm64`) now supports `dlopen` and `dlsym` through dynamic ELF and the AAPCS64 host interface with `--via-tape` only. The default ARM64 backend rejects these calls with `CXM-dynamic-elf-target` and recommends Tape.
- Windows: 34 additional errno constants were corrected to UCRT values (ENOSYS 38->40, ENAMETOOLONG 36->38, EWOULDBLOCK 11->140, among others). Code comparing errno numerically on Windows sees different values. Prefer symbolic names and recompile. EAGAIN remains 11. The cx extensions ESHUTDOWN, ESTALE and EDQUOT use 141, 142 and 143, respectively, outside the UCRT set.
- Fixed a one-ulp underestimate in `pow(10,-5)` on both Tape architectures and the default ARM64 backend. Small integer powers now use repeated squaring when the intermediate products are exact.
- Both backends support `__builtin_return_address(0)`. Tape can take the address of a later function in the same unit; Windows x86_64 still requires a prototype.
- On Linux, Tape supports alternate signal stacks, coroutine switches and clone stacks. Programs with machine code in `.text` use the platform calling convention for indirect calls. Overflow on the main stack still reports a location and exits with status 125.
- Tape recognizes ETIME, reserves more room for call arguments in large frames and resolves `getdirentries64` for recursive directory removal on macOS.

## Known limits

Windows Tape `rmdir` still reports ENOSYS. The default x86_64 backend rejects stores such as `(&a[0])[2] = 7` with `CXM-group-subscript-store`; use `--via-tape`. The base library seal is deferred to v0.5.149.

- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

## Size report

On native Linux ARM64, sharing the alternate-stack check reduced the Tape-to-default compiler image ratio from 1.717 to 1.698 (5,738,672 / 3,379,680 bytes) in Batch 2. The final batch measured 1.69733 against a limit of 1.700.

Unsigned cx.com grew from 5,275,168 to 5,325,344 bytes. Linux ARM64 host calls and forward function addresses added 45,408 bytes; return addresses, stack handling and diagnostics added 6,016. Directory and ABI changes added 1,824. The final errno and power changes reduced the package by 3,072. These are batch deltas, not individual function sizes. The mini bootstrap grew from 724,112 to 732,784 bytes.

## Known issues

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

The generated table describes pre-freeze version head `4cb99b9c`, not the subsequent freeze commit.

## Platform status (auto-generated from run 50696422465)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| plan-matrix | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | SKIPPED | - |
| windows-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
