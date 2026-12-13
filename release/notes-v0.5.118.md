# cx v0.5.118

**Recompile affected programs, especially large ARM64 executables.** Upgrading cx does not correct addresses already encoded in a binary.

- Code and tools snapshot: `f51ba64c9e4e7d578a83c7911710bab2f0a27c5d`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Correctness and compatibility

- **ARM64 function pointers (P0, `15dd5fac`).** This fixes the [known issue in v0.5.116](https://github.com/partnernetsoftware/cx/releases/tag/v0.5.116). On Linux, macOS and Windows ARM64, taking the address of a function roughly 1 MiB or more away could silently truncate the signed 21-bit `ADR` displacement. A call through that pointer could jump to the wrong address. cx now uses `ADRP` + `ADD` for function addresses and rejects displacements it cannot encode. Tests cover forward and backward references, initializers and branch range boundaries. You no longer need to split a program just to keep function addresses within `ADR` range.
- **macOS directory entries (`f604e9b`).** On macOS x86_64, change `entry->d_off` to `entry->d_seekoff`. The old member name is not part of the Darwin SDK. Keep `d_off` on Linux; use a platform-specific accessor in portable code. Both Mac architectures now use Darwin's `dirent` layout, including `d_ino`, `d_seekoff`, `d_reclen`, `d_namlen`, `d_type` and the 1024-byte name array.
- **Linux executable search (`e0de446`).** `execvp` now searches `PATH` in order for bare names instead of searching only a fixed set of directories. This can select a different program. Use an explicit path to bypass the search. Empty components in a nonempty `PATH` denote the current directory. The shell fallback preserves arguments when an executable text file lacks a recognized executable format.
- **Time and command execution (`7e64224`).** `time`, `clock`, `clock_gettime`, `nanosleep` and `system` use target-specific bindings. On macOS, `CLOCK_MONOTONIC` no longer reports wall-clock time. Windows gains clock and sleep support, including handling for long waits and invalid arguments. Headers, generated ABI tables and seed interfaces were updated together.
- **macOS child processes (`c65bb7c`).** Both Mac architectures call `fork` through libSystem so that child initialization hooks run before the child uses functions such as `nanosleep`. Tests cover pipes, interrupted sleeps and signal handling.
- **macOS x86_64 buffered output (`1aa3d58`).** File streams and standard output now use per-stream buffering. Pending output is flushed at exit and short writes are reported as errors. The ignored-SIGPIPE test must run and pass; a suite-wide compile failure is no longer accepted.

## Performance and bootstrap

- **Warm `cx -run` performance restored (`a9c22da`).** Cache hits avoid a redundant directory creation attempt. cx hashes short inputs inline and defers cleanup until exec returns or the cache misses. The private directory and parent symlink checks remain in force. The performance limit stays at 1.10 times the reference.
- **Mini bootstrap (`56e43cd`).** LZ77 searches up to 256 candidates and indexes the full matched span. The size ceiling remains 459760 bytes. The restore check still verifies both source length and SHA-256.

## Verification

- The uncompressed Linux ARM64 ELF size baseline is now 2,221,968 bytes, mainly reflecting the new time bindings; the 1% tolerance, cumulative cap and all six APE slice limits are unchanged.
- The [native product run](https://github.com/partnernetsoftware/cx/actions/runs/49047183374) passed on all six targets. The time suite passed **48/48** checks: ABI, time, clock, monotonic time, real time, sleep, system and the differential oracle on each target.
- Unix CI runs two differential oracle workers in parallel (`f51ba64c`). Both must succeed. Cases and expectations are assigned by the same file name after validation, with the native 40-second budget unchanged. Each Mac accounted for 229 cases. On x86_64 there were 220 matches, 7 expected differences and 2 planned skips. On ARM64 there were 217 matches, 4 expected differences, 6 expected rejections and 2 planned skips.
- The deletion audit checks the base tag, path, count, original line numbers and exact deleted text against closed reviews (`6620b21`). Native specification evidence must match the six expected jobs (`f1efcc2`). These checks do not establish that release assets have been signed or published.

## Known issue

- On Windows ARM64, the embedded runtime `getenv` implementation (`cx_libc_src_a64_win_env`) reuses a single static buffer across calls; callers that need to retain a value across subsequent `getenv` calls must copy it first (tracked for v0.5.119).
