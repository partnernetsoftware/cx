# cx v0.5.120

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `f109f89726f4c412e517781dd6942f3aa2ce07ce`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Windows executables

Rebuild Windows programs to pick up the new PE/COFF layout. Both the outer Windows PE in `cx.com` and cx-built programs separate executable code from writable data (W^X). The `.reloc` table supports high-entropy address space layout randomization (ASLR), and the images opt into non-executable data pages (NX).

The PE `TimeDateStamp` is a deterministic nonzero value derived from the unsigned image, not the build date. The compiler writes the standard `CheckSum` and combines `VERSIONINFO` and the application manifest in one resource tree. The `PE_HYGIENE` gate checks the layout, resources, integrity fields and relocations.

On x86_64, uninitialized globals now use zero-filled BSS instead of occupying space in the file. This saved 609,280 bytes in the outer Windows x86_64 PE, reducing it to 1,829,376 bytes. This is not the size of the signed download.

## Fixed-In Summary

| Issue | Fix in v0.5.120 | Commit |
|---|---|---|
| Windows `cx run` failures were difficult to diagnose | Report the failing stage, path, operation and Windows error code. Preserve the private-directory fallback and distinguish a child exit code of 127 from a launch failure. | `541b3c49` |
| The Windows probe inferred the image base from a variable's location | Query the loaded module directly and verify the relocated entry address on both Windows architectures. | `8efe58b7` |
| The C bootstrap assumed a 64-bit `long` and binary file output | Keep wide calculations intact on LLP64 hosts and prevent CRLF conversion of executable bytes. | `78fe2069` |
| Uninitialized x86_64 globals inflated binaries | Allocate zero-filled storage while keeping tentative definitions distinct from external declarations. | `f109f897` |

## Build and verification

- Native Windows checks verify the machine type before comparing the second and third compiler generations. Both Windows targets ran at a non-preferred image base.
- `tools/build-win-host.cx` uses Zig 0.13.0 to build a local Windows x86_64 reference compiler twice and compare the results byte for byte. It is not a release asset. The reference comparison against the cx fixed point and the hello test ran under Wine 6, not on a native Windows runner.
- `tools/cx-asm.cx` generates x86_64 and ARM64 assembly listings on demand from `ape-attribution --asm-map` outputs. The listings are for inspection, not assembler input.
- The mini-bootstrap compressor now considers the next input position before choosing a match.
- `mode=sign-only` signs a release candidate without publishing it. Publication requires separate approval of the signed digest, reuses the reviewed bytes without re-signing, and fills in release details from verified receipts.
- If another installation blocks a Defender update, the workflow waits 60 seconds before retrying, up to twice. A successful scan is still required.

## Platform status (auto-generated from run 49129688009)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |

These are [native product checks](https://github.com/partnernetsoftware/cx/actions/runs/49129688009) for the code snapshot above, not signing or publication results.

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

Some 360 Security Guard environments may falsely flag cx.com as HEUR/QVM202. False-positive appeal and further PE structure convergence are in progress.

On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; confirmed on this release). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
