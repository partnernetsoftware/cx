# cx v0.5.99 Release Notes

> **6-target release matrix status (`cx-ape-matrix` run [48634948651](https://github.com/partnernetsoftware/cx/actions/runs/48634948651))**:
> - `linux-x86_64`: **PASS** (smoke + strict G1/G2/G3 selfhost)
> - `macos-x86_64`: **PASS** (smoke + strict G1/G2/G3 selfhost)
> - `windows-x86_64`: **PASS** (smoke + strict G1/G2/G3 selfhost; fixed 4KB stack probe)
> - `linux-arm64` (non-blocking): **FAIL** (first error: `gap11_width` `rc=5`; compile/smoke/`std_probe`/`fs_smoke` passed `rc=42`; note: native behavioural gate [48631612243](https://github.com/partnernetsoftware/cx/actions/runs/48631612243) on `a8640ea` passed 48/48 conform)
> - `windows-arm64` (non-blocking): **FAIL** (first error: `FAIL at gen2 rc=-1073741819` / `0xC0000005` during strict selfhost)
> - `macos-arm64` (non-blocking): **queued / did not complete** due to GitHub runner capacity (neither pass nor fail; `macos-arm64` conform baseline rows also still missing)

## Compiler and Language

- **Fixes both v0.5.98 Known issues**:
  - **Shift-width miscompilation (x86_64 & ARM64)**: The x86_64 and ARM64 back ends now use the promoted left operand to determine the width and signedness of a shift (covering both narrow-left/wide-right and wide-left/narrow-right). The previous code could use the shift count's type instead, truncating a 64-bit mask and causing a bootstrapped ARM64 compiler to dereference address `0x1`.
  - **Windows x86_64 4KB stack probe**: Prologue emits 4KB guard-page stack probing for frames >= 4096 bytes (`tests/oracle/pR_stack_probe.c` covering 8/64/512 KiB frames; zero byte change on all 5 non-win/x64 targets).
  - **Windows source-build `gen-libc-embed.cx` `/tmp` path**: `tools/gen-libc-embed.cx` now uses `TMPDIR`/`TEMP`/`TMP` fallback instead of a hard-coded `/tmp` path, with `.gitattributes` `eol=lf` on generated libc embed inputs.
- Added or corrected preprocessor conditionals and macro rescanning, aggregate layout and initialization, bitfields, variable-length arrays (scope unwind and reuse), floating-point constant expressions and `long double`, ternary integer promotion, and function pointer typedef initializers and call results.
- Updated the vendored crypto, stream, textx, path, mem, and sysx packages (`STD_LOCK` 130 rows, including 15 TLS `.bin` fixtures verified on bare `git archive`) while preserving cx's libc changes. Runtime fixes include Linux x86_64 stdout buffering, TZif POSIX rule footers, and Darwin `fopen` flags (promoting both `macos-x86_64` `libc-file-handles` cases from XFAIL to PASS).

## New Verification Gates in v0.5.99

- **Real-program corpus gate** (`tools/check-real-corpus.cx`): 28/28 real-world programs and checks PASS.
- **Syntax-form matrix gate** (`tools/check-syntax-matrix.cx`): 70/70 generated C syntax forms PASS (`call-result 9/9`, `fnptr-conditional 6/6`).
- **Cross-generation ARM64 byte-equality gate** (`tools/check-cross-gen-arm64.cx`): compares `lnx/arm64` compiler binaries emitted by `G1` (built by previous release) vs `G3` (self-hosted fixed-point), catching self-consistent x86_64 miscompilations that bypass `g2 == g3`.
- **Argument evaluation order gate** (`tools/check-arg-eval-order.cx`): verifies cx's left-to-right function argument evaluation contract.

## Evaluation Order Note

cx evaluates function arguments left to right; GCC on x86_64 often evaluates right to left; code must not depend on either.

## Verification

| Check | Observed result |
| --- | --- |
| `DIFF_ORACLE` | 97/97 same; 0 differences, refusals, expected failures, or skips (includes CRLF source & Windows stack-probe oracles) |
| `SYNTAX_MATRIX` | 70/70 same; 0 refusals, differences, crashes, or reference errors |
| `REAL_CORPUS` | 28/28 passed |
| moltbaby compile-only sweep | 56/56 compiled; binaries were not run |
| `STD_LOCK` | 130/130 verified on bare `git archive` |
| `TCC_ORACLE` | 137 total: 73 same, 47 compile refusals, 1 runtime difference (non-standard `void main` in `137_funcall_struct_args.c`; 0 real silent diffs), and 16 skipped |

The TCC totals include an exit-status-only difference in `137_funcall_struct_args.c`; it is not counted as `SAME`. On Linux x86_64 with GCC 11.4, the unmodified fixture produced byte-identical stdout under GCC and cx. GCC returned 26 in both GNU89 and C11 modes; cx returned 0. The fixture declares `void main(void)` and has no return statement. The C99/C11 implicit return of zero applies to a conforming `int main`, not this declaration. Changing only `void main` to `int main` yields GCC exit status 26 in GNU89 mode and 0 in C11 mode, with the same stdout.

To reproduce the original case from the source tree:

```sh
case_file=tests/tcc-oracle/137_funcall_struct_args.c
cc -std=gnu89 "$case_file" -o /tmp/tcc137-cc
sh ./cx.com "$case_file" -o /tmp/tcc137-cx
/tmp/tcc137-cc > /tmp/tcc137-cc.stdout; printf 'cc rc=%s\n' "$?"
/tmp/tcc137-cx > /tmp/tcc137-cx.stdout; printf 'cx rc=%s\n' "$?"
cmp /tmp/tcc137-cc.stdout /tmp/tcc137-cx.stdout
```

The source release-blocker table marks `narrow-trunc`, `narrow-trunc-sizeof`, and `struct-assign` fixed; the local release-gate replay verifies all entries (`RELEASE_GATE ok=5 failed=0`).

## Known issues

- `static` local arrays/structs with an initializer are re-initialized per call or stack-allocated; returning a pointer to one yields a dangling pointer; fixed in v0.5.101.
- macOS (`osx/x86_64` and `osx/arm64`) built-in `fork()` did not zero the child return value (XNU `rdx`/`x1` flag) and `pipe()` did not store the returned fd pair into `int[2]`; fixed in v0.5.101.
- ARM64 (all OS) silent wrong-value diffs on 4 oracle cases (`p07_stackargs_int.c`, `pC_char_array_load.c`, `pC_string_field.c`, `pSwitch_default_order.c`; tracked for v0.5.102).
- ARM64 (all OS) silent wrong-value diff on `pT_u32_arithmetic.c` (C99 usual arithmetic conversion `uint32_t` op `signed long` -> unsigned prints unmasked 64-bit values; x86_64 unaffected); fixed in v0.5.102.
- macOS x86_64 (`osx/x86_64`) built-in `opendir()`/`readdir()` emitted Linux `O_DIRECTORY=0x10000` and Linux dirent offsets instead of Darwin INODE64 `getdirentries64` (`osx/arm64` unaffected); fixed in v0.5.102.
- ARM64 built-in `printf`/`fprintf`/`snprintf` only saved up to 4 value arguments (args 5+ silently dropped/corrupted on `linux-arm64`, `macos-arm64`, `windows-arm64`); fixed in v0.5.101 (up to 12 args).
- ARM64 `extern` global arrays/structs read `0` and `static` local scalars re-initialized on each call (`arr_global_extern`, `qual_global_extern_const`, `qual_local_static_scalar`); fixed in v0.5.101.
- Linux x86_64 built-in `printf`/`snprintf` formatting and truncation: `%p` prints empty output, `%.0d` with value `0` prints `"0"` instead of empty, and `printf` output longer than 4095 bytes is silently truncated at 4095 bytes; fixed in v0.5.101.
- Linux x86_64 built-in `read`, `write`, `open`, `close`, `fcntl`, and `waitpid` return raw negative `-errno` without setting `errno` (`errno=0`; network syscalls `connect`/`recv`/`send` are unaffected). Retry loops checking `errno == EINTR` (such as `waitpid` interrupted by `SIGALRM`/`SIGCHLD` or blocking `read` interrupted by a signal) can exit prematurely or misreport 0/EOF and corrupt child exit status; fixed in v0.5.101.
- Octal integer literals in compile-time constant expressions (such as global/struct initializers, enum values, case labels, and array dimensions, e.g. `int gi = 022;`) are parsed as decimal (22 instead of 18); runtime expressions (e.g. `int li = 022;`, `sy_mkdir(d, 0700)`) are not affected. Fixed in v0.5.100.
- Dynamic VLAs whose runtime size exceeds 4 KiB can crash on Windows x86_64 (e.g. `void f(int n){ char a[n]; a[0]=1; a[n-1]=2; }` with `n >= 4096`; fixed local frames >= 4 KiB are page-probed in v0.5.99); tracked for v0.5.100.
- Linux x86_64's built-in size-class allocator is single-threaded; `malloc` and `free` are not thread-safe.
- `macos-arm64`: `tests/conform-baseline.tsv` has no native conform baseline rows yet (build + all 6 static gates PASS natively in `48631612243`).
- `windows-arm64`: fails at `cx-g1.exe -b win/arm64` in native CI `48631612243` (non-blocking under temporary arm64 waiver, `owner=omp-ultra`, `expires=v0.5.100 or 2026-12-20`).
- x86_64 prefix/postfix `++`/`--` on `float`/`double` variables falls through to integer add/sub (e.g. `r19_double_update.c` prints `5 15` vs `cc` `6 15`); fixed in v0.5.103 (`#278`).

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
