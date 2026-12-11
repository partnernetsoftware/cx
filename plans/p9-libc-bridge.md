# P9: libc bridge: tiny asm forwarding to the system libc (cc, 2026-12-12 00:10)

Owner idea, learned from tinycc: do not carry or recompile a C library. Forward libc calls to the
system's own libc through minimal machine-code stubs, and keep the forwarding layer table-driven and
tiny.

## Today (evidence, origin/v0.5.115)
- `src/cx_libc_gen.cx` embeds 140 KB of std/libc C source as string literals. Every user compile
  parses and compiles the parts it needs, which costs D5 compile time and D4 `-run` cold start.
- Each of the four APE slices carries the whole libc source again.
- macOS output uses raw syscalls (`svc 0x80`, `0x2000000|n` class numbers, `SYS_gettimeofday`).
  Apple does not guarantee the syscall ABI; only libSystem is stable. This is a correctness risk on
  every macOS update, and it is why `clock_gettime` and `environ` broke today.
- `hello.c` (printf): cx static output is 22,889 B; gcc -O2 dynamic is 15,960 B; tcc dynamic is a few
  KB.

## Design

### B1. One forwarding table, generated
- `facts/libc-bridge.tsv` has one row per bridged function: the std L0 symbol, the system symbol per
  target (glibc/musl, libSystem, ucrt/kernel32), the calling convention class and the variadic flag.
- A generator with `--check` emits, for each target:
  - the import records;
  - one stub per function: on x86_64 `jmp *[rip+GOT]` (6 bytes); on arm64 `adrp/ldr/br` (12 bytes).
- No hand-written per-function asm.

### B2. Object-format import machinery, shared (ties to R3)
- **ELF:** PT_INTERP + DT_NEEDED libc + GOT/PLT-less direct GOT calls (no lazy binding).
- **Mach-O:** LC_LOAD_DYLIB libSystem + chained fixups / `__got`.
- **PE:** the IAT already exists (`cx_pe64_set_imports`); extend it to ucrt.
- All of this lives in `cx_elf64`, `cx_macho` and `cx_pe64` only.

### B3. Per-target default
| Target | Default | Why |
|---|---|---|
| macOS (both) | libSystem bridge | the only supported ABI; removes raw syscalls |
| Windows (both) | kernel32 + ucrt bridge | the only stable ABI |
| Linux (both) | static L0 syscalls (current); `--libc=system` bridges to glibc/musl | static keeps "runs anywhere, no dependency" for agy2 and containers |

### B4. `-run` the tcc way
- In `-run` mode, resolve bridged symbols once in-process (dlopen/dlsym via `std/sys/dl.cx`) and
  write the addresses into the GOT of the in-memory image.
- Nothing from libc is compiled at run time.
- Expected: a large D4 cold-start and D5 gain.

### B5. What stays in cx (std/libc .cx)
- Functions where cx must behave the same on all six targets, or where the system versions differ:
  - printf formatting of nan/inf;
  - strerror text;
  - sscanf varargs (fixed today);
  - deterministic qsort.
- These stay as portable cx code, compiled once per target at compiler build time as precompiled
  blobs (R4), not reparsed per user compile.
- The bridge table marks each function `bridge` or `cx`. Rows may move between the two only with an
  oracle test proving identical output.

### B6. Hot paths in asm (ties to the earlier asm ruling)
- memcpy, memset, strlen, memchr, strcmp and memcmp: on Linux static builds use the SSE2/NEON versions
  in cx-pkgs std; on bridged targets call the system versions, which are already tuned.

## Fit with the architecture
- The bridge is the std L0 layer itself. Only L0 touches the system libc; modules above see the same
  `#pragma cx use` API. No `#include` returns.
- It shrinks the unsafe surface: raw syscall code on macOS and Windows goes away.

## Metrics (before and after, per target)
| Measure | Today | Target |
|---|---|---|
| hello binary bytes | 22,889 (static, Linux) | <= 4 KB bridged; static unchanged or smaller |
| D4 `-run` cold, native ELF | about 2.6 ms | below bun (1.0 ms) |
| D5 compile (`fib.c`) | 18.6-23.2 ms | -30% |
| compiler slice bytes | about 2.42 MB | -140 KB or more (embedded libc source gone) |
| macOS raw syscall sites in src | > 0 | 0 |

## Slices
- **S1 (v0.5.116):**
  - the bridge table and generator;
  - macOS libSystem bridge for the functions the std L0 uses today;
  - raw syscall sites on macOS ratcheted to 0;
  - native CI on both macOS cells.
- **S2 (v0.5.117):**
  - Windows ucrt bridge;
  - `-run` dlsym binding;
  - the D4/D5 measurement.
- **S3 (v0.5.118):**
  - Linux `--libc=system` option;
  - std/libc precompiled blobs replacing the source strings (R4);
  - `cx_libc_gen.cx` retired.
