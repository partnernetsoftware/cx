# cx v0.5.119

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- Code and tools snapshot: `30e29520f68fc82999caa6af55836c20d960588d`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Source compatibility: function calls

Calls that previously compiled silently with the wrong number of arguments now fail when a function prototype is visible (C99 6.5.2.2p2). For example:

```text
cx: CXM-arity sy_write_file expected 4, got 3
```

Compare the call with the prototype. Supply any missing arguments or remove extra ones. For example, `int f(void);` requires exactly zero arguments. A declaration without a prototype (`int f();`) or a K&R definition with an empty parameter list does not trigger this check. For variadic functions, cx checks only that all fixed arguments are present.

## Fixed-In Summary

| Issue | Fix in v0.5.119 | Commit |
|---|---|---|
| Incorrect argument counts accepted in v0.5.116 and v0.5.118 | Logic and Tape diagnose calls that violate a prototype. | `30e29520` |
| Four calls to `ty_ptr(void)` passed two unused arguments | The NN tape emitter calls `ty_ptr()` without changing pointer defaults. | `ecd27c68` |
| A second `getenv` lookup overwrote the first result on Windows ARM64 | Preserve two consecutive successful results. | `c9007a6a` |
| Windows test tools could not verify private directories on x86_64 | Use the Win64 calling convention for the NetAPI calls used in account verification. | `a6c834cb`, `40834254` |
| Darwin socket address layout differed from the native ABI | Use Darwin length and family fields in `sys.netraw`. | `8cff1af2` |
| Nightly aggregation lost successful shards after `--failed` reruns | Match successful jobs to available artifacts, including those from earlier attempts. Reject missing shards. | `530d82cd` |

## Runtime and standard library

- **Windows ARM64 environment variables.** The embedded runtime now alternates between two buffers. A second successful `getenv` call no longer overwrites the first result. Copy the first value before a third call if you still need it. Recompile affected programs to pick up the fix. The paired lookup test passed on both Windows architectures.
- **Darwin socket addresses.** The `cx-pkgs` pin advances to `c1fa6696`. On macOS, `sys.netraw` now reads and writes the native length and family bytes for IPv4, IPv6 and Unix-domain addresses. Unix socket paths can contain up to 103 bytes before the terminating NUL. This adds address conversion only: `sy_sock_have()` remains false and raw socket calls still return `-ENOSYS` on Darwin.

## Build and verification

- **APE checks on version branches.** Pushes to `v0.5.*` branches now build the APE, check all six slice budgets and the uncompressed Linux ARM64 ELF budget, and run native probes. Branch pushes do not create drafts, sign assets, run the release gate or publish releases.
- **Parallel syntax checks.** The Linux x86_64 host-compiled syntax gate runs in two workers under the existing time limit. Both must succeed. On Linux x86_64 the workers covered 275 and 306 distinct cases, matching all 581 cases in the serial run.
- **Private Windows test directories.** The syntax matrix, generated C tests and differential oracle now verify the directory access control list (DACL) after setting it. They reject a directory unless the protected DACL grants inheritable full access to the current user alone. Both Windows architectures passed these checks.
- **Deletion audit.** `no-test-shrink` now verifies that the replacement code recorded for each reviewed deletion still exists. Moving an intact block is allowed; removing or changing it fails the audit.
- **Bootstrap compiler.** Builds now pin the signed `v0.5.118` bootstrap by SHA-256. The maximum lag remains two versions.
- **Release workflow.** This branch incorporates the signing controller from `main`. The APE matrix no longer signs or publishes from a tag. The separate `release-sign-publish.yml` workflow on `main` verifies the candidate before signing and publishing it.
- **Project roadmap.** `prd.md` now includes the roadmap. The previous requirements and roadmap are archived under `archive/docs/` and `archive/plans/`.

## Platform status (auto-generated from run 49093881220)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |

These are [native product checks](https://github.com/partnernetsoftware/cx/actions/runs/49093881220) for the code snapshot above, not signing or publication results.

## Known issue

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

The NetAPI fix is specific to the Windows test tools. On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention. There is no supported user-facing workaround yet (tracked for v0.5.120).
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
