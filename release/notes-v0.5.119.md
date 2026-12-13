# cx v0.5.119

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

The NetAPI fix is specific to the Windows test tools. On Windows x86_64, general indirect calls through native function pointers obtained at runtime (for example, via `GetProcAddress`) still do not follow the Win64 calling convention. There is no supported user-facing workaround yet (tracked for v0.5.120).
