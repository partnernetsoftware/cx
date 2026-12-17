# cx v0.5.126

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

- Tape `hash` benchmark on AMD EPYC: all 4 post-fix CI runs on `6f987844` landed on `Intel(R) Xeon(R) 6975P-C` (`hash=1.413-1.418`) and none landed on AMD EPYC. Before the fix (`910f67dc`), `hash` measured `1.816` on EPYC 7763 and `1.768` on EPYC 9V74. Whether post-fix `hash` stays `<= 1.58` on AMD EPYC is unverified; tracked for v0.5.127 (per-CPU telemetry and optimization toward the `1.15` tracking goal).
- v0.5.125 passed on a 360 Security Guard host with no alerts; other 360 environments have not been re-tested.
- `src/cx_codegen_x86_64.cx` stubs 1-arg `atexit(fn)` as a no-op on Windows x64 (tracked alongside UCRT `_register_onexit_function`).
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
