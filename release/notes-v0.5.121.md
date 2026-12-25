# cx v0.5.121

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `1bceeb0147615f9d2176e558a635742ff0013f45`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Windows executables

Rebuild Windows programs to pick up these changes. The PE writer now sizes `.bss` to the program's needs rather than reserving 32 MiB for every image. In the `hello.exe` sample, writable space fell from about 33.55 MB to 4,608 bytes. This is a change in mapped space, not download size. Both Windows targets enforce a 32 MiB upper bound on `.bss`, including internal storage.

## Fixed-In Summary

| Issue | Fix in v0.5.121 | Commit |
|---|---|---|
| Read-only constants and writable objects shared storage | Separate `.rdata` and `.data`, and store imports in `.rdata` instead of a separate `.idata` section. | `022da557` |
| Moving objects between sections could break explicit alignment | Preserve each object's requested alignment across partitions, up to 4,096 bytes. | `4de64422` |
| CRT imports could resolve to the wrong API set | Map UCRT functions to explicit `api-ms-win-crt-*` libraries and reject unmapped imports. | `4198577d` |
| Windows x86_64 lacked function unwind records | Emit `.pdata` entries and prologue-specific `UNWIND_INFO` for supported functions. | `28dd2465` |
| Small programs reserved the full zero-fill allowance | Allocate `.bss` on demand and test both Windows targets at the size boundary. | `bdb978f1`, `1bceeb01` |

## PE/COFF compatibility and verification

- **S0:** The `pe-shape` gate compares 23 properties of the Windows x86_64 compiler and hello program against reference builds. It limits regressions and separately enforces import names, an absent TLS directory when unused, and a content-bound CodeView record. An improvement elsewhere cannot offset a failed mandatory check.
- **S1:** The `CxPe64Image` output interface implements the PE writer boundary described in D7. Read-only and writable data retain their alignment independently.
- **S2:** Windows x86_64 uses a standard CRT startup stub. Windows ARM64 received the import mapping changes, not the new entry stub.
- **S4:** The x86_64 writer derives unwind records from actual prologues and stores the `.xdata` payload in `.rdata`. Function ranges covered 99% of the measured compiler's code. `RtlVirtualUnwind` tests under Wine checked representative frames, not every function on native Windows.
- **S5:** The DOS stub places the PE header at `0x78`. The image records linker version 14.0, OS and subsystem version 6.0, `DllCharacteristics` of `0x8160`, and a 16 MiB stack reserve. Code padding uses `0xCC`. The deterministic RSDS record identifies the build; it does not imply that a matching PDB is shipped.

## Build and roadmap

- The bootstrap is pinned by SHA-256 to signed cx v0.5.120. The maximum lag remains two versions.
- The Linux ARM64 ELF baseline is now 2,240,688 bytes, measured at `03f3e42c`. The [attribution table](https://github.com/partnernetsoftware/cx/commit/0e83703ae7b703d8e6f6fcb4c1e8931c3fbec272) accounts for the 18,720-byte increase since v0.5.118. The 1% allowance and 2,441,991-byte cumulative limit are unchanged.
- `prd.md` incorporates decisions D1 through D9 for making Tape the default backend. This is a roadmap, not a default-backend change in this release.

## Platform status (auto-generated from run 49152492167)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |

These are [native product checks](https://github.com/partnernetsoftware/cx/actions/runs/49152492167) for the code snapshot above, not signing or publication results.

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag cx.com as HEUR/QVM202; false-positive appeal is in progress.

On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
