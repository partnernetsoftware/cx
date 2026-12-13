# cx v0.5.122

- Code and tools snapshot: `a64ececfbed201f20c111a90ed6572cf3c45f3a8`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Windows ARM64: five packaged slices, six compiler targets

`cx.com` no longer bundles a native Windows ARM64 slice. On Windows ARM64, the compiler runs under Windows x64 emulation. You can still compile native `win/arm64` programs. The other five slices are Windows x64 and both x64 and ARM64 for Linux and macOS.

The [windows-11-arm smoke test and bootstrap receipt](https://github.com/partnernetsoftware/cx/actions/runs/49161610368/job/151231997815) confirmed that `cx.com` and the first compiler generation ran as x64 (`8664`). The generated smoke program and the next two compiler generations ran as native ARM64 (`aa64`). Generations 2 and 3 were byte-identical (SHA-256 `c55871030ea7605ac2068df85fd5379a2d0d76a3bea6c7352531cf5141ace881`).

The signed v0.5.121 download was 4,641,696 bytes. The unsigned five-slice v0.5.122 candidate measured 4,134,304 bytes, a difference of 507,392 bytes (about 507 KB). This comparison includes the previous signature and excludes the new one. See the release assets above for the final signed size.

## DNS on Linux

Linux x64 and ARM64 now use cx's own DNS resolver for `getaddrinfo`. DNS behavior on macOS and Windows is unchanged. The offline resolver tests ran on Linux x64 and under ARM64 emulation with QEMU.

## Tape backend checks (D6)

Six new CI gates track progress toward a self-hosting Tape backend: `tape-selfhost`, `tape-conform`, `tape-libc-surface`, `tape-depth`, `tape-real-corpus`, and `tape-bench`. They check the compiler build, sample conformance programs, track libc gaps, exercise nesting limits, and test selected real programs and benchmarks. The self-host check still expects the compiler build to be rejected. Passing these gates does not mean Tape can build cx or that Tape is the default backend.

## Platform status (auto-generated from run 49161610492)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |

[Platform check results](https://github.com/partnernetsoftware/cx/actions/runs/49161610492) cover the code snapshot above, not signing or publication.

## Known issues

Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag cx.com as HEUR/QVM202; false-positive appeal is in progress.

On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention.
