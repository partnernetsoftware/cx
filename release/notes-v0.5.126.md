# cx v0.5.126

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `6f98784402205d1566b16393f8179a08dad58ca3`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.126

| Area | Change |
|---|---|
| Linux x64 Tape block AOT cache (CXTB v1) | Enabled on Linux x64 only, only under `cx run --via-tape`, and explicitly opt-in via `CX_TAPE_BLOCK_CACHE=1` (not the default compile path; macOS and Windows sinks are scoped for v0.5.127). Lowered Tape modules are cached as `CXTB` v1 block data files (`plans/p5-aot-block-cache.md`) with position-independent `.text`, per-block GOT, and W^X mapping; cross-process cache reuse and product loader verified by `check-tape-block-cache`. |
| SHA-256 and 32-bit rotate lowering | Optimized `cx_sha256` (~187 MB/s) and added native 32-bit rotate lowering on x86_64 and ARM64, alongside Tape write buffering that brought R4 Tape build time ratio to `1.807-1.907x` across 4 remote CI runs on `6f987844` (version target `<= 3.0x`, ratchet `<= 2.6x`). |
| Tape performance and ratchets (R4/R5/R7) | Added `check-tape-build-ratchet` (R4 build time and R7 image size) and `check-tape-bench` CPU telemetry + per-round timings. Across 4 consecutive green remote CI runs on `6f987844` (all landed on `Intel(R) Xeon(R) 6975P-C`, R7 `1.581x`, ratchet tightened to `1.65x`, `t1==t2==t3`): run `49283253229` (geomean `1.190`, hash `1.417`, R4 `1.817`), run `49284515089` (geomean `1.252`, hash `1.418`, R4 `1.907`), run `49286577636` (geomean `1.218`, hash `1.413`, R4 `1.807`), run `49286978053` (geomean `1.201`, hash `1.414`, R4 `1.862`). R5 geomean met the v0.5.126 target `<= 1.45` (ratchet tightened from `1.55` to `1.45`). `hash` passed daily ceiling `<= 1.58` on all 4 Xeon runs (tracking target `1.15` deferred to v0.5.127). Corrected `tools/check-tape-bench.cx` to match the established policy (`geomean <= 1.45` is the freeze gate; `hash <= 1.15` is a tracking target while `hash <= 1.58` remains enforced). |
| C99 preprocessor macro arguments | Raised C99 preprocessor macro argument limit to >=127 (`C99-5.2.4.1`), verified by oracle and conform gates. |
| Built-in POSIX `<limits.h>` | Defined POSIX limits (`PATH_MAX`, `NAME_MAX`, `PIPE_BUF`, `SSIZE_MAX`, `IOV_MAX`) in the built-in `<limits.h>` across all six targets (`_WIN32` `PATH_MAX=260`, `__APPLE__` `1024`, Linux `4096`), fixing tools such as `safe-rm.cx`. |
| Readable file-open diagnostics | Driver now reports `cx: <path>: <reason>` with preserved `errno` / `GetLastError` (`rc=2`) on missing file, directory, or unreadable path instead of `GetLastError=0` / `failed to read planned units`. |
| C99 and POSIX conformance suite (Phase 1a/1b/2) | Extended `check-c99-features.cx` and `check-posix-features.cx` for dual v1/v2 feature tables; added `tools/gen-conformance-spec.cx` (`--check` drift gate) generating `spec/c99.md` and `spec/posix.md`; mapped 262/263 `tests/c99-conform/` cases to `facts/c99-features.tsv`; added non-blocking nightly/manual `.github/workflows/conformance.yml` with `tools/ci-conformance.cx` (Unix runs `c99-conform`, Windows records `SKIP` in Phase 2). |
| Release signing safety | Stage 1 (`mode=sign-only`) now rejects any pre-existing version tag that disagrees with the signing source commit before signing; `mini-boot` limit is tracked in `facts/size-baseline.tsv` (measured `479,504 B`, `goal 307,200 B` unchanged). |

## Build and package

- The bootstrap compiler is pinned to the signed public v0.5.124 release (`de36545770b460e90483afb4db67c634936b60c74892199c5415f363c3a6e57a`).
- The [unsigned five-slice APE candidate](https://github.com/partnernetsoftware/cx/actions/runs/49283253229) measured `4,334,848` bytes (`+1.986%` vs signed v0.5.125 `4,250,432` bytes; G3 `8efbb281b776857e93ae77bb988e83bf1b225341ab113b1c8151747feb5f2279`; APE SHA-256 `750970b2cb66303014c5a17654f962a92cadba7d7d4355ce33312f1837f99938`). This excludes the signature; see the release assets above for the final signed size and checksums.

## Platform status (auto-generated from run 49283252805)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- Tape `hash` benchmark on AMD EPYC: all 4 post-fix CI runs on `6f987844` landed on `Intel(R) Xeon(R) 6975P-C` (`hash=1.413-1.418`) and none landed on AMD EPYC. Before the fix (`910f67dc`), `hash` measured `1.816` on EPYC 7763 and `1.768` on EPYC 9V74. Whether post-fix `hash` stays `<= 1.58` on AMD EPYC is unverified; tracked for v0.5.127 (per-CPU telemetry and optimization toward the `1.15` tracking goal).
- v0.5.125 passed on a 360 Security Guard host with no alerts; other 360 environments have not been re-tested.
- `src/cx_codegen_x86_64.cx` stubs 1-arg `atexit(fn)` as a no-op on Windows x64 (tracked alongside UCRT `_register_onexit_function`).
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
