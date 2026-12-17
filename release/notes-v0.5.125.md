# cx v0.5.125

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

- Windows PE structure has been aligned with mainstream linker conventions, but some 360 Security Guard environments may still falsely flag `cx.com` as `HEUR/QVM202`; false-positive appeal is in progress.
- `src/cx_codegen_x86_64.cx` stubs 1-arg `atexit(fn)` as a no-op on Windows x64 (tracked for v0.5.126 alongside UCRT `_register_onexit_function`).
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
