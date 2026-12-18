# cx v0.5.98 Release Notes

> **ARM64 notice**: The v0.5.98 ARM64 slices (Apple Silicon macOS, Linux ARM64, Windows ARM64) are **not usable** in this release (all 3 x86_64 targets — Linux x86_64, Intel macOS, Windows x86_64 — are verified PASS):
> - `linux-arm64`: smoke `gap11_width` fails with `rc=5` (expected `42`).
> - `windows-arm64`: strict selfhost `gen2` crashes with `0xC0000005` (`-1073741819`).
> - `macos-arm64`: strict selfhost rejected by arm64 backend at `merged:118` (`cxm_name` 2D array).

## Compiler and Runtime

- r9c-final: fixed `sizeof` on subscripted multi-dimensional array members, struct copy and member addressing, member function pointer calls, bare `unsigned` width, and Linux x86_64 `pollfd` array stride. Added binary floating-point formatting, correctly rounded decimal parsing, floating-point compound assignment, and return-value comparison fixes.
- x86_64 type classification: casts and parenthesized expressions now use parsed width, signedness, and pointer types instead of inferring from type-name or identifier substrings. Enum tag and typedef spelling no longer alters codegen.
- x86_64 formatting: `printf` and `snprintf` now pass actual argument slots and argument count, fixing truncation past 12 arguments; regression tests cover `*` width, buffer truncation, and return length.
- L3 lifetime analysis: distinguishes bare `&p` from member/subscript reads and merges only reachable `if/else` paths, fixing false `use-after-free` diagnostics after exiting branches and out-param reassignments while keeping real UAF named refusals.
- Global struct brace-initialization: fixed x86_64 silent zero/mis-layout on global struct brace initializers (`tests/oracle/pC_global_struct_init.c`) and 2-byte `short`/UTF-16 array element bounds.

## Release Verification

- Self-hosting compares `g2` and `g3` first. If bytes differ, `g4` is built and `g3 == g4` byte equality is required; release is refused if neither pair matches. Build provenance records the verified generations and digests.
- Added cross-generation behavioral differential checks and module checks, covering cross-module conditional chains and double pointers. Byte fixed-point does not substitute for runtime behavioral verification.
- Final per-target release qualification is governed by the corresponding build and native verification receipts (`cx.com.prov.tsv` and `SHA256SUMS.txt`).

## Known issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.

- `static` locals are not persistent (all forms); fixed in v0.5.101.
- macOS (`osx/x86_64` and `osx/arm64`) built-in `fork()` did not zero the child return value (XNU `rdx`/`x1` flag) and `pipe()` did not store the returned fd pair into `int[2]`; fixed in v0.5.101.
- ARM64 (all OS) silent wrong-value diffs on 4 oracle cases (`p07_stackargs_int.c`, `pC_char_array_load.c`, `pC_string_field.c`, `pSwitch_default_order.c`; tracked for v0.5.102).
- ARM64 (all OS) silent wrong-value diff on `pT_u32_arithmetic.c` (C99 usual arithmetic conversion `uint32_t` op `signed long` -> unsigned prints unmasked 64-bit values; in v0.5.98 x86_64 is also affected, fixed on x86_64 in v0.5.99+); fixed in v0.5.102.
- macOS x86_64 (`osx/x86_64`) built-in `opendir()`/`readdir()` emitted Linux `O_DIRECTORY=0x10000` and Linux dirent offsets instead of Darwin INODE64 `getdirentries64` (`osx/arm64` unaffected); fixed in v0.5.102.
- ARM64 built-in `printf`/`fprintf`/`snprintf` only saved up to 4 value arguments (args 5+ silently dropped/corrupted on `linux-arm64`, `macos-arm64`, `windows-arm64`); fixed in v0.5.101 (up to 12 args).
- ARM64 `extern` global arrays/structs read `0` and `static` local scalars re-initialized on each call (`arr_global_extern`, `qual_global_extern_const`, `qual_local_static_scalar`); fixed in v0.5.101.
- Linux x86_64 built-in `printf`/`snprintf` formatting and truncation: `%p` prints empty output, `%.0d` with value `0` prints `"0"` instead of empty, and `printf` output longer than 4095 bytes is silently truncated at 4095 bytes; fixed in v0.5.101.
- Linux x86_64 built-in `read`, `write`, `open`, `close`, `fcntl`, and `waitpid` return raw negative `-errno` without setting `errno` (`errno=0`; network syscalls `connect`/`recv`/`send` are unaffected). Retry loops checking `errno == EINTR` (such as `waitpid` interrupted by `SIGALRM`/`SIGCHLD` or blocking `read` interrupted by a signal) can exit prematurely or misreport 0/EOF and corrupt child exit status; fixed in v0.5.101.
- Functions with large stack frames crossing an uncommitted 4 KiB guard page (e.g. >1 MiB locals exceeding PE `SizeOfStackCommit`) crash with `0xC0000005` on Windows x86_64 due to missing stack probing; fixed in v0.5.99.
- Octal integer literals in compile-time constant expressions (such as global/struct initializers, enum values, case labels, and array dimensions, e.g. `int gi = 022;`) are parsed as decimal (22 instead of 18); runtime expressions (e.g. `int li = 022;`, `sy_mkdir(d, 0700)`) are not affected. Fixed in v0.5.100.
- Building from source on Windows fails in `tools/gen-libc-embed.cx` (hard-coded `/tmp` path); the released `cx.com` is not affected; fixed in v0.5.99.
- Shift expressions wrongly take the result type from the right operand when it is wider (e.g. `1U << 31ULL` or `1U << n` with `n` of type `long`/`size_t`); fixed in v0.5.99; workaround: cast the right operand to `int`.
- `struct-assign`: the release gate still tracks `tests/oracle/pB_assign.c` as open; landed struct copy fixes do not mark this case closed.
- The built-in Linux x86_64 size-class allocator is single-threaded only. `malloc` and `free` operate on shared free lists without thread-safety guarantees.
- `localtime_r` and `mktime` use the explicit transition table in TZif files and do not parse the trailing POSIX TZ rule footer. Transitions after the last explicit entry reuse the last selected offset, so future DST switches may be inaccurate.
- ARM64: this release does not claim native differential verification for type casts, struct member addressing, or array decay on ARM64, and all three ARM64 APE slices are currently non-blocking under a temporary waiver (`owner=omp-ultra`, `expires=v0.5.100 or 2026-12-20`) due to the three failures listed in the ARM64 notice above.
- Intel macOS (`macos-x86_64`): `libc-file-handles.fgets-no-nl` fails when reading a final line without a trailing newline, and `libc-file-handles.fopen-append` fails to read the appended trailing `Z`. Both were observed on native CI run [48598887067](https://github.com/partnernetsoftware/cx/actions/runs/48598887067) and are recorded as XFAILs in v0.5.98 (expires `2026-12-16`, owner `ompcdx2`).
- `macos-arm64`: `tests/conform-baseline.tsv` has no native conform baseline rows yet (owner `ompcdx2`, pending native macos-arm64 collection).
- `windows-arm64`: the `merged:112` arm64 `A64_EXTENT` 20-bit cap reject was fixed in v0.5.98 (`arm64-backend-rejects-8cfcde3.patch`), but strict selfhost `gen2` still crashes with `0xC0000005` on Windows ARM64 (owner `omp-ultra`).
- Per-target CI verification on final release commit (`cx-ape-matrix` run [48618501143](https://github.com/partnernetsoftware/cx/actions/runs/48618501143) and `behav-gate` run [48611388385](https://github.com/partnernetsoftware/cx/actions/runs/48611388385)):
  - `linux-x86_64`: PASS (full conform 48/48, differential oracle 61/0/8, selfhost `g2==g3`, win/x86_64 cross-compile, APE matrix probe PASS).
  - `macos-x86_64`: PASS (native conform 38 PASS + 2 documented XFAILs expiring `2026-12-16`, APE matrix probe PASS).
  - `windows-x86_64`: PASS (native Windows conform subset + UTF-16 check, APE matrix probe PASS).
  - `linux-arm64`: FAIL in APE matrix (`gap11_width` rc=5; native behav-gate conform 48/48 PASS).
  - `macos-arm64`: FAIL (no native conform baseline rows; APE matrix strict selfhost reject at `merged:118`).
  - `windows-arm64`: FAIL (APE matrix strict selfhost `gen2` crash `0xC0000005`).
- x86_64 prefix/postfix `++`/`--` on `float`/`double` variables falls through to integer add/sub (e.g. `r19_double_update.c` prints `5 15` vs `cc` `6 15`); fixed in v0.5.103 (`#278`).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
