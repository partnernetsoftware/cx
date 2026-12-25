# cx v0.5.127

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `c75d1bcc09d876ef22ca18c86a790dbd13bae283`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.127

| Area | Change |
|---|---|
| Darwin x64 & ARM64 Tape lowering + strict phased W^X | Implemented Mach-O Tape image emission and native execution on macOS x86_64 and ARM64 (`6f12599`, `cb2bb9d`), with strict RW-to-RX `MAP_JIT` transitions on Darwin ARM64 (`3470e21`) and stage-by-stage `CX_TAPE_TRACE` diagnostics (`50b2750`, `72982ec`), while keeping bootstrap compatible with seeds lacking JIT imports (`241f4bd`). |
| Windows x64 & ARM64 PE64 Tape lowering | Added Windows PE64 Tape lowering and `CXTB` writer primitives (`.pdata` unwind metadata, `DIR64` and ARM64 `ADRP+ADD` relocations, entry call target fix, and 6-target smoke gates; `a72c2a3`, `9d90117`). Note: the CLI does not yet wire Windows in-memory Tape execution, and Windows Tape explicitly refuses `stdio`. |
| Win64 12-argument `ms_abi` function pointers | Extended x86_64 Win64 `ms_abi` function pointers and entries to 12 arguments (`a415a31`), unblocking 7-12 argument Win32/NT API calls in `cx-pkgs` `std/sys/`. |
| Tape R4 build-time & `hash` STLF optimization | Shared Tape image ABI across x64 and ARM64 (`0c23512`), optimized Tape frontend hashing and lowering (`754fa19`, `c75d1bc`), bringing R4 Tape self-host compile ratio from ~`1.80x` down to `1.492` (`1.492486794 <= 1.60`, R7 `1.575` / `1.574881210 <= 1.65`, ratchet tightened to `1.60x`) and improving `hash` benchmark STLF behavior. Remote CI on `c75d1bcc` landed on `Intel(R) Xeon(R) 6975P-C` (`46/46` geomean `1.262` / `1.261764027 <= 1.30`, `bench/hash.c` `1.352` / `1.351964517 < 1.58`, ratchet tightened to `geomean <= 1.30x`; no AMD EPYC runner was sampled on `c75d1bcc`, so AMD EPYC remains unverified). |
| Versioned Tape build & bench target tables | Added `facts/tape-build-targets.tsv` (`v0.5.126=3000`, `v0.5.127=1600`), set `v0.5.127` Tape benchmark target to `1.30x` (`1ce9a39`), added explicit missing/duplicate version diagnostics in `tools/check-tape-d6.cx`, and added explicit missing-version diagnostics in `tools/check-tape-bench.cx` (duplicate rows in `tape-bench-targets.tsv` are rejected without a separate diagnostic; `e9c8b9d`). |
| Assembly/builtins policy & Track L promotion | Published `plans/asm-and-builtins.md` (A1-A4 compatibility, L0b Tape intrinsics, `facts/builtins-support.tsv` single source of truth) and updated `prd.md` to promote Track L (tight per-target bootstrap slices + Tape AOT shared cache, targeting ~50% APE size reduction) as the primary optimization direction starting after v0.5.127. |

## Build and package

- The bootstrap compiler is pinned to the signed public v0.5.125 release (`6a63fe9`).
- **APE binary size**: The five-slice APE grew from signed v0.5.126 (`4,350,608` bytes) to unsigned v0.5.127 (`4,494,912` bytes; `+144,304` bytes, `+3.32%`), exceeding the routine 2% per-release line due to two planned hard-condition additions: (1) Darwin x64/ARM64 Mach-O Tape lowering + `MAP_JIT` W^X runtime, and (2) Windows x64/ARM64 PE64 Tape lowering + `.pdata`/relocation emitter. Both attribution summaries are recorded in the v0.5.127 release evidence; reclaiming this size (~50% reduction) is the primary goal of Track L starting in v0.5.128. Final signed size and SHA-256 checksums will be populated at release promotion.

## Platform status (snapshot from c75d1bcc run 49322348029)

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

- v0.5.125 passed on a 360 Security Guard host with no alerts; other 360 environments have not been re-tested.
- File-scope `extern` variable and function declaration `__asm__("label")` bindings remain incomplete (tracked as bug fix A1 in `plans/asm-and-builtins.md` for v0.5.128).
- Built-in `realpath` on the default x86_64/arm64 backends copies the input path verbatim instead of resolving symlinks/`..` or returning `NULL` + `ENOENT` for nonexistent paths, and built-in `strftime` emits `%a`/`%b` literally (fixed in v0.5.128).
- Default x86_64 codegen rejects struct-member pointer arithmetic (`run.queue + n`), local struct-array aggregate initialization mixing a struct variable copy with a braced element (`{one, {"[", 1}}`), and `&(*pp)->x` / `&f(x)->m` address-of forms (fixed in v0.5.128).
- Default Linux x86_64 prelude `malloc` (`__cx_pg_alloc`) dereferences the negative `mmap` return value on OOM instead of returning `NULL` with `errno = ENOMEM`, and pre-populated POSIX constants (such as `R_OK`) silently shadow user `enum` definitions when `<unistd.h>` is not included (fixed in v0.5.128).
- Default x86_64 and arm64 backends reject local variables whose names shadow an earlier file-scope `typedef` (such as `step` or `result` across modules; fixed in v0.5.128).
- On default `x86_64`, struct array member extents that fail integer constant evaluation (e.g. `static const int` such as `PX_VMESS_CHUNK_MAX`) or evaluate to `<= 0` are silently laid out with length `1` instead of being rejected, causing a silent wrong `sizeof` and potential memory out-of-bounds on write (fixed in v0.5.129 with `CXM-array-extent` refusal; workaround: use `#define`, a true `enum` constant, or an integer literal).
- Recursive directory removal helpers lack built-in repository/root boundary guards (`cx_rmtree` / `cx_rmtree_under` guard enforcement added in v0.5.129).
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
