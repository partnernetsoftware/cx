# cx v0.5.120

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

Some 360 Security Guard environments may falsely flag cx.com as HEUR/QVM202. False-positive appeal and further PE structure convergence are in progress.

On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention.
