# cx v0.5.119

- Code and tools snapshot: `8cff1af25f3b7cbebfabd1ea3d62b621e2553002`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Runtime and standard library

- **Windows ARM64 environment variables.** The embedded runtime now alternates between two buffers. A second successful `getenv` call no longer overwrites the first result. Copy the first value before a third call if you still need it. Recompile affected programs to pick up the fix. The paired lookup test passed on both Windows architectures.
- **Darwin socket addresses.** The `cx-pkgs` pin advances to `c1fa6696`. On macOS, `sys.netraw` now reads and writes the native length and family bytes for IPv4, IPv6 and Unix-domain addresses. Unix socket paths can contain up to 103 bytes before the terminating NUL. This adds address conversion only: `sy_sock_have()` remains false and raw socket calls still return `-ENOSYS` on Darwin.

## Build and verification

- **APE checks on version branches.** Pushes to `v0.5.*` branches now build the APE, check all six slice budgets and the uncompressed Linux ARM64 ELF budget, and run native probes. Branch pushes do not create drafts, sign assets, run the release gate or publish releases.
- **Parallel syntax checks.** The Linux x86_64 host-compiled syntax gate runs in two workers under the existing time limit. Both must succeed. On Linux x86_64 the workers covered 275 and 306 distinct cases, matching all 581 cases in the serial run.
- **Private Windows test directories.** The syntax matrix, generated C tests and differential oracle now verify the directory access control list (DACL) after setting it. They reject a directory unless the protected DACL grants inheritable full access to the current user alone. Both Windows architectures passed these checks.
- **Deletion audit.** `no-test-shrink` now verifies that the replacement code recorded for each reviewed deletion still exists. Moving an intact block is allowed; removing or changing it fails the audit. Against `v0.5.116`, the audit covered 26 files and 521 deleted lines, with 0 open reviews.

## Known issue

On Windows x86_64, indirect calls through native function pointers obtained at runtime (such as via GetProcAddress) do not follow the Win64 calling convention, and there is no supported user-facing workaround yet (tracked for v0.5.120).
