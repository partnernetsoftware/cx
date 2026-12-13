# cx v0.5.121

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

Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag cx.com as HEUR/QVM202; false-positive appeal is in progress.

On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention.
