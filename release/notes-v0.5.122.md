# cx v0.5.122

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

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
