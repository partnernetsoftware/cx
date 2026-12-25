# cx v0.5.113

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

Release date: 2026-12-11
Commit: `c5b9df10782d57b82dc907a857129a6515ca5cb3` -> `<TBD_FINAL_MAIN_SHA>`
Frozen `g3_sha256`: `40c349f1663ee17f2fd4ddd2f76862cbbf67195a8233ade0d8bf4d89a96236f8`
`cx-pkgs` lock (`std.lock.tsv`): `256ec5075a2ec2107fcd8f4c475774bfe529188f`

## Highlights
- **Owner Gate #32 (`check-no-include.cx`, `NO_INCLUDE PASS` + 2 neg controls)**: Enforces zero `#include` directives in `.cx` sources, verified with 2 negative controls and read-only external corpus audit (`INCLUDE_AUDIT`).
- **Bootstrap Pin Gate (`#453` `check-bootstrap-pin.cx`)**: Verified `BOOTSTRAP_PIN_CHECK PASS v0.5.112` with 2 negative controls.
- **Size & Deduplication**:
  - Gate #30 (`tools/size-breakdown.cx`): Enforced APE +6% cumulative ceiling with `APE_SLICES` breakdown.
  - `#439`: ARM64 `MOVN` encoding (-48.8 KB).
  - `#446-r2`: Shared `src/cx_asm_x86_64.cx` (-64.8 KB).
- **Tape Backend & Safety**:
  - `#443`: Pure `tape -> src/` migration plus `src-no-tools` gate.
  - P5 T2: `--via-tape` parity expanded `33 -> 40/179`.
  - P7 S3-INIT (`CXM-E293`): Safety initialization enforcement.
- **C99 Conformance (`156 -> 171 = 170 SAME + 1 REFUSED + 0 STDOUT_DIFF`) & `DIFF_ORACLE 184/0/0`**:
  - Fixed preprocessor `#` stringification whitespace (`macro-indirect-recursion-inhibition.c`), brace-elided unsized struct array `sizeof`, and Batch 8/9 refusals (with 12/12 public releases `v0.5.101..v0.5.112` Known Issues retrofitted).
  - `facts/c99-features.tsv`: 72 subclauses = 61 supported, 4 partial, 7 refused.

## Verification Matrix (`c5b9df10782d57b82dc907a857129a6515ca5cb3`, Run `48761520691` — 6/6 Native Targets + `modsys-p0-bootstrap` `48761520470`)
| Target | Job ID | `SYNTAX_MATRIX` | `DIFF_ORACLE` | `GEN_CPROG` / `C99_CONFORM` / Ratchets | Status |
|---|---|---|---|---|---|
| `linux-x86_64` | `149902392420` | `ALL_32_CI_GATES_HARD_PASS` | `184/0/0` (`g3_sha256=40c349f1663e`) | `C99_CONFORM 171=170+1+0`, `ALL_32_CI_GATES_HARD_PASS` | PASS |
| `linux-arm64` | `149902392545` | `113 = 109+2+2` (0 diff/crash) | `184 = 178+0+6` (0 diff/skip) | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 0==0` | PASS |
| `macos-x86_64` | `149902392372` | `113 = 111+0+2` (0 diff/crash) | `184 = 175+7+0+2(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 7==7` | PASS |
| `macos-arm64` | `149902392521` | `113 = 109+2+2` (0 diff/crash) | `184 = 172+4+6+2(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 4==4` | PASS |
| `windows-x86_64` | `149902392002` | `113 = 108+2+2+1(skip)` | `184 = 149+18+6+11(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP 11==11` | PASS |
| `windows-arm64` | `149902392502` | `113 = 108+2+2+1(skip)` | `184 = 149+18+6+11(skip)` | `GEN_CPROG PASS 25/25`, `ORACLE_DIFF_RATCHET 18==18`, `WIN_SKIP 11==11` | PASS |

- `modsys-p0-bootstrap` (`48761520470`, job `149902390864`): `success` (`gcc` & `clang` C-seed -> `g1` -> `g2 == g3`).

## North Star Scoreboard (`release/scoreboard-v0.5.113.md`, median-of-3)
- **D4 Startup (`-run`)**: `cx` 14.9ms cold / 6.8ms warm vs `python3` 20.5/15.6ms, `node` 45.6/42.4ms, `bun` 1.3/0.9ms.
- **D5 Compile (`bench/fib.c`)**: `cx` 17.3ms vs `gcc -O0` 53.5ms, `gcc -O2` 94.4ms, `clang -O2` 125.8ms (`tcc` MISSING).
- **D6 Runtime (`cx` vs `gcc -O2`)**: `fib` 301.6ms vs 67.6ms, `sieve` 1834.6ms vs 1241.1ms, `hash` 1445.7ms vs 392.9ms, `matmul` 696.8ms vs 101.6ms, `qsort` 3713.5ms vs 891.0ms.
- **D12 Self-Compile & Size**: `cx -O2` self-compile 1115.5ms, last self-compiled binary 2,441,370 bytes, installed APE 12,244,112 bytes (`SIZE_BREAKDOWN format=ape text=2413568 data=1536 packed_unaccounted=9822329`).
- **External Corpus `#include` Audit**: `bbt-zgrid` `NOT_PRESENT` (read-only), `moltbaby` `scanned=0 hit_files=0 hit_lines=0`.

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
