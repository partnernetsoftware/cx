# cx v0.5.128

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `0867db4a` (+ `std.lock.tsv` -> `cx-pkgs` `ed25d4606fe8c3882f8cdead40a5ebde330c04e8`)
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Fixed in v0.5.128

| Area | Change |
|---|---|
| `cx -run` argument passthrough & shebang support | Fixed `cx -run` so arguments after the first source file are passed verbatim to the script (including `.cx`/`.c` filenames and `-`-prefixed flags such as `-v` / `--help` in shebang scripts), while preserving multi-source `cx -run a.cx b.cx -- args` compatibility. |
| Assembly A1 + A2 & Track D `builtins-support` gate | Implemented file-scope `extern` variable and function declaration `__asm__("label")` bindings (A1) and empty compiler memory barriers `__asm__ volatile("" ::: "memory")` / `__asm__ __volatile__` (A2) across all 6 targets (default + `--via-tape`), plus `facts/builtins-support.tsv` and `tools/check-builtins-support.cx` (Track D). |
| P7 runtime heap safety (`cx run --check`) | Added `cx run --check` (Linux `lnx/x86_64` and `lnx/arm64`, Tape + checked built-in libc) with `mprotect(PROT_NONE)` quarantine (4,096 blocks / 64 MiB), UAF / double-free / invalid-free / unknown-free / realloc forced-move checks (exit code `120`), async-signal-safe `SIGSEGV`/`SIGBUS` handling preserving real non-heap `SIGSEGV`, and dual-layer cache isolation keyed by checked-runtime `src-sha256`. |
| Built-in `realpath`, `strftime`, `malloc` OOM & `cx-pkgs` pin | Replaced default x86_64/arm64 verbatim-copy `realpath` stubs with real POSIX `realpath` + `canonicalize_file_name`, fixed Linux x86_64 `__cx_pg_alloc` OOM to return `NULL` with `errno = ENOMEM` instead of `SIGSEGV`, and bumped `std.lock.tsv` to `cx-pkgs` `ed25d460` (extending `strftime` `%a/%A/%b/%h/%B/%p/%P/%I` and Windows `std`/`pkgs` parity). |
| Compiler front-end & codegen fixes (cxawk / toolfuzz / cxkv) | Fixed default x86_64 struct-member pointer arithmetic (shrinking 14 `pointer-matrix` and 1 `stage-diff` refusals), local struct-array aggregate initialization mixing struct copies and braced elements (unblocking `cx-pkgs/pkgs/regex/check-regex.cx` 1507/1507), `&(*pp)->x` and `&f(x)->m` address-of forms, user `enum` shadowing pre-populated POSIX constants (`R_OK`), and local variables shadowing earlier file-scope `typedef` names on x86_64 and arm64. |
| Tape `bench/hash.c` hot-loop & L0b memory intrinsics | Optimized Tape frontend constant RHS and discarded `x++`/`x--` paths (cutting `bench/hash.c` hot loop from 40 to 31 instructions and eliminating STLF stall), landed L0b Tape memory intrinsics, X1+X2 linking, and refreshed verified NN lowering hashes. |

## Build and package

- The bootstrap compiler is pinned to the signed public release (`VERSION` / `facts/size-baseline.tsv`).
- `std.lock.tsv` is pinned to `cx-pkgs` `ed25d4606fe8c3882f8cdead40a5ebde330c04e8` with `src/cx_libc_gen.cx`, `src/cx_tape_stdio_gen.cx`, `include/unisa_sha256.h`, and `build/seed-ifaces.h` regenerated and verified.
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

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- On macOS x86_64, the default backend's launch-vector accessor returns null for environment and `apple[]` entries after `argv`. This can prevent the bundled filesystem module from finding the executable path; ordinary `getenv` uses a separate environment pointer.

- `cx run --check` is a runtime check for UAF and double-free on Linux `lnx/x86_64` and `lnx/arm64` only; `cx build` artifacts do not carry runtime heap checks, and macOS/Windows `--check` currently refuses with exit code `2`.
- Guard-page `heap-oob` detection and static borrow/alias analysis remain planned for subsequent releases.
- On default `x86_64`, struct array member extents that fail integer constant evaluation (e.g. `static const int` such as `PX_VMESS_CHUNK_MAX`) or evaluate to `<= 0` are silently laid out with length `1` instead of being rejected, causing a silent wrong `sizeof` and potential memory out-of-bounds on write (fixed in v0.5.129 with `CXM-array-extent` refusal; workaround: use `#define`, a true `enum` constant, or an integer literal).
- On default `x86_64`, pointer arithmetic on file-scope scalar pointers (e.g. `static long *g_sp; g_sp + x * 2 * g_nkey`) is refused with `CXM-global-ptr-unproven` (fixed in v0.5.129; workaround: `&g_sp[offset]` or `--via-tape`).
- On default `x86_64`, comma-separated file-scope array declarations with string or braced initializers on subsequent declarators (e.g. `static char a[8] = "x", b[8] = "y";` or `int x = 1, a[3] = {1};`) fail with a codegen error (fixed in v0.5.129; workaround: split into separate declarations or use `--via-tape`).
- On `win/x86_64` and `win/arm64`, `realpath` and `canonicalize_file_name` prelude helpers are not emitted (fixed in v0.5.129 using `CreateFileW(FILE_FLAG_BACKUP_SEMANTICS)` + `GetFinalPathNameByHandleW`, guarded by the 6-target `prelude-six-target` gate).
- Recursive directory removal helpers lack built-in repository/root boundary guards (`cx_rmtree` / `cx_rmtree_under` guard enforcement added in v0.5.129).
- On Darwin (`osx/x86_64` and `osx/arm64`), `fstatat` syscall table entry used `469` instead of `470` (fixed in v0.5.129).
- On `win/arm64` (and `abort` on `osx/arm64`), `strerror` and `abort` prelude helpers are not emitted (fixed in v0.5.129, guarded by the expanded 27-symbol 6-target `prelude-six-target` gate).
- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
