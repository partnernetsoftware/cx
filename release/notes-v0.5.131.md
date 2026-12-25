# cx v0.5.131 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.131`
- **Freeze code commit**: `620802c76e29972d04b8d8ef2a85fcde8e606a40` (has `refs/tags/v0.5.130` as an ancestor: verified)
- **Pinned `cx-pkgs` commit**: `14c91ad671afcad1a01b173cc5284d36bca2e089`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending
- Superseded pre-promotion tag object: `8fcb2fcdfd26535d743a775a1c8fa15912b2f348` (voided sign-only runs `49664390107` / `49669083551`)

## Highlights

- **POSIX & Windows Network ABI Oracle + Fixes**:
  - Added `osx/x86_64` column to `facts/posix_abi.tsv` and removed duplicate hardcoded `MSG_NOSIGNAL` enums in `src/cx_codegen_arm64.cx` so all POSIX targets resolve from a single source of truth; added 6-target native system-header constant oracle `tools/check-posix-abi-oracle.cx` (`138/138` zero exemptions on Linux and macOS).
  - Added `win` column to `facts/posix_abi.tsv` (`AF_INET6=23`, `SOL_SOCKET=65535`, `SO_REUSEADDR=4`, `SO_ERROR=4103`, `SO_SNDBUF=4097`, `SO_RCVBUF=4098`, `SO_KEEPALIVE=8`, `EAI_NONAME=11001`) and `win-record addrinfo` (`48 B`, `size_t ai_addrlen@16`, `ai_canonname@24`, `ai_addr@32`, `ai_next@40`) to `facts/builtin-abi.tsv`, wired across both `default` and `--via-tape` Windows backends.
- **`cx_write` Whole-File Helper Resolution**:
  - Removed the conflicting `cx_write` -> `write` syscall alias in `facts/syscalls.tsv`, ensured `cx_read` and `cx_write` pull in `file_core` on both x86_64 and ARM64, and added independent write-only and read-only 6-target regressions in `tools/check-builtin-abi.cx`.
- **Constant-Evaluation Batch & Parenthesized Cast-Postfix Lvalues**:
  - Enabled `%`, `&`, `^`, `|` in x86_64 integer constant expressions with verified usual arithmetic conversions across 32-bit/64-bit signed/unsigned integer ranks, `sizeof`/`_Alignof`/`offsetof` `size_t` rank, `_Generic` rank forwarding, bidirectional `s64`/`float` rounding, and Unix x86_64 x87 `long double`.
  - Allowed uninitialized `static` local arrays up to the target BSS ceiling (64 MiB total BSS on Linux x86_64; 32 MiB total BSS on macOS/Windows, fixing 16 MiB `static` locals), raised `MAX_ENUMS` / `A64_MAX_ENUMS` to `16384` (fixing >1924 block-scope enum capacity), supported parenthesized string literal constant initializers (`static const char *p = ("ab");`), and closed 6 stale Linux x64 `sys.landlock` gaps in `facts/tape-api-gaps.tsv` (`linked_default=487`, `linked_tape=487`, `ratcheted_gaps=0` on pinned `cx-pkgs` `14c91ad6`).
  - Supported arbitrarily nested parenthesized cast-postfix lvalues with embedded comments and single-evaluation side effects (`( /*c*/ ((int *)p)[++i]) += 5;`).
- **Tape Performance, 3-Round Median Gate & Dual-Run Release Chain**:
  - Tape x86_64 bench ratio: `v0.5.131` original target `1.06` was not met on Intel Xeon 6975P-C (measured 3-round median `1.064998046`, job `152867378592`; AMD EPYC 9V74 measured `0.951382269`, job `152866169105`); freeze r6 (`1e5e6aad`) reverted per `2:cc` one-time ruling; `v0.5.131` freeze gate tightened from `1.08` to `1.07` (`facts/tape-bench-ratchet.tsv` and `facts/tape-bench-targets.tsv`); `v0.5.132` hard target `1.06` on any CPU (build targets `1260` x86_64 / `1600` arm64 hard target).
  - ARM64 Tape build ratio: `v0.5.131` original goal `1.600` not met (measured `1.6188` on `0072ff5d` `linux-arm64`; freeze gate tightened from `1.700` to `1.650` per direction ruling; `v0.5.132` hard target `1.600`, tracked for Wave 1 ARM64 Tape compile profiling and optimization).
  - Tape x86_64 peephole optimizations (`50c55bbd`, `620802c7`): fused `imul r64 + and 0xffffffff` into 32-bit `imul r32`, eliminated dead `movsxd` before in-place 32-bit zero-extension, eliminated consecutive same-slot dead frame stores under a strict pure-op whitelist, added 8B->4B frame-slot forwarding, folded `sext8`/`sext16` on immediate operands, and emitted direct `store8 [base+disp], imm8`.
  - ARM64 Tape record codec fast path (`4d0515d2`): fast-pathed small decimal immediates in the Tape record codec. Observed `linux-arm64` R4 compile ratios across commits: `0072ff5d` `1.618796808`, `50c55bbd` `1.631700270`, `4d0515d2` `1.618227157` (job `152900368608`), and final freeze commit `620802c7` `1.500187042` (job `152939062299`, `<= 1.650` freeze gate).
  - Freeze history and final dual-run evidence on `620802c7`: freeze r6 (`1e5e6aad`) failed bench target `1.06` on Intel Xeon 6975P-C (`1.064998046`) and was reverted per direction ruling; freeze r7 (`380e376a`) exceeded `1.07` on Intel Xeon 6975P-C (`1.072992073`), prompting `50c55bbd` and `4d0515d2`; `4d0515d2` dispatch `49645178743` attempt 2 (job `152917603061`, AMD EPYC 9V45) then measured `1.078757091 > 1.07`, prompting `620802c7` before freeze. Final dual-run CI on `620802c7` passed both runs: push run `49655349012` attempt 2 (AMD EPYC 7763, 3 rounds `1.0164` / `0.9917` / `0.9945`, median `0.994497791 <= 1.07`; attempt 1 voided due to capacity cancellation `152939957390`) and empty-tag dispatch run `49656157586` attempt 1 (Intel Xeon 6975P-C, 3 rounds `1.0525` / `1.0574` / `1.0592`, median `1.057432248 <= 1.07`).
  - Upgraded Tape bench gate to 3-round alternating median batches and hardened dual-run CI verification.
- **Standard Library (`cx-pkgs` `14c91ad6`)**:
  - `http.httpc 0.11.0`: pooled HTTPS connections now offer ALPN `h2` and use HTTP/2 when the server selects it (`HcPoolOpts.http1_only = 1` keeps HTTP/1.1); plain `http://` can opt in with `h2_prior_knowledge`. Only requests the server reports as unprocessed (`GOAWAY`, `REFUSED_STREAM`) are retried, and only for idempotent methods.
  - `crypto.x509 0.1.2`: accepts a `keyUsage` whose named bits end with one extra all-zero octet, as the Trustwave Global ECC P256/P384 roots are encoded.
  - `http.x509chain 0.1.4`: adds `hc_trust_load_system` (strict system PEM bundle on Linux and macOS) and `hc_trust_load_pem_strict`.

## Fixed In

| Area | Issue | Fixed In |
|---|---|---|
| macOS x86_64 / ARM64 ABI | `osx/x86_64` missing `posix_abi.tsv` column (`SOL_SOCKET`/`SO_ERROR`/`SO_REUSEADDR` wrong); `osx/arm64` default `MSG_NOSIGNAL=0` | `v0.5.131` |
| Windows Network ABI | `AF_INET6=10` (Linux) instead of `23` (Winsock2) and Linux `struct addrinfo` layout (`ai_addr@24` instead of `ai_canonname@24`, `ai_addr@32`) on `win/x86_64` and `win/arm64` | `v0.5.131` |
| `cx_write` | Under `cx -run`, `cx_write(path, buf, len)` resolved to raw `write` syscall and returned `-1` | `v0.5.131` |
| Constant evaluation | Missing `% & ^ \|` in x64 constant expressions, 16 MiB `static`-local BSS refusal, >1924 block-scope `enum` capacity refusal, parenthesized string literal constant initializers | `v0.5.131` |
| Lvalue parser | x86_64 rejected outer-parenthesized cast-postfix lvalues (`(((int *)(p))[1]) = 10;`) | `v0.5.131` |
| `proxy.h2` (`cx-pkgs`) | `proxy.h2` before `0.4.0` silently cut outbound HTTP/2 CONNECT and gRPC header values longer than 1024 bytes | `v0.5.131` (`proxy.h2 0.4.0`) |

## Known Issues & Rule 4 Backfills

- **Rule 4 backfills applied to earlier public releases (`v0.5.129`, `v0.5.130`)**:
  - Windows `AF_INET6=10` and Linux `struct addrinfo` layout silent wrong values (fixed in `v0.5.131`).
  - `cx_write(path, buf, len)` resolving to raw `write` syscall under `cx -run` (fixed in `v0.5.131`).
  - `osx/x86_64` `SOL_SOCKET`/`SO_ERROR`/`SO_REUSEADDR` silent wrong values (fixed in `v0.5.131`).
  - `proxy.h2` `< 0.4.0` silently truncating outbound HTTP/2 CONNECT and gRPC header values longer than 1024 bytes (fixed in `proxy.h2 0.4.0`).
- **Windows G1e stack-overflow temporary `allow_av` exemption (expires `v0.5.132`, `owner=agy0`)**:
  - On `win/x86_64` (Intel Xeon 6973P-C), `G1e` stack-exhaustion exits `0xC0000005` on both default and `--via-tape` single runs, and `20/20` `0xC0000005` on the default-backend 20-run probe (Tape is verified via its single exit-code parity check, not 20-run). On `win/arm64` (Microsoft Cobalt 100), both backends exit `0xC00000FD` and the default-backend 20-run probe is `20/20` `0xC00000FD`.
  - Confirmed associated defect: missing per-function PE unwind info (`.pdata`/`.xdata`) on default ARM64 and Tape Windows backends; causality with `0xC0000005` is unverified and will be tested via a same-job 3-variant causality experiment (planned `v0.5.132` design draft, to be committed under `plans/` when `v0.5.132` opens) alongside full per-function `.pdata`/`.xdata` and `SetThreadStackGuarantee`.

- **Windows in-process `cx -run` `exit()` / `_exit()`**: On Windows, calling `exit()` or `_exit()` inside a program run via in-process `cx -run` can return abnormally into the runner instead of terminating cleanly; fixed in `v0.5.135`.

## Ruling A macOS ARM64 Coverage Ledger

- `5b61968d`: Behavioural Mac ARM `152649735305` / `152662731569` -> covered by `c6662995` Behavioural `49582278453`/`152699168423`.
- `c19abaff`: Behavioural `152737092431` / `152750648864`, APE `152738332229` / `152750683729` -> covered by `e1fd2882` Behavioural `49607517433`/`152767445831` and APE `49607517258`/`152768731683`.
- `c48151c9`: Behavioural `152784056727` / `152811926361` -> covered by `0072ff5d` Behavioural run `49624695545` attempt 2 job `152845933206` (success, 60 steps).
- `0072ff5d`: APE `152830318849` / `152845952263` -> covered by `4d0515d2` APE `49644580409`/`152901390297` and final freeze commit `620802c7` push `49655349012` attempt 2 job `152958809152` (success).

## Generated Platform Status

<!-- Generated platform status: to be populated after freeze CI 6-cell green -->

## Known Issues

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. On arm64 it hits a comment between an element and its comma. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
