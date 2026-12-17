# cx v0.5.124

- Code and tools snapshot: `53fb5b577e43d5bd937a1603a0207644f0baee40`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Windows: cx run

On Windows x64, `cx run` now runs programs in the compiler process by default. This path does not write a temporary `.exe` to the cache directory. If in-process execution is unavailable, cx can fall back to the file-based cache. Set `CX_NO_INPROC=1` to use the previous file-based behavior explicitly.

On Windows ARM64, `cx.com` runs under x64 emulation and uses the same x64 path. A separately built native `win/arm64` compiler running ARM64 programs still uses the standard file-based cache.

The [native Windows x64 job](https://github.com/partnernetsoftware/cx/actions/runs/49185294386/job/151307423457) reported `WIN_RUN_PROBE PASS` and `WIN_RUN_DIAG PASS`. The diagnostics exercise the file-based fallback, including cold and warm cache runs.

## Tape P2

Tape now implements `strspn` and `strcspn`. Of 17 tracked libc functions, 4 are present and 13 remain missing (`present=4 gaps=13`). The `--via-tape` end-to-end tests passed 14/14 on Linux x64 and 14/14 on Linux ARM64 under QEMU.

The `tape-selfhost` gate now requires `--via-tape` to compile the full compiler into an executable ELF, start it and match the reference version output. A compile refusal no longer passes. This check does not establish a multi-generation Tape fixed point.

## Build and package

- The bootstrap compiler is pinned to the signed public v0.5.122 release. The maximum lag remains two versions.
- For version-only bumps, `tools/refresh-version-slices.cx` can refresh Unix gzip slice baselines by up to 16 bytes in either direction per slice. It refuses larger changes or changes to the total package or Windows PE size and leaves the table untouched on refusal.
- The [unsigned five-slice APE candidate](https://github.com/partnernetsoftware/cx/actions/runs/49185294484) measured 4,180,400 bytes. This excludes the signature. See the release assets above for the final signed size.

## Platform status (auto-generated from run 49185294386)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |

## Known issues

Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag cx.com as HEUR/QVM202; false-positive appeal is in progress.
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
