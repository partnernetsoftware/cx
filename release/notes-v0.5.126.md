# cx v0.5.126

- Code and tools snapshot: `20b93375bf8318f858d48416d9bf915c19283844`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.126

| Area | Change |
|---|---|
| Linux x64 Tape block AOT cache (CXTB v1) | Enabled on Linux x64 only and only under `cx run --via-tape` (not the default compile path; macOS and Windows sinks are scoped for v0.5.127). Lowered Tape modules are cached as `CXTB` v1 block data files (`plans/p5-aot-block-cache.md`) with position-independent `.text`, per-block GOT, and W^X mapping; cross-process cache reuse and product loader verified by `check-tape-block-cache`. |
| SHA-256 and 32-bit rotate lowering | Optimized `cx_sha256` (~187 MB/s) and added native 32-bit rotate lowering on x86_64 and ARM64, alongside Tape read-buffer tuning that brought R4 Tape build time ratio to `2.03x` on `20b93375` (CI run `49271083682`, version target `<= 3.0x`, ratchet `<= 2.6x`). |
| Tape performance and ratchets (R4/R5/R7) | Added `check-tape-build-ratchet` (R4 build time and R7 image size) and `check-tape-bench` CPU telemetry + per-round timings. Remote CI (`49271083682`): R5 bench geomean `1.266` (`<= 1.45` v0.5.126 target met, daily ceiling `<= 1.55`, ratchet tightened to `1.45`); `hash` `1.496` (`<= 1.58` daily ceiling; tracking target `1.15` not met on CI EPYC host vs `0.91-1.02` locally, deferred to v0.5.127); R7 image size `1.58x` (ratchet tightened from `1.89x` to `1.65x`); `t1==t2==t3` fixed point. Corrected `tools/check-tape-bench.cx` to match the established policy (`geomean <= 1.45` is the freeze gate; `hash <= 1.15` is a tracking target while `hash <= 1.58` remains enforced). |
| C99 preprocessor macro arguments | Raised C99 preprocessor macro argument limit to >=127 (`C99-5.2.4.1`), verified by oracle and conform gates. |
| Built-in POSIX `<limits.h>` | Defined POSIX limits (`PATH_MAX`, `NAME_MAX`, `PIPE_BUF`, `SSIZE_MAX`, `IOV_MAX`) in the built-in `<limits.h>` across all six targets (`_WIN32` `PATH_MAX=260`, `__APPLE__` `1024`, Linux `4096`), fixing tools such as `safe-rm.cx`. |
| Readable file-open diagnostics | Driver now reports `cx: <path>: <reason>` with preserved `errno` / `GetLastError` (`rc=2`) on missing file, directory, or unreadable path instead of `GetLastError=0` / `failed to read planned units`. |
| C99 and POSIX conformance suite (Phase 1a/1b/2) | Extended `check-c99-features.cx` and `check-posix-features.cx` for dual v1/v2 feature tables; added `tools/gen-conformance-spec.cx` (`--check` drift gate) generating `spec/c99.md` and `spec/posix.md`; mapped 262/263 `tests/c99-conform/` cases to `facts/c99-features.tsv`; added non-blocking nightly/manual `.github/workflows/conformance.yml` with `tools/ci-conformance.cx` (Unix runs `c99-conform`, Windows records `SKIP` in Phase 2). |
| Release signing safety | Stage 1 (`mode=sign-only`) now rejects any pre-existing version tag that disagrees with the signing source commit before signing; `mini-boot` limit is tracked in `facts/size-baseline.tsv` (measured `478,640 B`, `goal 307,200 B` unchanged). |

## Build and package

- The bootstrap compiler is pinned to the signed public v0.5.124 release (`de36545770b460e90483afb4db67c634936b60c74892199c5415f363c3a6e57a`).
- The [unsigned five-slice APE candidate](https://github.com/partnernetsoftware/cx/actions/runs/49271083682) measured `4,326,896` bytes (`+1.799%` vs signed v0.5.125 `4,250,432` bytes; G3 `a707f4c6cf98fa77c61b7c69b52884d93eb6e29d6a521b6cdf95b1b6f8076a77`; APE SHA-256 `165498236ec2f51d99f5b3dcf1f6c8b08ec08372d5c62ae6fdde39d5f33de45f`). This excludes the signature; see the release assets above for the final signed size and checksums.

## Platform status (auto-generated from run 49271083620)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| windows-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |

## Known issues

- v0.5.125 passed on a 360 Security Guard host with no alerts; other 360 environments have not been re-tested.
- `src/cx_codegen_x86_64.cx` stubs 1-arg `atexit(fn)` as a no-op on Windows x64 (tracked alongside UCRT `_register_onexit_function`).
