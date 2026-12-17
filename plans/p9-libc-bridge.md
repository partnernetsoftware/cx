# P9: libc bridge: tiny asm forwarding to the system libc (cc, 2026-12-12 00:10)

Owner idea, learned from tinycc: do not carry or recompile a C library. Forward libc calls to the
system's own libc through minimal machine-code stubs, and keep the forwarding layer table-driven and
tiny.

## Current implementation
- At `766b9329e57d`, `wc -c src/cx_libc_gen.cx` measures 204,706 B of source-file bytes.
  The file contains generated libc source strings that cx compiles on demand. The file length
  is not the embedded payload size per slice, nor a prediction of compiler binary savings.
- macOS output uses raw syscalls (`svc 0x80`, `0x2000000|n` class numbers, `SYS_gettimeofday`).
  Apple does not guarantee the syscall ABI; only libSystem is stable. This is a correctness risk on
  every macOS update, and it is why `clock_gettime` and `environ` broke today.
- `hello.c` (printf): cx static output is 22,889 B; gcc -O2 dynamic is 15,960 B; tcc dynamic is a few
  KB.

## Design

### B1. One forwarding table, generated
- `facts/libc-bridge.tsv` has one row per bridged function: the std L0 symbol, the system symbol per
  target (glibc/musl, libSystem, ucrt/kernel32), the calling convention class and the variadic flag.
- `abi_sig` 的返回值部分沿用 `src/cx_builtin_abi.cx`：`c` 表示 `char *`，`p` 表示 `void *`，`i` 表示 `int`。桥表生成时从同一来源读取，不另写返回类型。
- A generator with `--check` emits, for each target:
  - the import records;
  - one stub per function: on x86_64 `jmp *[rip+GOT]` (6 bytes); on arm64 `adrp/ldr/br` (12 bytes).
- No hand-written per-function asm.

### B2. Object-format import machinery, shared (ties to R3)
- **ELF:** PT_INTERP + DT_NEEDED libc + GOT/PLT-less direct GOT calls (no lazy binding).
- **Mach-O:** LC_LOAD_DYLIB libSystem + chained fixups / `__got`.
- **PE:** the IAT already exists (`cx_pe64_set_imports`); extend it to ucrt.
- All of this lives in `cx_elf64`, `cx_macho` and `cx_pe64` only.

### B3. Per-target default (owner, 2026-12-12: all six targets bridge to the system libc)
| Target | Default | Reserved option |
|---|---|---|
| Linux (both) | system libc bridge (glibc; musl recognised by its loader path) | `--libc=static` (L0 syscalls), kept as a reserved slot, not optimised now |
| macOS (both) | libSystem bridge | none (raw syscalls are not a supported ABI) |
| Windows (both) | kernel32 + ucrt bridge | none |
No special effort for agy2 or containers: they run on hosts with a system libc.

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
| D4 `-run` cold, native ELF | 0.6 ms in the [v0.5.115 release benchmark](../release/notes-v0.5.115.md) | compare again on the same host with the same workload |
| D5 compile (`fib.c`) | 18.6-23.2 ms | -30% |
| compiler slice bytes | measure the comparable artifact using `tools/size-breakdown.cx` | report the measured delta after retiring the embedded libc source |
| macOS raw syscall sites in src | > 0 | 0 |

## Slices
- **S1 (v0.5.117, held out of v0.5.116):**
  - the bridge table, generator, and Linux ELF + macOS Mach-O import emission;
  - Linux x86_64 and ARM64 behavior checks while the Linux default remains unchanged;
  - macOS libSystem bridge for the functions the std L0 uses today;
  - ratchet macOS raw syscall sites to zero after both native macOS cells pass.
- **S2 (v0.5.118, after S1):**
  - Windows UCRT bridge;
  - `-run` dlsym binding;
  - the D4/D5 measurement.
- **S3 (v0.5.119, after S2):**
  - Linux default switches to the system libc bridge; `--libc=static` kept as a reserved slot;
  - std/libc precompiled blobs replacing the source strings (R4);
  - `cx_libc_gen.cx` retired.

### Bridge schedule for three ARM64 symbol gaps

This is an input to the future `facts/libc-bridge.tsv`, not a claim that
the bridge or these imports are live. A dash means there is no direct import
with the required ABI. Do not generate a stub for a dash.

| cx spelling | Linux glibc/musl (default in S3) | macOS libSystem (S1) | Windows UCRT (S2) | ABI and disposition |
|---|---|---|---|---|
| `cx_path_join` | - | - | - | Private cx helper, not a system libc function. Keep it in cx; share the bounded join helper when needed. Do not invent a symbol or export it as std API. |
| `mkstemp` | `mkstemp` | `mkstemp` | - | Fixed ABI, `int (char *)`. On Windows leave refused until an L0 shim can atomically create the file and return an open descriptor. `_mktemp_s` only chooses a name, so it is not a compatible redirect. |
| `perror` | `perror` | `perror` | `perror` | Fixed ABI, `void (const char *)`. Use the same system libc's `errno` and stderr; verify the binding and error text before removing the cx fallback. |

On `2ab05eadc058`, the Linux and macOS ARM64 backends already link
`perror` and `mkstemp`; only Windows ARM64 rejects those two. `cx_path_join`
is refused on all three ARM64 backends. The package-side unsupported matrix
records those five compiler refusals without adding fake public exports.

## 7. Thin std over the bridge (cc, 2026-12-12; owner: std + libc should become very thin, with no performance loss)

### Today, measured (cx-pkgs origin/main, cx origin/v0.5.115)
- `std/sys` + `std/libc`: 52 files, 475,211 B. Largest:
  - fs 68 KB, proc 64 KB, sysnums 44 KB, net 40 KB, posix 37 KB;
  - time 18 KB, sig 17 KB, cx_time_fmt 16 KB.
- Per-OS files: `cx_darwin_dirent`, `cx_perror_linux`, `cx_stdout_linux`, `netwin`.
- At the v0.5.116 freeze base, the generated `src/cx_libc_gen.cx` source file is 204,706 B.
  Measure binary impact separately for each target.
- Most of this re-implements what every system libc already does: syscall numbers per OS, dirent
  layouts, errno text, stdio buffering, time formatting.

### Target layering
1. **L0 = `facts/libc-bridge.tsv` + generated stubs.**
   - Zero hand-written code per function.
   - Calls are a direct GOT jump, the same cost as `gcc -fno-plt`. There is no wrapper frame, so there
     is no performance loss; vectorised memcpy and friends come for free from the system libc.
2. **std/sys = contracts, not implementations.**
   - Each exported function is either the bridged libc function itself (same name, same ABI), or a
     thin wrapper that only:
     - maps errors to the std error model;
     - enforces the P7 module contract (bounds, ownership, nullability).
   - No syscall numbers, no struct layouts, no per-OS files.
3. **Shims only where libc itself differs and cx promises one behaviour.**
   - Windows gaps (fork/exec spawn model, poll, signals, dirent);
   - output-text consistency (nan/inf, strerror);
   - deterministic qsort.
   - Every shim is listed in the table with its reason, and each needs an oracle test proving it is
     needed.
4. **Linux-only extras** (landlock, inotify) go through the bridged `syscall()` libc entry, with the
   numbers taken from the libc headers' facts. No sysnums table of our own.

### Targets (each is a gate with an only-shrink ratchet)
| Measure | Today | Target |
|---|---|---|
| std/sys + std/libc bytes | 475 KB | <= 64 KB (owner 2026-12-12), stretch <= 32 KB |
| per-OS std files | 4 | 0 (shims are per-function rows, not per-OS files) |
| sysnums / syscall-number rows | 44 KB of tables | 0 on bridged targets |
| generated libc source file | 204,706 B (`src/cx_libc_gen.cx` at `766b9329e57d`) | 0 (`cx_libc_gen.cx` retired) |
| shims | n/a | listed, each with a reason and an oracle test |
| per-call overhead vs gcc | n/a | equal: one indirect jump (bench: 10M calls of strlen/memcpy/write) |

### Order of work inside S1 (Linux + macOS)
1. Bridge table schema, generator `--check`, ELF and Mach-O import emission. Test: hello, printf,
   fopen/fread, opendir/readdir, clock_gettime, getenv on 4 cells.
2. Move std/sys fs, time, env and io to bridged calls. Delete their syscall paths, `cx_darwin_dirent`,
   `cx_stdout_linux` and `cx_perror_linux`. Oracle tests must stay byte-identical.
3. Measure D4, D5, hello size and the per-call bench before and after; report in the freeze request.
4. cc reviews the bridge table schema and the shim list before step 2 starts.

### Why 64 KB is reachable (owner raised the target from 120 KB, 2026-12-12)
- Bridge stubs: about 500 functions x 6-12 B = 3-6 KB of machine code, all generated from one table.
- Contracts: error mapping and P7 checks are one shared asm or cx helper per error-model class
  (pure, errno-int, errno-ptr, handle), not per function. That is about 10 classes, roughly 2 KB.
- Shims: Windows process/poll/signal/dirent, nan/inf and strerror text, deterministic qsort. Each is
  small; budget 20-30 KB in total.
- Hot paths (memcpy/memset/strlen/memchr/strcmp/memcmp) come from the system libc on bridged
  targets, so they cost 0 bytes; the reserved static slot carries its own asm versions outside this
  budget.
- Total estimate: 25-40 KB. The 64 KB gate leaves room; 32 KB is the stretch.

## 8. Future: the same table drives a cx mini libc for embedded and new ISAs (owner, 2026-12-12)
- The bridge table is the single contract between cx programs and "a libc". Each row is resolved one
  of two ways:
  - (a) forward to a system libc through a GOT stub (hosted targets);
  - (b) link a cx mini libc implementation of that row (targets with no system libc: bare metal,
    RTOS, new ISAs such as RISC-V or Xtensa).
- The reserved `--libc=static` slot becomes `--libc=cx-mini`. It is built from the same rows, with
  per-row implementations in cx-pkgs `std/mini/` over a tiny per-board L0 (putc, sbrk or a static
  heap, a clock, exit).
- Porting cx to a new ISA then needs only:
  - a backend (Tape lowering, P5);
  - the object writer;
  - the mini L0 for the board.
  Every cx program above the std contracts moves unchanged.
- Design constraints to keep now, so this stays cheap later:
  - no row may assume an OS;
  - `contract` and `err_model` stay target-neutral;
  - shims stay portable cx (they are already the core of a mini libc).
- Not scheduled. Roadmap backlog after P5 T4 and P9 S3.

## 9. Forwarding taxonomy and ABI hygiene (freeze-spec 3.2j, v0.5.136)

1. **Three-class split of libc symbols (target policy):**
   - **Stateful** (heap, stdio/FILE, locale, env, errno, signals, threads, descriptors): target policy is to forward to the system library on macOS (`libSystem`) and Windows (`ucrt`/`kernel32`); rows currently marked `-` in `facts/libc-bridge.tsv` are not yet migrated.
   - **Text/formatting** (`printf`/`snprintf`/`sscanf`/`strtod`/etc.): implemented in cx's own portable C so formatting and parsing semantics stay identical across all six targets.
   - **Pure functions** (string/memory/math/character helpers): governed by differential/reference tests; may be forwarded or implemented in portable C as long as reference parity holds.
2. **Single owner per state domain:** Within one process, each state domain must have exactly one owner. Mixing owners across the bridge is forbidden (for example, allocating with cx's `malloc` and freeing with the system `free`, or vice versa).
3. **ABI-clean forwarding rows only:** Only rows with target-clean signatures may be forwarded directly. Signatures containing `long`, `wchar_t`, or by-value layout-dependent structs must not be forwarded directly (they go through an explicit shim or portable implementation).
4. **Linux static default:** Linux output remains static by default; dynamic libc on Linux is a planned output mode (tracked for `v0.5.143` per freeze-spec 3.2j, subject to PRD S3 gating/review rather than a guaranteed delivery commitment).
