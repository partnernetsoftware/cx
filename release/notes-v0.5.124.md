# cx v0.5.124

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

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

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag cx.com as HEUR/QVM202; false-positive appeal is in progress.
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
