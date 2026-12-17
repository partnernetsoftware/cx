# cx v0.5.133 Release Notes

- **Version**: `v0.5.133`
- **Pre-freeze parent commit**: `4cdf7a4508173b6486e3b24cb5d0a24e23681f22` (has `refs/tags/v0.5.132` as an ancestor: verified)
- **Pinned `cx-pkgs` commit**: `d2069f396e08f480516f68597e4d10c300acbb39`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Highlights

- **RFC 1951 `BTYPE=2` Dynamic Huffman & APE Size Reduction (`997abdb`, `0d1def6`, `5a94156`)**:
  - Added Track L thin-slices M0 design (`plans/track-l-thin-slices.md`), RFC 1951 `BTYPE=2` dynamic Huffman decoding in `cx_inflate`, and dynamic Huffman encoding for Unix APE slices in `ape-pack`: `0d1def6` alone reduced `cx.com` by 374,224 bytes (from `5,032,208` bytes at `v0.5.132` to `4,657,984` bytes), with final `v0.5.133` `cx.com` at `4,682,816` bytes (net `-349,392` bytes vs `v0.5.132`).
- **Bit Operation & Overflow Builtins (`4cdf7a4`)**:
  - Added 30 compiler builtins (`__builtin_popcount`/`l`/`ll`, `__builtin_clz`/`l`/`ll`, `__builtin_ctz`/`l`/`ll`, `__builtin_bswap16`/`32`/`64`, and 18 `__builtin_{s,u}{add,sub,mul}{,l,ll}_overflow` checked-arithmetic builtins) verified across all 6 default targets and both Linux `--via-tape` targets (`lnx/x86_64`, `lnx/arm64`), with strict arity enforcement and negative controls.
- **WebAssembly (`wasm32`) M0 Spike (`c09e922`)**:
  - Added `plans/wasm32-design.md`, `src/cx_lower_wasm32.cx` M0 binary emitter spike, ILP32 `sizeof`/`offsetof` layout gate, and overflow-safe shadow-stack guard (`tools/check-wasm32-m0.cx`).
- **Compiler Correctness & Cross-Target Parity (`33b61fa`, `5f8b8d8`)**:
  - Rejected undeclared formatting aliases (`tx_fmt`, `tx_snprintf`, `sy_printf`, `sy_eprintf`) uniformly across all 48 target/backend/alias cells (reporting `CXM-implicit-function-declaration` on all 6 default targets and both Linux `--via-tape` targets; Darwin `--via-tape` targets reject with `CXM-tape-unsupported`).
  - Completed ARM64 POSIX signal (`SIGHUP`, `SIGQUIT`, etc.) and `win/arm64` network string (`inet_pton`, `inet_ntop`) symbol table parity across all 6 targets (`tools/check-arm64-sym-parity.cx`).
- **Performance Gates, Benchmarks & CI Infrastructure (`a4387bc`, `4267ad8`, `c03d4a0`, `f0ee4f8`, `7d8c11f`, `7df2ee1`, `a4f14a9`, `02a8691`)**:
  - Promoted deterministic Valgrind `Ir` geomean (`<= 1.0351`) to blocking primary gate alongside 6-round freeze wall-clock median (`<= 1.06`).
  - Added the Tape column to `facts/backend-limits.tsv` and a report-only `gcc -O2` column (`fib` only) to `tape-bench`.
  - Switched `v*` and `lane/*` macOS ARM64 CI jobs to the self-hosted M4 Pro runner with hardened queue-retry; switched `px-sign.yml` source checks to authenticated `gh api` (fixes #1); added `curl --retry 3 --retry-all-errors --retry-delay 5` to release downloads; added push concurrency cancellation and `lane/freeze-vN` rehearsal; restricted `bind_candidate` job filtering to blocking probe cells; bumped `VERSION` to `0.5.133` and `bootstrap-pin` to `v0.5.132`.
- **Planning & Documentation (`cb9878a`, `a679729`)**:
  - Updated `prd.md` (marked `nn` paused, added Track L and D10 1:1 threads, aligned `v0.5.132`/`v0.5.133`) and added C1 W2a worker startup/join/Win64 stack guarantee design (`a679729`).

## Fixed In

| Area | Issue | Fixed In |
|---|---|---|
| APE Binary Size | Unix APE slices compressed with fixed Huffman only; added RFC 1951 `BTYPE=2` dynamic Huffman decode/encode (`-374,224` bytes) | `v0.5.133` (`997abdb`, `0d1def6`) |
| Bit & Overflow Builtins | Missing GCC-compatible bit manipulation and checked arithmetic overflow builtins (30 builtins verified on 6 default targets + Linux dual-arch `--via-tape`) | `v0.5.133` (`4cdf7a4`) |
| Implicit Declarations | Undeclared formatting aliases silently accepted on `x86_64` while rejected on `arm64`; now rejected across all 48 cells (`CXM-implicit-function-declaration` on 6 default + Linux dual-arch `--via-tape`) | `v0.5.133` (`33b61fa`) |
| ARM64 Symbol Parity | `osx/arm64` missing `SIGHUP`/`SIGQUIT` and `win/arm64` cross-compile missing `inet_pton`/`inet_ntop`/`SIGPIPE` | `v0.5.133` (`5f8b8d8`) |
| `wasm32` M0 | Initial `wasm32` binary emitter spike, ILP32 layout gate, and overflow-safe shadow-stack guard | `v0.5.133` (`c09e922`) |
| CI & Release Signing | `px-sign.yml` unauthenticated source check (#1); transient curl download failures; `bind_candidate` non-blocking cell filter | `v0.5.133` (`f0ee4f8`, `7d8c11f`, `a4f14a9`) |

## Known Issues

- **C1 W2a**: Thread worker startup and join lowering (C1 W2a) is deferred to `v0.5.134` (design landed in `a679729`; Linux dual-backend implementation has passed native x86_64 and ARM64 verification on `lane/c1-w2a`).
- **Host C Library ABI Defects (scheduled as `v0.5.134` P0 items 1-4)**: Triggered when calling host C library functions through function pointers or `dlsym` (`cx` built-in libc paths are not affected):
  - `x86_64` nested call sites do not maintain 16-byte stack alignment (`rsp % 16 == 8`);
  - `osx/x86_64` indirect calls returning `double` do not read from `xmm0`;
  - `x86_64` variadic calls do not set `%al`;
  - `osx/arm64` variadic arguments are passed in registers instead of on the stack.
- **Default backend `atexit` handlers not invoked (B3, scheduled for `v0.5.134`)**: Programs compiled with the default backend do not invoke handlers registered with `atexit`, both on returning from `main` and on explicit `exit()` calls (measured on Linux x86_64; workaround: compile with `--via-tape`).
- **Windows non-ASCII command-line arguments (scheduled for `v0.5.135`)**: On Windows, programs that read narrow `argv` may receive non-ASCII arguments in the active code page rather than UTF-8. Characters not representable in that code page may be lost.
- **x86_64 host variadic calls via function pointer (mixed int/float)**: Calling a host SysV x86_64 variadic function through a function pointer with mixed integer and floating-point arguments may pass incorrect argument values.
- **Indirect `snprintf` calls**: Calling `snprintf` through a function pointer is not covered by the direct-call fixes. Use a direct call where possible.
- **Struct-member function pointer calls returning floating-point values**: On x86_64 and ARM64 default backends, calling a struct-member function pointer that returns a floating-point value produces a silent wrong value with no diagnostic (e.g. `a.f(2, 1.5) * 2.0` returns garbage instead of `7.0`); fixed in `v0.5.135`.
- **Silent no-op `sleep()` on Linux x86_64 default backend**: Calls to `sleep()` compiled with the Linux x86_64 default backend are silently turned into a no-op returning `0` without sleeping and with no compiler diagnostic; fixed in `v0.5.135`.
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- **Windows `--via-tape` direct POSIX file calls**: Calling POSIX file functions directly under `--via-tape` on Windows returns `ENOSYS` at runtime instead of failing at compile time; changed to compile-time refusal (`CXM-unimplemented-builtin`) in `v0.5.135`.

## Platform Support

- `linux/x86_64`, `linux/arm64`, `darwin/x86_64`, `darwin/arm64`, `windows/x86_64`, `windows/arm64` (native 6-target CI + APE multi-target binary).
