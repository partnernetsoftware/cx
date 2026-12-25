# cx v0.5.112

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

Release date: 2026-12-11
Commit: `40d688a903927a87cd76d798c337151794c13495` -> `<TBD_FINAL_MAIN_SHA>`
Frozen `g3_sha256`: `91b5247809bcd8e5baa62ca211d35dc3529be0d5acaa964e32273b295cd24363`
`cx-pkgs` lock (`std.lock.tsv`): `5945374720d32ffc7e021121384a073c91d5eab7`

## Highlights
- **Fixed 5 Silent Wrong Values (Batch 7 & Batch 8) + 11/11 Public Release Known Issues Retrofitted**:
  - Fixed `x86_64` hex float `f`/`F` suffix (`sizeof(0x1p0F)` = 4 vs 8), `x86_64` local `double` unary `+d`, mixed int/float compound assignment (`compound-mixed-floating-conversion.c`), narrow-signed `switch` promotion (`switch-narrow-signed-promotion.c`), and unsigned `switch` with middle `default:` (`switch-unsigned-default-middle.c`).
  - Empirically audited and retrofitted tailored Known Issue notes across all 11/11 affected public releases (`v0.5.101`..`v0.5.111`).
- **C99 Coverage (`61/4/7`) & Conformance (`156 = 153 SAME + 3 REFUSED + 0 STDOUT_DIFF`)**:
  - Upgraded `C99-7.9` (`<iso646.h>`) to supported (`facts/c99-features.tsv`: 72 subclauses = 61 supported, 4 partial, 7 refused).
  - Expanded `tests/c99-conform/` with Batch 7 and Batch 8 to 156 cases with 0 `STDOUT_DIFF`.
- **P5 T2 Tape Backend (`19 -> 33` Cases + Octal Fix)**:
  - Expanded `--via-tape` coverage from 19 to 33 cases and fixed `--via-tape` octal radix-case handling (`radix-case-octal.c`).
- **P6 N2 & P7 S3**:
  - P6 N2: 15-row neural-net attribution coverage.
  - P7 S3: `#pragma cx safe` safety milestone.
- **Release & Size Gates**:
  - `tools/post-release.cx`: Chunked download resume (`curl -C -`, `<=85s x 5` with strict byte-growth verification), proven end-to-end on `v0.5.111`.
  - Gate #30 (`tools/size-breakdown.cx`): Enforced +6% binary size ceiling guard.

## Verification Matrix (`40d688a903927a87cd76d798c337151794c13495`, Run `48752501739` — 6/6 Native Targets + `modsys-p0-bootstrap` `48752501605`)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149871510798` | `ALL_31_CI_GATES_HARD_PASS` | `178/0/0` (`g3_sha256=91b5247809bc`) | `C99_CONFORM 156=153+3+0`, `ALL_31_CI_GATES_HARD_PASS` | PASS |
| `linux-arm64` | `149871510840` | `113 = 109+2+2` (0 diff/crash) | `179 = 173+0+6` (0 diff/skip) | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 0==0` | PASS |
| `macos-x86_64` | `149871510841` | `113 = 111+0+2` (0 diff/crash) | `179 = 170+7+0+2(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 7==7` | PASS |
| `macos-arm64` | `149871511022` | `113 = 109+2+2` (0 diff/crash) | `179 = 167+4+6+2(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 4==4` | PASS |
| `windows-x86_64` | `149871511057` | `113 = 108+2+2+1(skip)` | `179 = 144+18+6+11(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP 11==11` | PASS |
| `windows-arm64` | `149871510316` | `113 = 108+2+2+1(skip)` | `179 = 144+18+6+11(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP 11==11` | PASS |

- `modsys-p0-bootstrap` (`48752501605`): `success` (`gcc` & `clang` C-seed -> `g1` -> `g2 == g3`).

## North Star Scoreboard (`release/scoreboard-v0.5.112.md`, median-of-3)
- **D4 Startup (`-run`)**: `cx` 27.5ms cold / 12.7ms warm vs `python3` 20.1/20.0ms, `node` 43.5/63.1ms, `bun` 0.9/0.7ms.
- **D5 Compile (`bench/fib.c`)**: `cx` 18.9ms vs `gcc -O0` 55.0ms, `gcc -O2` 112.2ms, `clang -O2` 143.3ms (`tcc` MISSING).
- **D6 Runtime (`cx` vs `gcc -O2`)**: `fib` 279.8ms vs 85.9ms, `sieve` 2625.5ms vs 1334.7ms, `hash` 1986.7ms vs 586.0ms, `matmul` 1258.4ms vs 169.7ms, `qsort` 4161.7ms vs 944.0ms.
- **D12 Self-Compile & Size**: `cx -O2` self-compile 1682.1ms, last self-compiled binary 2,412,497 bytes, installed APE 11,879,392 bytes.

## Known Limitations

- **Same-name `static` across modules is merged (silent wrong value)**: When two modules joined with `#pragma cx use`, or a module and the main file, each define a `static` with the same name, the compiler keeps one definition instead of one per module, and every module calls or reads that one copy; no diagnostic is printed. On x86_64 this affects `static` functions, `static` global variables, `static` global string pointers, function-local `static` variables inside same-name `static` functions, and a main-file `static` against a module `static`. On arm64 the three function cases are merged the same way, while same-name `static` variables are refused at compile time (`incompatible or duplicate object definition`) from v0.5.130. Measured on Linux x86_64 and arm64; macOS and Windows x86_64 use the same back end. Workaround: give every `static` name a module prefix. Fixed in `v0.5.136`. See `docs/KNOWN-ISSUES.md`.
- **`cx_runv_timeout` on Linux and macOS ignores the time limit and reports a signal death as exit 0 (silent wrong value)**: The POSIX implementation of `cx_runv_timeout(argv, secs, &out, &len)` does not enforce `secs`, so a child that hangs also hangs the caller, and it returns `(status >> 8) & 255`, so a child killed by a signal (for example `SIGKILL` or `SIGSEGV`) reads as a successful exit 0. macOS runs the same code and was not run; Windows has its own implementation, which honours the limit. Measured on Linux x86_64 for every release from v0.3.0 to v0.5.135 (v0.5.117 has no asset): a `/bin/sh -c 'kill -9 $$'` child returns 0, and `/bin/sleep 3` with a 1-second limit returns 0 after 3 seconds. Linux arm64 (QEMU) returns the same wrong values from v0.5.118; v0.5.42 to v0.5.100 return -1 there and v0.5.101 to v0.5.116 refuse such a program. `--via-tape` behaves like x86_64. Fixed in `v0.5.136` (a signal death returns 128+N; at the limit the process group is killed and the call returns 124). Workaround: do not trust a 0 result. `timeout(1)` bounds the time, but if `timeout` itself is killed by a signal the call still reads 0; spawn the child yourself with `fork`/`waitpid` and check `WIFSIGNALED`, or have the child print a final marker line and treat a 0 without it as a failure.
- `long double` (80-bit x87) and remaining platform-specific refusals are tracked verbatim in `tests/oracle-refuse-baseline.tsv` and `tests/syntax-refuse-baseline.tsv`.

## Known Issue
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: `x86_64` codegen miscalculates element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory. Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
- Unsized array initializer miscounted (silent wrong size): on the default backend an unsized array initializer can get the wrong element count, and so a wrong `sizeof`. On x86_64 this hits local and block-static arrays (`T a[] = {...}`, `T a[][N] = {...}`) when the list contains a comment with a comma, quote or brace, a `','` character literal, a call whose arguments contain commas, a comment after the trailing comma, or a string ending in `\\`. `--via-tape` is not affected. Tracked for v0.5.137. See `docs/KNOWN-ISSUES.md#10`.
- `win/x86_64 --via-tape` UCRT import stub argument register mapping bug (`calloc` not zeroed, `_write` returns `-1`). See `docs/KNOWN-ISSUES.md#11`; tracked for `v0.5.137`.
- Legacy x86_64 backend `struct T a = src;` and struct array indexing use `slots * 8` stride instead of `sizeof(T)` when `sizeof(T) % 8 != 0` (silent wrong element). See `docs/KNOWN-ISSUES.md#12`; tracked for `v0.5.137`.
- Legacy x86_64/arm64 backend silently drops `goto` (>64) or labels (>32) within a single function. See `docs/KNOWN-ISSUES.md#13`; tracked for `v0.5.137`.
- Default x86_64 backend drops row type when 2D/3D arrays are used as values (`sizeof *m` and `m + 1` wrong, may crash; untested on this release, may be affected — confirmed on `v0.5.120`, `v0.5.130`, `v0.5.136`). See `docs/KNOWN-ISSUES.md#14`; tracked for `v0.5.137`.
- Array length with cast treated as VLA and negative array length accepted (untested on this release, may be affected). See `docs/KNOWN-ISSUES.md#15`; tracked for `v0.5.137`.
- Default `lnx/arm64` back end: `calloc` does not check the product of its arguments and, when it does not fit in `size_t`, returns a pointer to a block that is too small instead of `NULL`; fixed in `v0.5.135`. See [known-issues-historical.md](known-issues-historical.md#1-calloc-returns-too-little-memory-on-linux-arm64-when-the-size-overflows-silent-wrong-value).
