# cx v0.5.125

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `5f1f82d3850d0c5661ecfc6dc394bfe112f92676`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.125

| Area | Change |
|---|---|
| CLI argument pass-through | Implicit `.cx` script mode forwards following arguments verbatim to the guest program, except when `-o`, `-E`, `-cx-plan`, or `-cx-interface` immediately follows the `.cx` file; explicit `-run` retains multi-source behavior; multi-file `.c` mode forwards arguments after the first non-source, non-option token; `--` remains explicit separator. |
| Execution-only diagnostics | The `security software may have blocked or quarantined` hint now appears only when execution is blocked (`CreateProcess` / mapping / start errors), never on compile-stage file read or argument errors. |
| Windows x64 in-process `cx run` hardening | (1) Check `VirtualProtect` return value and release mapping + fall back to disk on failure; (2) register `.pdata` via `RtlAddFunctionTable` / `RtlDeleteFunctionTable` and fall back to disk on non-empty TLS directory; (3) run `_initterm` constructors (verified with dual constructors matching disk output byte-for-byte); (4) install VEH crash diagnostics reporting exception code and faulting address. |
| Tape IR & lowerers (Linux x64 / ARM64) | Native stack frames (removes 255-frame recursion cap); ARM64 branch relaxation; closed the remaining 13 tracked libc surface gaps (4 already present, now `present=17 gaps=0`); `tape-selfhost` fixed point `t1==t2==t3`, with default-built and T3-built compilers emitting byte-identical output on the same probe. |
| Tape performance (D2) | `tape-bench` (`daily` mode geomean, same-tool calibrated start `2.04x`, not every individual case `<= 1.60x`): local `1.35-1.37x` and remote CI `1.4056x` (run `49223559174`), both `<= 1.60x` (v0.5.125 ratchet PASS). D2 self-compile: measured `1.43-1.52x` (`<= 3.00x` PASS). Tape compile time ratio: ~`10.5x` (recorded only, monotone non-increasing). |
| Linux AOT executable cache | `cx run --via-tape` caches whole executables on Linux x64/ARM64 with companion `.sha256` integrity verification, rejecting corrupt or malformed sidecars and rebuilding cleanly. |
| CI observability & mini-boot | `prepush-gates` reports `BUDGET_EXHAUSTED` with truncated/undispatched gate lists on 86s budget exhaustion and uploads `gate.log` artifacts on first failure; `tape-selfhost` runs in its own APE matrix job; `mini_boot.com` measured `463,968 B` (`goal 307,200 B` unchanged). |

## Build and package

- The bootstrap compiler is pinned to the signed public v0.5.123 release.
- The [unsigned five-slice APE candidate](https://github.com/partnernetsoftware/cx/actions/runs/49223559174) measured `4,234,672` bytes (SHA-256 `9d93a7a281c3438e868956fdb9344deaa56280ebf61a86d3adb0d3fbac6a22fb`). This excludes the signature; see the release assets above for the final signed size and checksums.

## Platform status (auto-generated from run 49223559137)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag `cx.com` as `HEUR/QVM202`; false-positive appeal is in progress.
- `src/cx_codegen_x86_64.cx` stubs 1-arg `atexit(fn)` as a no-op on Windows x64 (tracked for v0.5.126 alongside UCRT `_register_onexit_function`).
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
