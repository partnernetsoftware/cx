# cx v0.5.130

- Code and tools snapshot: `261ac074` (`std.lock.tsv` -> `cx-pkgs` `14c91ad6`)
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.130

| Area | Change |
|---|---|
| `strerror` & ARM64 `atexit` linkage | Replaced the default x86_64 `"err"` stub with standard Linux/Darwin `strerror`/`perror` tables, enabled `atexit` across all ARM64 targets (extending `prelude-six-target`), and removed the resolved macOS x86_64 `perror` oracle baseline entry (`1d4c1de`, `12e8fe1`). |
| `__builtin_expect_with_probability` & C11 atomics (A3b P3) | Implemented C11 atomic builtins across native and Tape backends (`be72a43`) and fixed `__builtin_expect_with_probability` to return its first argument across all 6 native targets and Tape (`292c480`). |
| T3a G1b2 six-target Tape extension coverage | Added table-driven `tools/check-tape-extensions.cx` over `facts/builtins-support.tsv` (79 supported + 1 refused, freestanding exit-code assertions on all 6 native targets including dual Windows; `6cc86db`, `2a061a2`). |
| T3a G1c dual-Linux native Tape self-hosting | Extended `tools/check-tape-d6.cx` for native `lnx/x86_64` and `lnx/arm64` 3-generation self-hosting (`t1==t2==t3`, `T3` vs default byte-identical output, 5 negative controls) with per-architecture build ratchets (`facts/tape-build-ratchet-arm64.tsv`; `863d5b9`, `3fa6405`, `b389ca1`). |
| T3a G1d Tape standard API link coverage (`481/481`, `0` ratcheted gaps) | Added `tools/check-tape-api-coverage.cx` and `facts/tape-api-gaps.tsv` ratchet, then cleared all 91 Linux Tape API link gaps (`91 -> 67 -> 32 -> 0`, `linked_default=481`, `linked_tape=481`, `host_cb_skipped=41`, link-coverage gate rather than full semantic coverage of all symbols): record arguments/returns/callbacks (`37a49e6`), 35 core/TTY/socket/endian symbols (`8162d28`), and 32 `sys.net` symbols with glibc-parity `gai_strerror` and IPv4/IPv6 `inet_pton` (`799fdb6`), plus the 40-symbol `RUNTIME_SYM_PARITY` gate (`695dae8`, `706c06d`). |
| T3a G1e six-target structural limits & Windows Tape hardware stack frames | Added `tools/check-tape-struct-limits.cx` (depth, stack exhaustion, 32 KiB large frame, VLA, 16-arg, 4-level nested call, 33-arg exact diagnostic refusal) across all 6 native targets (`29b819f`), and switched Windows Tape PE (`TapeRuntime.win=1`) from fixed 4096 B static `.bss` frames to hardware stack frames (`__tape_get_sp`/`__tape_set_sp`), resolving `0xC0000005` on deep recursion (`7081a08`, `ca25a49`). |
| Windows Tape UCRT `stdio` imports | Aligned Windows Tape PE imports with UCRT `stdio` (`261ac074`). |
| Offline `px.exe` qualification & signing workflow | Added manual `px.exe` qualification and signing workflow for offline review (`9f1f175`). |

## Known issues in earlier releases fixed here

- `v0.5.129`: Default x86_64 `__builtin_expect_with_probability` could return `0` when the first argument was non-zero (fixed in `v0.5.130`).
- `v0.5.129`: Default x86_64 `strerror` returned a placeholder `"err"` string on Linux/Darwin and `atexit` was missing on ARM64 targets (fixed in `v0.5.130`).
- `v0.5.129`: Windows Tape freestanding PE used a 64 KiB static `.bss __stk` with 4096 B/frame stride, crashing with `0xC0000005` on recursion depth >16 (fixed in `v0.5.130` via hardware stack frames).

## Build and package

- The bootstrap compiler is pinned to the signed public `v0.5.128` release (`build/bootstrap-pin.tsv`).
- `std.lock.tsv` is pinned to `cx-pkgs` `14c91ad6` with generated headers and `build/seed-ifaces.h` verified.
- Tape performance freeze targets met on `261ac074` (`lnx/x86_64` host): `tape-bench` `geomean = 0.9978 <= 1.08` (`exact=46/46`, `neg_controls=7`) and `TAPE_BUILD` `freeze=1` `R4 = 1.1470 <= 1.30` (`R7 = 1.5124 <= 1.65`); next release (`v0.5.131`) targets `bench <= 1.06` (`facts/tape-bench-targets.tsv`) and `R4 <= 1.28` (`facts/tape-build-targets.tsv`).
- Final signed APE size and SHA-256 checksums will be populated at release promotion.

## Platform status (6-target native CI)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-x86_64 | pending | PENDING | To be populated from freeze commit CI run |
| windows-arm64 | pending | PENDING | To be populated from freeze commit CI run |
| macos-arm64 | pending | PENDING | To be populated from freeze commit CI run |
| linux-x86_64 | pending | PENDING | To be populated from freeze commit CI run |
| linux-arm64 | pending | PENDING | To be populated from freeze commit CI run |
| macos-x86_64 | pending | PENDING | To be populated from freeze commit CI run |

## Known issues

- `cx run --check` is a runtime check for UAF and double-free on Linux `lnx/x86_64` and `lnx/arm64` only; `cx build` artifacts do not carry runtime heap checks, and macOS/Windows `--check` currently refuses with exit code `2`.
- On native `win/x86_64`, stack-exhaustion termination currently yields `0xC0000005` (20/20 on the default-backend 20-run probe on `20918e8f`, with Tape matching the first default-backend exit code, vs 20/20 `0xC00000FD` on `win/arm64`); a `v0.5.130`-only temporary exception is enforced by `VERSION` in `tools/check-tape-struct-limits.cx` and scheduled for root-cause fix (`SetThreadStackGuarantee`) in `v0.5.131`.
- On Windows, fd 0-2 default to CRT text mode (translating `\n` to `\r\n` on stdout/stderr); to be fixed in v0.5.131.
- Under `cx -run`, `cx_write(path, buf, len)` resolves to the raw `write` syscall instead of the whole-file helper and returns `-1`; to be fixed in v0.5.131.
- Guard-page `heap-oob` detection, static borrow/alias analysis, and T3a G1f remain planned for `v0.5.131`.
- On macOS x86_64, the default backend's launch-vector accessor returns null for environment and `apple[]` entries after `argv`. This can prevent the bundled filesystem module from finding the executable path; ordinary `getenv` uses a separate environment pointer.

## Known Issues

- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
