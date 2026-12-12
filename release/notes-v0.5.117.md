# cx v0.5.117

This release fixes incorrect reads of file metadata, directory entries and character values, as well as file locking, networking and terminal attributes on macOS. **Recompile affected programs.** Updating the compiler does not repair existing binaries.

- Main merge (`v0.5.117` -> `main`): `b8e90332cbec5fa8f574e7494cfe709923a0fdfe`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows signing and final SHA-256 checksums: Pending

## User-visible fixes

- **File metadata.** Linux x86_64 could read neighboring bytes into `st_mode` and `st_uid`. Linux ARM64 could report a negative UID when the high bit was set. macOS x86_64 used incorrect offsets, and ARM64 could sign-extend unsigned fields. `stat` and `fstat` now use the target offsets, widths and signedness. (`2a0315bd`)
- **Windows file sizes.** Both architectures now use the UCRT `_stat64` layout. Previously `st_size` could return the creation timestamp (`st_ctime`) instead of a byte count. Access to non-UCRT members such as `st_blocks`, `st_blksize`, `st_mtim` or `st_mtime_nsec` is rejected at compile time with a diagnostic naming the member. Use `st_mtime` for modification time in seconds. (`379e0f24`, `b1eb5d6d`)
- **Linux directory traversal.** On x86_64, `d_type` and `d_reclen` could include bytes from the file name, causing programs to skip subdirectories. Both backends now share the Linux `dirent` layout. ARM64 supports all five members, including `d_type`. The name array is 256 bytes. (`961c6603`)
- **macOS file locks, networking and terminals.** Both architectures now handle `F_GETLK`, the address family of five socket address types, terminal attributes and the `SCM_RIGHTS` message level and type correctly. The `timeval` and `msghdr` layouts now match Darwin; the earlier timeout and receive samples exposed layout differences but no incorrect values. `getaddrinfo` writes the target address length and family and places `ai_canonname` before `ai_addr` in the Darwin `addrinfo` layout. Tests verified the family, port and null canonical name for `127.0.0.1` and `::1`. (`27a0cef9`)
- **macOS file system information.** x86_64 now supports `statfs`. ARM64 returned correct values for `/` but misread six unsigned fields when their high bit was set. These fields are now unsigned; `f_iosize` remains signed. The macOS probes above matched Apple clang line by line on both native architectures. (`27a0cef9`)
- **Concurrent runs.** Concurrent `cx -run` invocations no longer overwrite an executable in use. A completed image replaces the cache entry atomically. When the cache is unavailable, cx runs in a private directory and cleans it up. (`cc104993`)
- **Cache isolation.** Cache keys distinguish targets, engines, Tape, bounds checks, counters and compiler versions. An ARM64 image can no longer be mistaken for an x86_64 image. `CX_RUN_CACHE_DIR` takes precedence over `CX_RUN_CACHE`. The default is `$XDG_CACHE_HOME/cx/runcache` or `$HOME/.cache/cx/runcache`. POSIX checks ownership and mode `0700`. Windows defaults to `%LOCALAPPDATA%\cx\runcache`. An unsuitable directory disables caching for that run. (`dc3e87d7`)
- **Plain `char` and string subscripts.** Plain `char` is unsigned on Linux ARM64 and signed on the other five targets. Logic and Tape use the target rules for `CHAR_MIN`, `CHAR_MAX` and integer promotions. A separate x86_64 fix makes `"\310"[0]` promote to `-56`, not `200`. Use explicit `signed char` or `unsigned char` for a fixed interpretation. (`0be92c63`, `98858ac1`, `3321ff8b`)
- **C initializers and types.** Record arrays can infer their lengths from initializers. Array typedefs can use `sizeof` for their extent, and more static address constants are accepted. ARM64 accepts typedefs for incomplete records. Built-in records no longer consume user record slots. (`f8e8de49`, `14e43e4f`, `8a3bbfbe`, `6da78b86`)
- **Diagnostics and help.** `--via-tape` reports stack exhaustion on stderr and exits with status 125. `--help` groups compiler options, options refused with exit 2, compatibility flags with no effect and cx extensions. `-v` still prints only the version. (`2c8af8bc`, `cd1ecb5a`)
- **Compilation cost.** The compiler decodes the embedded runtime directly from LZ blocks. Offline Tape codecs and ARM64 buffer tools are no longer linked into the release compiler. (`8b69ffa7`, `a6a0d2cf`)
- **APE launcher.** The launcher now reads exactly one compressed member, preventing a spurious `Broken pipe` message when the calling process ignores `SIGPIPE`. (`00161b0f`)

## Known issues

References in this section identify the reviewed snapshot, not the first affected version.

- `time`, `clock` and `system` may be diagnosed as undeclared. Windows does not provide `clock_gettime` or `nanosleep` in cx. (`fa1b6748`)
- On both macOS architectures, calls to `gettimeofday` and `tcgetattr` are rejected at compile time. (`fa1b6748`)
- On both macOS architectures, `clock_gettime` ignores the clock ID and returns wall-clock time even for `CLOCK_MONOTONIC`. System clock adjustments can make elapsed-time measurements jump or go backwards. (`27a0cef9`)
- On macOS ARM64, `dirent` exposes only the file name. Access to `d_type` is rejected at compile time. (`961c6603`)
- The `sys.netraw` module in `cx-pkgs` returns `-ENOSYS` for raw socket calls on macOS. An address encoding fix is staged separately and is not in the pinned package. It does not enable raw socket calls. (`cx-pkgs` `86ba8860`; patch `b0e763d0`)
- Non-ASCII paths on Windows await native reproduction. Repository audit tools that require POSIX processes, signals or file descriptors do not run directly on Windows. This does not apply to the Windows compiler itself. (`fa1b6748`)
- In Linux programs compiled with the Logic backend, `execvp` searches only `/bin`, `/usr/bin` and `/usr/local/bin` for bare command names. Use an explicit path. This limitation does not apply to Linux Tape. (`27a0cef9`)

## Verification changes

- On Linux x86_64, `check-no-interpreter`, `cx-lint` and `include-audit` could skip nested directories. The `d_type` fix restores recursion. The pinned package checkout now sits outside the scanned source tree, without new exemptions. (`961c6603`, `cfc6ceed`)
- Cross-target comparisons use the target compiler's default character rules. The 137 TCC cases require zero runtime differences. All 55 mutations run again; nightly checks require all 55 to be caught and reject execution errors. (`ed14e2d7`, `d4c8c30f`, `50918fad`, `20d3155f`)
- The mutation that allows one extra byte in the size budget runs again. Nightly builds retain all mutation results. All 55 were caught, with no survivors or execution errors. (`103fc5f0`)
- Four nightly shards compare 362 cases on two architectures against target GCC. The union checks all 724 rows. Four registered NN rejections are not successful executions. A separate audit locks 491 layout outcomes and 362 first-difference records. (`a6a0e606`, `0617cd30`, `90b83a21`)
- Native evidence now covers process arguments, separate output streams, exit status and the test-protection self-check on all six targets. The specification audit reports zero gaps. (`97829e55`, `3ead868b`)
- The local `matrix-ratchet` audit restores 432 per-case checks on Linux x86_64. Independent review found 396 matches, 36 `incr` compilation rejections without a named diagnostic, zero wrong results and zero crashes. Rejections are not passes. The baseline is not refreshed automatically. (`4ffe159f`)
- The gate runner records exit status, signals, timeout and elapsed time separately from the log. Before upload, the build checks each unsigned slice against its measured v0.5.116 size and checks the overall package budget. (`9c3ba979`, `65ce89d9`)

## Windows signing

The publication workflow requires six native receipts and Authenticode signing. It verifies the remote bytes before publication. This policy does not establish that a signed asset has been released. (`3c55c186`)
