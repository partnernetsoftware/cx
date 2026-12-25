# cx v0.5.140 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.140`
- **Preflight source**: `abd2ee618c56e0cf75a2884e7837c37caa16f59d`
- **Pinned `cx-pkgs` commit**: `54d9f8638295b6124aab4de12ebd332e71e60876`
- Release tag: `v0.5.140` -> `759af8beec68dc1d524cd735d62b02b1a2ed7b4d`
- Release assets (six targets): `cx.com` (5074640 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-19T19:19:46.0520000Z; run 50528843874, attempt 1
- Final SHA-256 checksums: `cx.com` `b4c62a3cf0b971eceac645d88f6459b6e033cc6bf9a0123121c42cc54bace60a`; `SHA256SUMS.txt` `41aa447d92dc47681f223d170b13370f214ec8abb3032cceb9fe04181b08d6d7`; `cx.com.prov.tsv` `eaad997379a8f2f7219843cb969b760f0c4684fac9a513c84c6f608c653e9d34`

## Behaviour Changes

- The deprecated `#pragma cx dock` qualifiers and malformed `#pragma cx use` forms (m8 and m9) are now errors rather than warnings.
- Base surface: escapes 2, nonconformance fixes 0. Windows Tape adds dynamic binding through `sys.winbridge`; Darwin Tape narrows the `sy_syscall6` contract.

## Fixed In

| Issue | Affected releases | Fixed in |
|---|---|---|
| The default x86_64 backend narrowed `double` results from indirect calls to `float`, losing precision. | v0.5.134 through v0.5.139 | v0.5.140 |
| The default x86_64 backend could read incorrect `double` or `float` results from host functions called through arrays of typedef'd function pointers, `(*p)()` or cast expressions (`401b2d3b`). | v0.5.115 through v0.5.139 | v0.5.140 |
| The default x86_64 and Windows ARM64 backends could round `sqrt` one ulp away from the reference result. Both now use hardware square root. | v0.5.100 through v0.5.139 | v0.5.140 |
| Windows Tape `localtime` and `localtime_r` now apply local time-zone and seasonal daylight-saving rules (W1). | Windows Tape | v0.5.140 |
| Static `section(".text")` blobs could fault when placed in non-executable memory under W^X. This release retains the executable placement fix and regression coverage. | v0.5.138 | v0.5.139 |

## New Features and Improvements

- **Track L M1**: Five packaged slices now share one SHA-256-checked `CXSH0001` tail. The initial integration reduced the APE from 5,290,624 to 4,946,432 bytes (344,192 bytes, about 336 KiB). The Batch 4 package is 5,016,672 bytes after subsequent feature additions.
- **Windows Tape dynamic binding (W2)**: `sys.winbridge` can load a DLL, resolve a symbol, inspect the last error and release the library through `LoadLibraryA`, `GetProcAddress`, `GetLastError` and `FreeLibrary`.
- **Win64 Tape function pointers**: T1–T3 support calls across the host ABI, including indirect calls returning structures through a hidden result pointer (`sret`). The Windows x86_64 Tape host interoperation test passed 1/1.
- **Compile timing (M0)**: Set `CX_TIMING=1` for an ahead-of-time compile to report preprocessing, parsing, lowering, linking and total time in microseconds on standard error.
- **Module and consumer matrices**: The module matrix compares default and Tape compilation across six targets. Consumer shapes also test `shape-trade` and the Tape-only `shape-acct` build with SQLite. Compilation does not establish native execution.

## Known issues

- On Windows x86_64, the default backend's host function-pointer correctness fix made unannotated indirect calls about 17% slower than in v0.5.139 in a microbenchmark. Tape is unaffected. The 5% regression limit returns in v0.5.141.

- On Windows x86_64, the default backend rejects casts from host addresses to function pointers returning records with `CXM-win64-fnptr-sret`. Support for the host `sret` convention is planned for v0.5.141. Use `--via-tape` for these calls.
- Darwin Tape numeric dispatch through `sy_syscall6` is deprecated and unsupported. Use named libSystem operations instead. Linux dispatch is unchanged.
- SQLite via Tape on native Windows x64 cannot open database files yet; fix is planned for v0.5.141.
- At preflight, the module matrix recorded 168 matching cells and 18 known splits out of 186. Consumer shapes recorded 8 matching cells and 4 known splits out of 12. Neither matrix introduced new splits or stale exceptions.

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

- Thin slice: M1 done (target v0.5.140), shared 1%
- Batch 4 APE run 50500292345: 3 shared entries, 95,312 shared bytes, zero alerts. All six native receipts identify the same unsigned APE. Behavioural run 50500292338 passed all six native specifications.
- Intel macOS 15 SDK warmup took 5,039 ms against a 19-second limit (job 155821985375). The two SDK fixtures took 855 ms and 341 ms.
- Historical exception: `58b14b7d` recorded only the pre-authorised 16-byte mini-boot increase at version opening (653,712 bytes). It has no `Lane-Ir` or `Lane-APE` trailers and is not a lane qualification record.

- CI notes: two same-SHA Behavioural runs hit harness timing limits (run ids 50527171118, 50527193215), harness fix in .141.
- The hosted freeze rehearsal passed on the tagged source (APE 50527350377, Tape 50527350266, Ir 50527350211). Nightly killed 131/131 mutants. Both Old Windows checks passed.
- On the main merge, Behavioural run 50528822860 exhausted the 86-second Linux dispatch window with six gates undispatched.

## Platform status (auto-generated from run 50527350256)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
