# cx v0.5.148 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.148`
- **Pinned `cx-pkgs` commit**: `f86a046daf709e593a909c25a2b82d21b364be9e`
- Release tag: `v0.5.148` -> `471d23d54bbdbd8b411af2ad2b7ec10daf1a936e`
- Release assets (six targets): `cx.com` (5782288 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-21T22:17:19.5990000Z; run 50912289406, attempt 1
- Final SHA-256 checksums: `cx.com` `1f842bb884fca1bd99158590bc6f80bc2bf1c93ddfd86e28dc27200a049e3d17`; `SHA256SUMS.txt` `0f1eccf5d7bcc54b05f1b5da2bbfa833480b455a64dfe0313e4380ecb9764138`; `cx.com.prov.tsv` `14306ddaa584d908a17a04c0e44778f1f2f73dc117060c1fa14cd5ed5f952bbc`

Release files: `cx.com`, `SHA256SUMS.txt` and `cx.com.prov.tsv`.

## Fixed In

| Issue | Confirmed affected releases | Fixed in |
|---|---|---|
| The GNU `\e` escape produced 101 instead of 27. | 87 published releases through v0.5.147 | v0.5.148 |
| Some single-byte character constants above 127 had the wrong sign. | 45 default-backend releases and 30 Tape releases through v0.5.147 | v0.5.148 |
| Plain `char` was unsigned on Windows ARM64 with Tape. | 23 published releases through v0.5.147 | v0.5.148 |
| On Windows x86_64 and ARM64, compiling `__syscall6` with Tape crashed the compiler. It now refuses the call with `CXM-unimplemented-builtin`, exits with status 1 and produces no executable. | v0.5.139–v0.5.147 | v0.5.148 |
| On the default backend, `ftell` could be one byte ahead after `ungetc`, and a seek could leave the pushed-back byte pending. | 52 published releases through v0.5.147 | v0.5.148 |
| On macOS ARM64, the default backend could fail to format `long double` literals and expressions with `%Lf`, `%Le` or `%Lg`. | 31 published releases through v0.5.147 | v0.5.148 |
| On Intel macOS, Tape could crash when calling `getpid` or `qsort` through pointers obtained with `dlsym`. | v0.5.143–v0.5.147 | v0.5.148 |
| On Intel macOS, indirect `snprintf` with mixed arguments produced an incorrect result through a local pointer, a parameter, a field and an array element on the default backend. Separate tests crashed with zero or three stack arguments and returned incorrect results with one or four. The call with no variadic arguments succeeded. Tape crashed in all nine cases. | v0.5.143–v0.5.147 | v0.5.148 |
| Running a program after changing a file referenced by `#pragma cx embed` could reuse an old executable. | v0.5.137–v0.5.147 | v0.5.148 |
| Changing `#pragma cx image stack` could leave the old stack size in effect. | v0.5.137, v0.5.139, v0.5.142, v0.5.145, v0.5.147 | v0.5.148 |
| Changing an input to `--embed` could reuse stale data. | v0.5.137, v0.5.147 | v0.5.148 |

## Behaviour changes

- The default backends implement type-generic overflow built-ins. Plain `char` conversions and single-byte character constants now follow the target's signedness.
- On Linux and macOS, the default backend supports `signal` and `sigaction` with `<signal.h>`, including three-argument `SA_SIGINFO` handlers. Tape passes the signal number, signal information and context through a trampoline. On Windows, both backends reject native signal handlers with `CXM-signal-no-native`.
- The run cache now bounds retained compiler images. On Windows, rebuilding a Tape executable at the same path uses native file replacement.
- An installed cx can build with --via-tape without the original cx.com, and on Linux a program can be rebuilt while it is running.

## Known issues

- **Windows file modification times.** If `TZ` differs from the system time zone, `sys.fs`’s `sy_fstat` (UCRT `_fstat64`, [cx-pkgs #229](https://github.com/partnernetsoftware/cx-pkgs/pull/229)) can report an incorrect `st_mtime`. Use `sy_stat` on the file path or unset `TZ` before running the program.
- **Windows local time with the default backend.** With `TZ` unset, `localtime`, `mktime` and `sys.time`’s `sy_local_fmt` can use UTC instead of the system time zone. For a fixed offset, set `TZ` before starting the program, for example `TZ=XST-5` for UTC+05:00. A fixed offset does not follow daylight saving time. Tape `localtime` used the correct system zone in the earlier tests.

Measured in earlier releases through v0.5.147. The relevant source files are unchanged in the v0.5.148 candidate; it was not retested on native Windows. Both fixes are planned for v0.5.149.

On Windows, programs built with Tape that call `mktime` failed at startup in v0.5.147 (`0xC0000139`; the executable imported `mktime` from `kernel32.dll`). The relevant mapping and UCRT import list are unchanged in v0.5.148, which was not retested on native Windows. Workaround: use the default backend with an explicit `TZ`.

- **Input read ahead is lost for the next program.** When a program has read part of a file from standard input and ends by `return` from `main` or by `exit`, the next program that reads the same input, as in `(./first_line; cat) < file`, misses up to 8192 bytes. No error is reported. Call `fclose(stdin)` before the program ends. Introduced in v0.5.148. See KI-154-ST1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **`long double` constants are refused on ARM64.** With `--via-tape` for Linux and Windows ARM64, a constant such as `1.5L` stops the compiler with `CXM-m2-fp-uninitialized`; so does the comparison `1.5L < 2.5L` with the default backend for Linux ARM64. No program with a wrong value is made. Introduced in v0.5.142. See KI-154-LD1 in [known-issues-v0.5.154.md](known-issues-v0.5.154.md) for workarounds.

### Windows x86_64: calling `write`, `read` or `lseek` through a function pointer can expose or overwrite memory

**Security impact.** With the default back end on Windows x86_64, a program that takes the address of `write`, `read` or `lseek` and calls it through the pointer gets a wrong third argument. cx gives no message when it compiles the program.

- `write` can write more bytes than asked. The extra bytes are memory of the process. They go to the file, pipe or other program that the descriptor is connected to, and can contain passwords, keys or other private data.
- `read` can store more bytes than asked and overwrite memory after the buffer.
- `lseek` can move to a wrong position, so that later reads and writes use the wrong part of the file.

**What to do.** Call the function by its name. When a pointer is needed, take the address of a small wrapper function of your own that calls `write`, `read` or `lseek` by name. When the pointer is a variable outside a function, declare the pointer `static`: without `static`, v0.5.140 to v0.5.154 have another error for such pointers (KI-154-OP4). `--via-tape` is not a way around: it refuses the address of `write`.

If a program built with an affected release already runs and uses such a pointer, rebuild it with this change. Find the files, pipes and logs that it wrote through the pointer, check who can read them, and replace passwords and keys that may have been written there.

**Releases.** `write`, `read` and `lseek` called through a function pointer are affected in v0.5.140 to v0.5.154 (not affected in v0.5.100 to v0.5.116 or v0.5.118 to v0.5.139; `open` with a mode is affected in v0.5.154 only). Calls by name are not affected in any of these releases. Other system functions with three or more arguments may have the same error; not all of them were tried.

**How it was checked.** All programs were compiled with `-b win/x86_64` and run in a Windows program loader on Linux. Nothing was run on Windows itself. v0.5.117 was not available and was not tried. Windows arm64 was not run.

**Status:** Fixed in v0.5.155. Recompile affected programs with v0.5.155; upgrading the compiler alone does not fix existing binaries.

## Size report

The unsigned six-target `cx.com` is 5,766,528 bytes, 71,488 bytes above the size baseline. It exceeded both the step and cumulative reporting limits. The mini bootstrap is 796,352 bytes, 11,968 bytes over its ratchet. These size limits are report-only.

## Freeze evidence

Two temporary ARM64 Tape limits were approved through v0.5.148, expiring in v0.5.149. Both ceilings returned to their original values before release:

- `c78f0a29`: the compilation-time ratio (R4) ceiling rose from 1.535 to 1.620. ARM64 instruction selection and branch relaxation added about 0.9 seconds of compilation time while reducing the image by about 721 KB and self-compilation instructions by 11%. The freeze ceiling and target are both 1.535.
- `cb323cd4`: the image-size ratio (R7) ceiling rose from 1.323 to 1.335 for additional executable code, including overflow checks, Windows POSIX support, formatted I/O and signal handling. The ceiling returned to 1.323 before freeze.

On native Linux ARM64, the pre-freeze revision `9808ad2c` measured R4 at 1.523089213 (about 0.8% below the target) and R7 at 1.314295735. That run failed the freeze check because the configured R4 ceiling was still 1.620. These measurements do not certify the revised candidate.

The backend inventory covered 157 modules on six targets. Of 942 combinations, 933 compiled with both backends and nine had registered differences. Neither `crypto.blake2s` nor `os.cg` required an exception.

The following full checks also failed on the pre-update revision `879ea073`. They are not counted as passes. [cx #4](https://github.com/partnernetsoftware/cx/issues/4) tracks the five NN layout checks; [cx #5](https://github.com/partnernetsoftware/cx/issues/5) tracks the remaining five:

- `check-workspace` reported 20 nonconforming registrations out of 36 in both runs on the same host. An earlier run reported 32 out of 48 before 12 temporary registrations disappeared.
- `nn-lower-parity` could not find the expected Tape executable. `nn-behavior-0` through `nn-behavior-3` failed at the same four first cases on both revisions.
- [Nightly 50910145656](https://github.com/partnernetsoftware/cx/actions/runs/50910145656) concluded with failure (28 of 34 jobs succeeded). The four `nn-behavior-0` through `nn-behavior-3` failures and `nn-lower-parity` matched the earlier [cx #4](https://github.com/partnernetsoftware/cx/issues/4) failures. `nn-behavior-union` could not select successful receipts from those four shards.
- `real-corpus` and `real-corpus-compile` could not compile `moltbaby/bin/envelope.cx`. The compile-only check passed 27 of 28 cases. `moltbaby-compile` failed 16 of 56.
- `verify-public-release` rejected the offline differential-oracle summary despite 290 matching results and eight recorded legacy refusals.

The `darwin-x64-sysv-indirect` legacy exemption records a cumulative budget of `138/96` and a net change of +58/-3 lines. It expires in v0.5.149; [cx #12](https://github.com/partnernetsoftware/cx/issues/12) tracks removal.

The generated table covers the verified pre-freeze commit `453fd48e`, not the subsequent freeze commit.

## Platform status (auto-generated from run 50885771553)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| macos-26-x86_64 kit | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| plan-matrix | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
