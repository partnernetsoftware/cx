# cx v0.5.132 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.132`
- **Pre-freeze parent commit**: `2a5cce568a8c5b793a3b6a9f25fa1a6c9dad33e7` (has `refs/tags/v0.5.131` as an ancestor: verified)
- **Pinned `cx-pkgs` commit**: `d2069f396e08f480516f68597e4d10c300acbb39`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Highlights

- **macOS 26 / Apple Silicon Embedded Ad-Hoc Code Signature (`0b24aabf`)**:
  - Fixed `SIGKILL` (`rc=137`) on macOS 26 / Apple Silicon (including M4 Pro) when running extracted `osx/arm64` Mach-O images from `cx.com`. All `osx/arm64` Mach-O binaries emitted by `cx` and packed into `cx.com` now carry an embedded ad-hoc `LC_CODE_SIGNATURE` with per-page SHA-256 CodeDirectory hashes, verified by `tools/check-darwin-arm64-codesig.cx` (including 1-byte tamper negative control) and native `codesign --verify -vv` on M4 Pro.
  - Workaround for previously released `v0.5.128` through `v0.5.131` on Apple Silicon: `codesign -s - ~/.cache/cx/cx-*`.
- **Windows Per-Function PE Unwind Tables (`.pdata`/`.xdata`) & G1E Waiver Revocation (`1522b5cb`, `5efe2adb`, `fb4d127a`)**:
  - Emitted per-function `.pdata`/`.xdata` unwind metadata across all four Windows paths (`default` and `--via-tape` on `win/x86_64` and `win/arm64`), including ARM64 extended `.xdata` headers for >31 epilogs (`>65535` fail-closed), ARM64 default `.xdata` placed in `.pdata` tail so `.rdata`/`.bss` RVAs never shift, and `ms_abi` inline call fix preserving `rbp` via `rbx`.
  - Reserved a 64 KiB thread stack guarantee (`SetThreadStackGuarantee(65536)`) at entry across all four Windows paths (`default` and `--via-tape` on `win/x86_64` and `win/arm64`) and narrowed G1E stack-overflow probing: AMD x86_64 (`CPUID 0xD.0 EBX <= 4096`) and Windows ARM64 strictly require `20/20` `0xC00000FD` (`AV=0`); only `win/x86_64` with `CPUID 0xD.0 EBX > 4096` and active entry `guarantee >= 65536` has a narrow `v0.5.132` waiver (expires `v0.5.133`, owner `agy0`) accepting paired `0xC0000005`.
  - Added native `RtlLookupFunctionEntry` + `RtlCaptureStackBackTrace` active-stack unwind verification on both Windows targets (`WIN_PE_UNWIND PASS neg_controls=9`).
- **ARM64 User Struct Capacity, Windows UCRT Constants & C1 W1 TLS Hard Refusal (`ff33015f`, `a89dcf5e`, `a849a609`)**:
  - Expanded ARM64 user struct capacity (`A64_USER_STRUCTS`) from `124` to `512` across 5 record banks and added missing Windows UCRT constants (`ETIME`, `ENODATA`, `ENOTSUP`, `INT_MAX`, `INT32_MAX`), unblocking `cx-pkgs` `apps/px/px.cx` on ARM64.
  - Landed C1 W1 fail-closed refusal for unsupported thread-local storage specifiers (`_Thread_local` / `__thread`) with syntax-matrix and Windows C11 oracle coverage.
- **Tape Performance Optimizations & Gate Targets (`860d6ad9`, `42ea7f7a`, `44707ec8`, `262203ab`)**:
  - Tape x86_64 `imul r32` fusion for paired `shl64`/`sar64-32` + `and 0xffffffff` (`860d6ad9`) and zero-copy line reader / inline token scan in the Tape codec (`42ea7f7a`) measured Intel Xeon 6975P-C 5-bench geomean `1.0273` on `42ea7f7a` and `linux-arm64` R4 compile ratio `1.4321` on `fb4d127a`.
  - Tightened `v0.5.132` freeze gates: x86_64 bench `<= 1.06`, x86_64 R4 `<= 1.260` (`1260` milli), ARM64 R4 `<= 1.600` (`1600` milli). Set `v0.5.133` targets: x86_64 bench `<= 1.06`, x86_64 R4 `<= 1.200` (`1200` milli), ARM64 R4 `<= 1.550` (`1550` milli).
  - Added non-blocking Valgrind `3.22.0` Callgrind `Ir` shadow gate (`facts/tape-bench-ir-shadow.tsv`) and paired DT/TD shadow metrics (`7350df3b`).
- **Standard Library (`cx-pkgs` `d2069f39`) & Release/CI Hardening (`2a5cce56`, `482dfe61`, `67fc1552`, `5d29226a`)**:
  - Upgraded `std.lock.tsv` to `d2069f396e08f480516f68597e4d10c300acbb39` (D9 `std/sys/fs.cx` Darwin relative `self-path` fix and synced API docs).
  - Hardened release chain: fetch `tape-bench` artifact strictly from its producing attempt (`482dfe61`, fail-closed); defer annotated tag creation until `publish-draft` prechecks pass (`67fc1552`); brought lane-verified M4 Pro self-hosted runner `r9` (`CX_CACHE_DIR`, `chmod 500`, full Behavioural + APE) into `v0.5.132` (`5d29226a`).

## Fixed In

| Area | Issue | Fixed In |
|---|---|---|
| macOS 26 / Apple Silicon | Extracted `osx/arm64` Mach-O from `cx.com` killed with `SIGKILL` (`rc=137`) due to missing `LC_CODE_SIGNATURE` (workaround for `v0.5.128`–`v0.5.131`: `codesign -s - ~/.cache/cx/cx-*`) | `v0.5.132` (`0b24aabf`) |
| Windows PE Unwind / G1E | Missing per-function `.pdata`/`.xdata` unwind metadata on Windows x64/ARM64; added per-function unwind tables, 64 KiB entry `SetThreadStackGuarantee`, native `RtlCaptureStackBackTrace` + `RtlLookupFunctionEntry` active-stack probing, and strict `20/20` `0xC00000FD` on AMD (`<= 4096` XSAVE) and ARM64 (narrow `v0.5.132` AMX waiver for `win/x86_64` `CPUID 0xD.0 EBX > 4096` with entry `guarantee >= 65536`, expires `v0.5.133`) | `v0.5.132` (`1522b5cb`, `fb4d127a`) |
| ARM64 Struct Capacity & Win UCRT | Merged translation units exceeding 124 structs rejected on ARM64; missing Windows UCRT `ETIME`/`ENODATA`/`ENOTSUP` constants | `v0.5.132` (`ff33015f`) |
| Thread-Local Storage (C1 W1) | Unsupported `_Thread_local` / `__thread` specifiers not fail-closed | `v0.5.132` (`a89dcf5e`) |
| Darwin `self-path` (D9) | `std/sys/fs.cx` Darwin relative `self-path` resolution defect | `v0.5.132` (`2a5cce56` -> `cx-pkgs` `d2069f39`) |

## Known Limitations

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- **Intel Xeon (AMX) stack overflow exit code**: Starting in `v0.5.132`, Windows binaries reserve a 64 KiB thread stack guarantee at entry so stack overflow reports `0xC00000FD`; on some Intel Xeon (AMX) CPUs (`win/x86_64` with `CPUID 0xD.0 EBX > 4096`), this has not yet been confirmed on native hardware, where stack overflow may still report `0xC0000005` (the process still terminates with no silent wrong value; narrow G1E waiver applies only when `CPUID 0xD.0 EBX > 4096` and entry `guarantee >= 65536`, expires `v0.5.133`, owner `agy0`; AMD `<= 4096` and ARM64 strictly require `20/20` `0xC00000FD`).
- **Tape Windows native Rtl unwind verification**: Tape Windows binaries (`--via-tape` on `win/x86_64` and `win/arm64`) currently use shared structural `.pdata`/`.xdata` verification backed by negative controls rather than native `RtlLookupFunctionEntry`/`RtlCaptureStackBackTrace` frame-by-frame runtime probing (owner: `agy0`, scheduled for `v0.5.134` review).
- **C1 W2a**: Thread-local storage lowering (C1 W2a) is deferred to `v0.5.133`.
- **Host C Library ABI Defects (scheduled as `v0.5.134` P0 items 1-4)**: Triggered when calling host C library functions through function pointers or `dlsym` (`cx` built-in libc paths are not affected):
  - `x86_64` nested call sites do not maintain 16-byte stack alignment (`rsp % 16 == 8`);
  - `osx/x86_64` indirect calls returning `double` do not read from `xmm0`;
  - `x86_64` variadic calls do not set `%al`;
  - `osx/arm64` variadic arguments are passed in registers instead of on the stack.
- **Default backend `atexit` handlers not invoked (B3, scheduled for `v0.5.134`)**: Programs compiled with the default backend do not invoke handlers registered with `atexit`, both on returning from `main` and on explicit `exit()` calls (measured on Linux x86_64; workaround: compile with `--via-tape`).
- **Windows non-ASCII command-line arguments (scheduled for `v0.5.135`)**: On Windows, programs that read narrow `argv` may receive non-ASCII arguments in the active code page rather than UTF-8. Characters not representable in that code page may be lost.
- **x86_64 host variadic calls via function pointer (mixed int/float)**: Calling a host SysV x86_64 variadic function through a function pointer with mixed integer and floating-point arguments may pass incorrect argument values.
- **Struct-member function pointer calls returning floating-point values**: On x86_64 and ARM64 default backends, calling a struct-member function pointer that returns a floating-point value produces a silent wrong value with no diagnostic (e.g. `a.f(2, 1.5) * 2.0` returns garbage instead of `7.0`; measured on Linux x86_64); fixed in `v0.5.135`.
- **Silent no-op `sleep()` on Linux x86_64 default backend**: Calls to `sleep()` compiled with the Linux x86_64 default backend are silently turned into a no-op returning `0` without sleeping and with no compiler diagnostic; fixed in `v0.5.135`.
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- **Windows `--via-tape` direct POSIX file calls**: Calling POSIX file functions directly under `--via-tape` on Windows returns `ENOSYS` at runtime instead of failing at compile time; changed to compile-time refusal (`CXM-unimplemented-builtin`) in `v0.5.135`.

## Freeze & Release Chain Record

- **Lane verification (`lane/win-unwind-fix`)**: Behavioural run `49731483458` and APE run `49731483524` verified Windows unwind and dual-Windows G1E `20/20` FD before landing on `v0.5.132`.
- **Deferred tag creation (`67fc1552`)**: The release tag `v0.5.132` is now created at the final step by `publish-draft` via the GitHub API after all prechecks pass. Normal releases do not require manually pushing a tag; if draft creation or asset upload fails after the tag is created, do not delete the tag—re-run `publish-draft` idempotently on the exact same commit.

## Platform Support

- `linux/x86_64`, `linux/arm64`, `darwin/x86_64`, `darwin/arm64`, `windows/x86_64`, `windows/arm64` (native 6-target CI + APE multi-target binary).
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
