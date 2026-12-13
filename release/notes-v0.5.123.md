# cx v0.5.123

- Code and tools snapshot: `18a702d196f170be2b09e08abae75590eab8b2cc`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed

Win64 indirect calls through native function pointers now use the Windows calling convention. This fixes the issue reported in v0.5.122 for functions resolved at runtime with `GetProcAddress`. Rebuild affected programs and declare the function pointer and callback types with the matching Windows annotations, such as `WINAPI` and `CALLBACK`.

The native probe exercised calls into Windows, callbacks into cx code, and calls back into Windows. Both [Windows ARM64](https://github.com/partnernetsoftware/cx/actions/runs/49167856568/job/151251479833) and [Windows x64](https://github.com/partnernetsoftware/cx/actions/runs/49167856568/job/151251479843) reported `WIN_FNPTR PASS`.

## Tape libc coverage

The libc surface check previously missed two functions that Tape already supported: `strdup` and `strncpy`. Of 17 tracked functions, 2 are present and 15 remain missing (`present=2 gaps=15`). This corrects the report rather than adding new libc implementations. The `--via-tape` end-to-end tests passed 12/12 on Linux x64 and 12/12 on Linux ARM64 under QEMU.

## Build and package

- The bootstrap compiler is pinned to the signed public v0.5.121 release. The maximum lag remains two versions.
- The [unsigned five-slice APE candidate](https://github.com/partnernetsoftware/cx/actions/runs/49167856458) measured 4,164,608 bytes, up 30,304 bytes from the unsigned v0.5.122 candidate. This excludes the signature. The release assets above give the final signed size.

## Platform status (auto-generated from run 49167856568)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| linux-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |

## Known issues

Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag cx.com as HEUR/QVM202; false-positive appeal is in progress.
