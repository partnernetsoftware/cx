# Native fault entry for `cx run --check` on six targets (`plans/check-native-entry.md`)

| Milestone | Scope | Target version | Status | Owner |
|---|---|---|---|---|
| M0 | This plan; Linux switch from the runtime trampoline to a lowerer-emitted entry stub | v0.5.138 | landed on `lane/claude/check-native-entry-138`; x86_64 green locally, lnx/arm64 and Lane-Ir/Lane-APE CI pending; size baseline needs cc approval | cc (direction), claude |
| M1 | `osx/x86_64` and `osx/arm64`: checked allocator, `sigaction`, entry stub | v0.5.138 if ready in time, else v0.5.139 | in v0.5.139 (b78e364c, plus the scope=tape rows of `lane/claude/check-darwin-139`); Linux host evidence only, both macOS native cells (four cases plus the `malloc_zone_from_ptr` forward must execute and print PASS; SKIP does not count) and Lane-Ir/Lane-APE pending | cc (direction), claude |
| M2 | `win/x86_64` and `win/arm64`: checked allocator, vectored handler, entry stub, `.pdata` order check, CRT import capacity 32 | v0.5.139 | planned | team |
| Side | Windows Tape allocator routes to the Linux mmap arena (agy0 report) | v0.5.138 | open, agy0's own lane (not this plan) | agy0 |

Ruling (cc, v0.5.138): on every OS, `cx run --check` enters its fault handler through a C-ABI entry stub that
the Tape lowerer emits into the image's text, targeting a named Tape function. This replaces the trampoline
that the checked runtime wrote at run time. Reasons: keep W^X (no page is ever written and then made
executable), no `MAP_JIT` on Darwin, one path for six targets. Windows evidence comes only from native
Windows CI jobs, never from Wine. Reviewer: agy0.

Reviewer rulings (cc and agy0, mailbox comment 7835486572): Q1 the internal builtin `__cx_centry`, designed
so that it can later mark thread entries and `atexit` handlers, not the `__cxh_sig` magic name; Q2 the
Windows non-`--check` allocator fix is agy0's own v0.5.138 lane and stays out of this plan; M2 moves to
v0.5.139 and gains the two items in section 9; M0 and M1 target v0.5.138 if ready in time, else v0.5.139.

Section 1 cites line numbers of the M1 lane head (`lane/claude/check-darwin-138`, replayed onto v0.5.139). Sections 2 to 6 still cite
5ce8dc2 line numbers for the unchanged Windows code; they are refreshed when M2 starts.

## 1. Current state

- `--check` is accepted for `lnx/x86_64`, `lnx/arm64`, `osx/x86_64` and `osx/arm64`; `win/*` and
  `cx build --check` exit 2 (`src/cx_main.cx:6378-6388`). On a host that is not the osx target, `run --check
  -b osx/*` lowers the Mach-O image (frontend, entry stubs, Mach-O writer) and then refuses with
  `cx: --check image for target=osx/<arch> built; running it needs an osx/<arch> host` (rc 2,
  `src/cx_main.cx:6619-6638`); a frontend or lowerer failure there is `CXM-tape-unsupported` (rc 1).
  `--check` never takes the Darwin JIT block path (`:6457`).
- The checked allocator is one shared core (`cx_checked_alloc_src`, `src/cx_tape_front.cx:5074`) plus a
  per-OS primitive fragment from a two-row table indexed by OS (`cx_checked_prim_src`, `:5236`), joined by
  `cx_checked_alloc_text` (`:5263`); no `#if`, no string patching. The primitives are
  `__cxh_install`, `__cxh_reraise`, `__cxh_fault_addr`, `__cxh_sys_owns`, `__cxh_sys_free` and
  `__cxh_sys_realloc`. The core maps with `MAP_PRIVATE | MAP_ANON` from `facts/posix_abi.tsv`; the fragment
  takes `SIGSEGV`, `SIGBUS`, `SA_SIGINFO` and `SA_NODEFER` from the same table, and only the Linux kernel flag
  `SA_RESTORER` and the `si_addr` offsets stay per-OS literals inside the fragment (section 4).
- Fault entry, Linux (M0): `rt_sigaction` for SIGSEGV and SIGBUS (7) with `0x44000004` =
  `SA_SIGINFO|SA_RESTORER|SA_NODEFER` and restorer `__tape_linux_sigret`. No page is mapped executable at
  run time.
- Fault entry, Darwin (M1): libSystem `sigaction` through the alias row `__sigaction` for SIGSEGV (11) and
  SIGBUS (10), record `{handler, mask u32, flags i32}` with flags `0x50` = `SA_SIGINFO|SA_NODEFER`;
  libSystem installs its own `_sigtramp`, so there is no restorer; `si_addr` at `info + 24`; non-heap faults
  reset to `SIG_DFL` and `kill(getpid(), sig)`.
- `__cx_centry(fn)` (`fe_centry`, `:1454`) lowers to `.lea r0 __cxe.<label>` for a defined Tape function
  with at most four integer or pointer parameters; user source spelling it gets
  `CXM-reserved-name: __cx_centry is internal to the compiler runtime`. The general `__cx_` prefix is not
  reserved in user code (a user function `__cx_foo` compiles and runs under both backends); only the
  builtin's own name is refused.
- Lowerer stubs: `x64_centry_stubs` (`src/cx_lower_x64.cx:886`) and `a64_centry_stubs`
  (`src/cx_lower_a64.cx:86`) emit one stub per distinct `__cxe.` reference after the body, found by
  `tape_lower_centry_target` (`src/cx_tape_codec.cx:1320`). ELF, CXTB and (since M1) Mach-O images get
  stubs (`src/cx_lower_x64.cx:1753`, `src/cx_lower_a64.cx:548`); PE images do not yet. The Darwin arm64
  stub reloads `x28` with `adrp x28, GOT page` before the call (`src/cx_lower_a64.cx:109`, fix kind 8),
  patched in `darwin_slots` (`src/cx_main.cx:5691`) by `cx_tape_macho_got_adrp` (`src/cx_macho.cx:537`),
  which uses the writer's own layout; a JIT block image refuses a kind-8 fix (`src/cx_main.cx:5961`).
- The handler `__cxh_sig` (`src/cx_tape_front.cx:5129`) never returns on Linux or Darwin (`_exit(120)` or
  re-raise).
- Darwin routing (M1): under `--check`, `fe_darwin_find_rt` (`src/cx_tape_front.cx:4695`) drops the
  `malloc calloc realloc free strdup` rows and `fe_emit_posix` keeps `FPX_ALLOC` (`:5285`), so the checked
  allocator owns the heap. New allowlist rows (`:4688-4689`): `__sigaction`, `__free`, `__realloc`
  (`FD_ALIAS`) and `malloc_zone_from_ptr`. `free`/`realloc` of a pointer the checked allocator does not
  know goes to libSystem when `malloc_zone_from_ptr` owns it (`getcwd(NULL, 0)`, `realpath(p, NULL)`),
  otherwise `heap-unknown-free` as before. Plain `sigaction` stays refused for user code. Without
  `--check` nothing changed: non-check `--via-tape` images are byte-identical to the M0 head.
- Windows: the `win_rt` runtime is built with `memset(0)` and has no `heap_check` (`src/cx_main.cx:6621-6627`
  at 5ce8dc2). Any Windows Tape program that calls `malloc` or `getenv` was rejected on 5ce8dc2 (both
  `win/x86_64` and `win/arm64`: `cx: CXM-unimplemented-builtin: __mmap`) because `fe_emit_posix` has no
  Windows arm and the non-check branch emits the Linux mmap arena; the fix is agy0's lane.
- Gate: `tools/check-tape-heap-safety.cx` (`facts/prepush-gates.tsv:139` on Linux CI; since M1 also
  `ci-behav-gate.cx unix-checks` on `macos-arm64` and `macos-x86_64`, `tools/ci-behav-gate.cx:443-449`)
  is host-aware. Sections 1 to 3 (red, overflow, null deref, valid) run on every host; 3c (native entry,
  `/proc/self/maps`) is Linux-only and prints `TAPE_HEAP_NATIVE_ENTRY SKIP host=osx/... reason=no-proc-self-maps`
  on macOS; 3d `TAPE_HEAP_SYSTEM_FORWARD` checks the libSystem forward; section 4 asserts each refusal with
  its diagnostic (`refuse=3/3`: `win/x86_64`, `build --check`, the osx target that is not the host) and
  prints `TAPE_HEAP_OSX_CROSS PASS ... built_refused=N/N`; the block-cache half of section 5 prints
  `TAPE_HEAP_BLOCK_CACHE SKIP` on `osx/x86_64`, which has no block path.
- W^X: `tools/check-wx-segments.cx` checks static image segments for six targets x two backends; the run-time
  side is covered by the native-entry assertion of the heap gate on Linux hosts.

## 2. Is there already a C-ABI entry for address-taken Tape functions? No.

`plans/indirect-call-abi.md` 2.0 ("Path A") makes the address of a CX function its direct code address,
callable with the platform ABI, but that holds for the default backends. In Tape:

- A Tape function address is a Tape label; indirect calls are Tape-to-Tape `callr r5` with `r2 = nargs`
  (`src/cx_tape_front.cx:3486-3490`). Arguments 0 and 1 travel in `r0`/`r1`, the rest in the caller's
  outgoing block, read back through `r3` (incoming `r7`) in the callee prologue (`:3462-3474`,
  `:6017-6025`, `:7877-7879`). No lowerer emits a native prologue per function.
- Passing a function pointer to a native call is refused: `fe_darwin_direct` rejects any argument with a
  callback type (`f->callbacks.last_cb`, `:4449`).
- The only C-ABI entries that exist are the fixed program entries: Linux/Darwin x86_64 at offset 0
  (`src/cx_lower_x64.cx:906-921`; Darwin saves rbp, rbx, r15), Darwin arm64 (`src/cx_lower_a64.cx:114-131`;
  saves x19..x28, x29, x30), Win64 x86_64 (`src/cx_lower_x64.cx:2089`), Windows arm64
  (`src/cx_lower_a64.cx:806-880`).

So the signal handler cannot simply be an address-taken function; a stub is needed. The design stays small
because the stub is a variant of the existing entry stubs and is emitted only on reference, like
`__tape_linux_call` / `__tape_linux_envp` (`src/cx_tape_codec.cx:1269-1277`, `src/cx_lower_a64.cx:89-112`).

## 3. The entry stub

### 3.1 How it is named in source

The checked runtime writes `__cx_centry(__cxh_sig)`. The frontend lowers it to `.lea r0 __cxe.<label>`,
where `<label>` is the function's Tape label (`fe_fn_label`, `src/cx_tape_front.cx:1438-1444`). The
lowerer sees a reference to an undefined `__cxe.` label and emits one stub per distinct target, after the
body. No new Tape record kind or opcode is needed (`facts/tape-records.tsv` unchanged).

`__cx_centry` is a compiler-runtime builtin (F4i, internal; ruling Q1): user code spelling it is refused
with `CXM-reserved-name`. It is not base surface and no user callback is enabled by it. The builtin takes a
function, not a role, so a later thread entry or `atexit` bridge reuses it unchanged; a role that needs a
different stub shape (Windows unwind data, a returning handler) is a lowerer property of the target, not a
new builtin. User callbacks into native code (`qsort` from libSystem, user `sigaction`) remain refused in
`fe_darwin_direct`; their general form is the reverse direction of the platform calling convention (freeze
spec 3.2i) and is out of scope. The Linux restorer is not an entry: the runtime declares
`void __tape_linux_sigret(void);` and takes its address, and the lowerer emits it on reference like
`__tape_linux_call`.

### 3.2 Register contract per target

Tape bank: x86_64 `r0..r7` = rax, rcx, rdx, rbx, rsi, rdi, r8, r9 (`x64_hw_to_vreg`,
`src/cx_lower_x64.cx:644-650`), scratch r10, r11, xmm0, xmm1 (`:1`), `r15` = envp. arm64 `r0..r7` =
x19..x26, `x27` = envp, `x28` = Darwin GOT base (`src/cx_lower_a64.cx:115-124`). The stub takes up to four
integer/pointer C arguments: C arg 0 -> `r0`, arg 1 -> `r1`, args 2 and 3 -> a 32-byte block on the
machine stack at slots 2 and 3, and `r7` -> that block. It calls the Tape function, which restores `r7`
and `sp` on return (`:6008`), then moves `r0` to the C return register.

| Target | C args in | Saved by the stub | Frame and alignment | Return |
|---|---|---|---|---|
| `lnx/x86_64`, `osx/x86_64` (SysV) | rdi, rsi, rdx, rcx | rbp, rbx, r12, r13, r14, r15 | push rbp + 5 pushes + `sub rsp,40` -> 16-byte aligned at `call` | rax already `r0` |
| `win/x86_64` (Win64) | rcx, rdx, r8, r9 (store r8, r9 to the block first) | rbp, rbx, rsi, rdi, r12-r15, xmm6-xmm15 | 16-byte aligned at `call`; 32-byte home area; `.pdata`/`.xdata` entry | rax |
| `lnx/arm64` (AAPCS64) | x0..x3 | x29, x30, x19..x28, d8..d15 | `stp` pairs, sp 16-byte aligned | `mov x0, x19` |
| `osx/arm64` (Apple) | x0..x3 | same; x18 never touched | same; then re-materialise `x28` = GOT page (below) | `mov x0, x19` |
| `win/arm64` | x0..x3 | same; x18 (TEB) never touched | same; `.pdata`/`.xdata` (rdata grows as at `src/cx_tape_codec.cx:550-552`) | `mov x0, x19` |

Notes:
- The stub saves the full callee-saved set of the ABI, not only what Tape touches today, so a later
  lowerer change cannot silently break it. Cost is irrelevant on a fault path.
- The argument block on the machine stack replaces the static `__cxh_sf`, so the stub is reentrant.
- Darwin arm64 reaches libSystem through `x28` (GOT fixups `kind 6/7`, `src/cx_lower_a64.cx:574-586`). At
  signal entry `x28` holds whatever the interrupted code had (possibly libSystem's own), so the stub loads
  the GOT page with an ADRP, as the Mach-O writer already does for the program entry
  (`src/cx_macho.cx:482-483`); the writer gains one patch site per stub. Darwin x86_64 calls imports
  rip-relative (`src/cx_lower_x64.cx:296-301`) and needs nothing.
- Windows stubs must be covered by per-function unwind data like every other function
  (`src/cx_tape_codec.cx:769`, `plans/win-pe-unwind.md`), because the dispatcher may walk through them.

## 4. Fault entry per OS

| | Linux | Darwin | Windows |
|---|---|---|---|
| Registration | `rt_sigaction` syscall row (exists) | libSystem `sigaction` via the alias row `__sigaction` (M1) | kernel32 `AddVectoredExceptionHandler(1, stub)` (new import row) |
| Record | kernel `struct sigaction`, 32 bytes: handler, flags, restorer, mask | user `struct sigaction`, 16 bytes: handler (8), `sa_mask` (u32), `sa_flags` (i32) | none |
| Flags | `SA_SIGINFO|SA_RESTORER|SA_NODEFER` on both arches (M0) | `SA_SIGINFO` = 0x40, `SA_NODEFER` = 0x10 | first handler (`1`) |
| Signals / codes | SIGSEGV 11, SIGBUS 7 | SIGSEGV 11, SIGBUS 10 | `ExceptionCode == 0xC0000005` only |
| Fault address | `siginfo + 16` | `siginfo + 24` (after six 32-bit fields) | `EXCEPTION_POINTERS->ExceptionRecord` (+0), `ExceptionInformation[1]` at +0x28 |
| Heap fault | report, `_exit(120)` | report, `_exit` via `.d._exit` (`src/cx_tape_front.cx:3245`) | report via `_write(2)`, `ExitProcess(120)` |
| Other fault | `SIG_DFL`, `kill(getpid(), sig)` | `sigaction(sig, SIG_DFL)`, `kill(getpid(), sig)` | return `EXCEPTION_CONTINUE_SEARCH` (0) |

- Linux restorer (M0): the restorer does not point back at the handler. The lowerer emits a two-instruction
  `rt_sigreturn` helper `__tape_linux_sigret` on reference (x86_64 `mov eax,15; syscall`; arm64
  `mov x8,#139; svc #0`), and both arches set `SA_RESTORER`, so the runtime source has no arch split. The
  handler still never returns on Linux; a returning SIGUSR1 handler built through the same stub and restorer
  was run once on lnx/x86_64 (ELF and CXTB) during M0 and kept three live locals across the signal.
- Windows is the one OS where the stub returns into the OS (non-heap faults), so callee-saved preservation
  is exercised there. Filtering on 0xC0000005 leaves stack overflow (0xC00000FD, G1e in
  `plans/win-pe-unwind.md`) and breakpoints untouched; the entry already sets `SetThreadStackGuarantee`
  (`src/cx_lower_x64.cx:2089`), which gives the handler stack after a guard hit.
- Constants: the shared core uses `MAP_PRIVATE | MAP_ANON` from `facts/posix_abi.tsv` (they differ per OS),
  resolved per target by `cx_tape_abi_const` / `cx_tape_darwin_const`; `SIGSEGV` resolves the same way.
  `SIGBUS`, `SA_SIGINFO` and `SA_NODEFER` are `scope=tape` rows of the same table (ruling: one table, no
  second one). The generator emits them after every default row, so `cx_posix_const_count()` and the
  frozen default backends keep their name set (a default-backend use is still
  `cx: x86_64 unresolved symbol: SIGBUS`), while the Linux and Darwin Tape resolvers use
  `cx_posix_tape_const_count()`. Windows resolves only default rows; the tape rows carry `win` 0.
  `tools/check-posix-abi-oracle.cx` compares every row, tape rows included, with the system headers and the
  `--via-tape` probe on the four POSIX cells, and leaves tape rows out of the default-backend probe; the Linux
  values are confirmed locally, the Darwin values (SIGBUS 10, `SA_SIGINFO` 0x40, `SA_NODEFER` 0x10) only on
  the `macos-arm64` and `macos-x86_64` cells. `SA_RESTORER` (0x04000000) is not a libc header constant, so it
  stays a literal next to the kernel record layout; `si_addr` is at +16 on Linux and +24 on Darwin.

## 5. Allocator routing under `--check`

- Linux: unchanged. The checked source defines all five names; runtime fragments that allocate (`getcwd`,
  env, FILE) pull `FPX_ALLOC` and use it (`src/cx_tape_front.cx:4595-4596`).
- Darwin: when `rt->heap_check`, `fe_posix_builtin` must not take the `fe_darwin_calls` row for
  `malloc calloc realloc free strdup`, and `fe_emit_posix` must not drop `FPX_ALLOC` (`:4929`). libSystem
  still hands out its own heap memory (`getcwd(NULL, 0)`, `realpath(p, NULL)`, `:4378`). `free` of an
  unknown pointer therefore asks `malloc_zone_from_ptr(p)`: non-null -> forward to the system `free`
  (alias row `__free` -> `.d.free`, the existing `FD_ALIAS` action, `:4422`); null -> `heap-unknown-free`
  as today. `realloc` of a libSystem pointer forwards to `.d.realloc` the same way.
  `mmap` failure on Darwin is `MAP_FAILED` (-1), which the existing `>= -4095` test already treats as error.
- Windows, without `--check` (agy0's own v0.5.138 lane, ruling Q2; recorded here as the M2
  prerequisite): give `fe_emit_posix` a Windows arm that routes the heap group to UCRT
  `malloc calloc realloc free` (already imported, `src/cx_tape_codec.cx:419-433`) and builds
  `strdup` on them, so the heap is one group with one owner (freeze spec 3.2j rule 1).
- Windows, with `--check`: the checked allocator owns the heap. Primitives come from kernel32
  `VirtualAlloc(MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE)`, `VirtualProtect(PAGE_NOACCESS)` (not
  `PAGE_GUARD`, which is one-shot), `VirtualFree(MEM_RELEASE)`. The Tape PE imports only the 21 UCRT names
  above, none of which returns heap memory, so an unknown free is genuine; this must be re-checked whenever
  that list grows (risk R5).
- PE import layout: the kernel32 block is four fixed slots (IAT 0x00-0x27, names 0x128-0x17b, `.xdata` at
  0x180, `src/cx_tape_codec.cx:706-722`) and has no room for four more. Turn kernel32 into a table group like
  `g_pe64_ucrt_*`, emit only referenced rows, and let `.rdata` grow past 0x600 as the arm64 `.xdata` path
  does. Non-check images keep their current import set and PE shape. The SysV -> ms_abi thunk handles four
  arguments (`src/cx_lower_x64.cx:2055-2087`), enough for `VirtualProtect`; its 16-entry table cap (`:2087`)
  becomes shared with kernel32 rows.

## 6. One allocator, per-OS primitives

The guard-page/canary allocator of `lane/claude/heap-guard` (S2-HEAP-GUARD in `spec/safety-model.md` there:
mapping `dp + P`, user base `ub = base + dp - na`, `PROT_NONE` guard page after the block, 16-byte front
canary and tail-slack canary, `heap-buffer-overflow`/`-underflow`, `detected=guard-page|canary`) is the
shared core. It is split into:

- Core fragment (one string, six targets): slot table, quarantine, canaries, report, the five allocator
  functions, and `__cxh_classify(addr)` -> report-and-exit or return.
- Primitive fragment, one per OS, chosen by a three-row table indexed by OS (as `TapeRuntime` already
  selects per-OS tables, `src/cx_main.cx:5571`), not by `#if`, and with no string patching:

| Primitive | Linux | Darwin | Windows |
|---|---|---|---|
| map RW / unmap | `__mmap` / `__munmap` | `.d.mmap` / `.d.munmap` (`MAP_ANON` 0x1000) | `VirtualAlloc` / `VirtualFree(MEM_RELEASE)` |
| protect none | `__mprotect(p, n, PROT_NONE)` | `.d.mprotect` | `VirtualProtect(PAGE_NOACCESS)` |
| report write | `write(2, ...)` | `.d.write` | UCRT `_write` |
| die | `_exit(120)` | `.d._exit` | `ExitProcess(120)` |
| install | `rt_sigaction` x2 | `sigaction` x2 | `AddVectoredExceptionHandler` |
| page size | probe (4/16/64 KiB) | probe (4 KiB x86_64, 16 KiB arm64) | 4 KiB from table |
| reservation unit | page | page | 64 KiB allocation granularity |

- Page size: keep the heap-guard probe (a misaligned `mprotect` fails with `EINVAL` on Linux and Darwin);
  `facts/target-envelope.tsv` already records 4096 / 16384 per target and is the check value. On Windows
  `VirtualProtect` rounds instead of failing, so the probe is meaningless; use 4096 and add an
  `alloc_granularity` column (65536) to the envelope table. Quarantine accounting on Windows counts
  `round_up(ml, 65536)` because that is the address space really held.
- The Linux arch split (`__cxh_init_x64` / `_a64`) is gone since M0: the stub is per arch in the lowerer, and
  the runtime source is arch-neutral.

## 7. Base-seal classification (freeze spec 3.2i / 3.2j)

| Piece | Kind | Note |
|---|---|---|
| C-ABI entry stub | standard part (platform calling convention, reverse direction) | 3.2i: "call-in is the reverse direction of the calling convention plus registration"; no new channel |
| `__cx_centry` builtin | new internal mechanism, F4i | not base surface; approved (ruling Q1), landed in M0 |
| `__sigaction`, `malloc_zone_from_ptr`, `__free`, `__realloc` rows in `fe_darwin_calls` | existing channel (libSystem binding list; becomes T2 rows when 3.2i T2 lands) | uses existing `FD_ALIAS`; landed in M1. `__sigaction` instead of `sigaction` keeps user `sigaction` refused (section 3.1) |
| kernel32 `VirtualAlloc`, `VirtualProtect`, `VirtualFree`, `AddVectoredExceptionHandler` | existing channel (PE import table) | layout work is F1i internal |
| `SIGBUS`, `SA_SIGINFO`, `SA_NODEFER` values, `alloc_granularity` column | fact rows (knowledge) | `SIGBUS`, `SA_SIGINFO`, `SA_NODEFER`: `scope=tape` rows of `facts/posix_abi.tsv` (section 4); `alloc_granularity`: M2 |
| Linux `rt_sigreturn` helper `__tape_linux_sigret` | compiler runtime, internal | same pattern as `__tape_linux_call`; landed in M0 |
| Run-time trampoline | removed in M0 | it was machine code generated at run time inside Tape output, which 3.2i T4 lists as "Tape: refused" |

## 8. Tests and gates

- Red first per target. Before a target lands, `cx run --check` of each heap red case on that target's
  native runner exits 2 (`--check is unsupported for target=...`); after, it exits 120 with the expected
  `cx-check: ERROR heap-*` line. The commit records the red run per case (observed rc 2 vs expected 120).
- Linux switch (M0) is behaviour-neutral, so its red test is new: section 3c of the heap gate runs a
  `--check` program that counts anonymous executable mappings in `/proc/self/maps` before and after its
  first `malloc`, requires the installed SIGSEGV handler (read back with `rt_sigaction`) to lie in a
  file-backed executable mapping of the image, and requires a restorer distinct from the handler (rc 1, 2
  and 4 name the three failures). Its control makes one page RX between the two snapshots and must return
  1. Red on d5aa8d2 (`TAPE_HEAP_SAFETY FAIL native_entry rc=1 expect=0`), green after M0
  (`TAPE_HEAP_NATIVE_ENTRY PASS no_exec_page=PASS handler_in_text=PASS restorer_not_handler=PASS
  control=1/1`, printed on its own line so the existing `TAPE_HEAP_SAFETY PASS` summary is unchanged).
  The mutant `heap-check-restorer-is-handler` is killed only by this section.
- Contract change, deliberate: the `refuse=3/3` rows become per target. On the target's own host, the row
  becomes detection (`red=N/N`, `valid`, `null_sigsegv` equivalent: Darwin re-raise, Windows 0xC0000005).
  On a Linux host, `run --check -b osx/*|win/*` must still refuse, but today a plain cross-target `run`
  exits 2 (osx) or 127 (win) without a message, so the gate asserts an explicit diagnostic instead of a bare
  rc. `build --check` stays refused. Each step gets a row in `facts/no-test-shrink-triage-v0.5.13x.tsv`
  (category "replaced by stricter", the refusal assertion replaced by a detection assertion).
- Native cells (existing): `macos-arm64` on self-hosted m4pro and `macos-x86_64` on `macos-15-intel`
  (`tools/ci-lane-matrix.cx:71-72`, `cx-behav-gate.yml` `mac-m4pro` job `:633`, entry
  `ci-behav-gate.cx unix-checks`, `:676`); `windows-x86_64` on `windows-latest` and `windows-arm64` on
  `windows-11-arm` (`tools/ci-lane-matrix.cx:63-64`, driver `tools/ci-behav-win.cx`); `windows-host.yml`
  `native` job on `windows-2025` (`:69-71`). The heap gate is added to `unix-checks` (M1) and to
  `ci-behav-win.cx` (M2). Wine results are not evidence.
- Windows register preservation: a heap-free AV under `--check` must still end with 0xC0000005 after the
  handler returns `CONTINUE_SEARCH`; a mutant that drops the rsi/rdi save is added to `check-mutation`, and
  if no test kills it, that is reported as a gap rather than hidden (R6).
- W^X: `wx-segments` stays green with the baseline only shrinking; the stub lives in the existing text
  segment, so no cell changes.

## 9. Milestones and acceptance

M0, v0.5.138 (Linux switch: frontend builtin, two lowerer stubs and the restorer helper, removal of the
run-time trampoline and of the arch string patch). Status: landed on the lane branch; lnx/x86_64 green
locally; lnx/arm64 stub checked by disassembly only, so the linux-arm64 native cell and Lane-Ir/Lane-APE
runs are still required; the size baseline (`ape`, `elf-*`, `slice-*`, zero-slack `mini-boot`) grows and
needs cc approval before landing.

```
export CX_CACHE_DIR=/tmp/cxb/cache-<lane> CX_PKGS=<cx-pkgs>
xargs -a src/selfhost-sources.txt -rx sh /tmp/cxb/cx-boot.com -b lnx/x86_64 -o /tmp/cxb/<lane>-g1
/tmp/cxb/<lane>-g1 -run tools/check-tape-heap-safety.cx -- /tmp/cxb/<lane>-g1 /tmp/cxb/<lane>-scr
  -> TAPE_HEAP_NATIVE_ENTRY PASS ... control=1/1
  -> TAPE_HEAP_SAFETY PASS ... refuse=3/3 (counts unchanged)
/tmp/cxb/<lane>-g1 -run tools/check-wx-segments.cx -- /tmp/cxb/<lane>-g1 /tmp/cxb/<lane>-scr  -> WX_SEGMENTS PASS
g2 and g3 byte-identical (cmp); linux-arm64 native cell runs the heap gate green
```

M1, v0.5.138 if ready in time, else v0.5.139 (Darwin, both archs): allowlist rows, routing bypass,
`malloc_zone_from_ptr` forward, Mach-O stubs with x28 reload, `--check` accepted for `osx/*`. Acceptance on
`macos-arm64` (m4pro) and `macos-x86_64`: `cx.com -run tools/check-tape-heap-safety.cx -- ./cx.com
"$RUNNER_TEMP/heap"` -> PASS with detection rows for the host target; plus `getcwd(NULL,0)` + `free` and
`realpath(p,NULL)` + `free` run clean under `--check` (negative control for the forward path: a stack
pointer passed to `free` still reports).

M1 status: all items implemented (v0.5.139 b78e364c, replayed from `lane/claude/check-darwin-138`; the `scope=tape` rows follow on `lane/claude/check-darwin-139`); only Linux-host evidence exists. Red on the
M0 head 990730e: `TAPE_HEAP_SAFETY FAIL target-or-build-refuse ... osx/arm64=2[cx: --check is unsupported
for target=osx/arm64 (supported: lnx/x86_64, lnx/arm64)]`. Green on a Linux x86_64 host (g2 == g3):

```
TAPE_HEAP_NATIVE_ENTRY PASS no_exec_page=PASS handler_in_text=PASS restorer_not_handler=PASS control=1/1
TAPE_HEAP_SYSTEM_FORWARD PASS host=lnx/x86_64 getcwd_free=PASS realpath_free=PASS realloc=PASS
TAPE_HEAP_OSX_CROSS PASS host=lnx/x86_64 built_refused=2/2
TAPE_HEAP_SAFETY PASS red=7/7 oob=9/9 null_sigsegv=PASS valid=6/6 valid_guard=PASS refuse=3/3 cache_iso=PASS
```

Cross-built `--check` Mach-O images (both archs, inspected with llvm-objdump on Linux): the stub is in
`__TEXT,__text` (r-x; `__DATA` rw-, no writable and executable segment), its GOT slot is rebased to the stub,
binds include `_sigaction`, `_malloc_zone_from_ptr`, `_free`, `_realloc` and no `_malloc`, and the arm64
stub's `adrp x28` resolves to the `__got` start, the same page as the entry's word-0 `adrp x3`. The new
mutant `heap-check-osx-a64-no-entry-stub` is killed only by the heap gate (`TAPE_HEAP_OSX_CROSS`). Pending:
the `macos-arm64` and `macos-x86_64` unix-checks cells (detection, SIGBUS vs SIGSEGV on guard pages (R3),
the libSystem forward, the x28 reload and the `cache_iso` realloc-in-place assumption under libSystem),
and Lane-Ir/Lane-APE runs. Size against the M0 head: `cx.com` 5198736 -> 5205616 B (+6880 B).

M2, v0.5.139 (Windows, both archs): kernel32 table group, primitives, VEH, Win64 and arm64 stubs with unwind
data, `ExitProcess(120)`, `--check` accepted for `win/*`. Two further items (ruling, recorded here and not
implemented yet):
- `.pdata` stays sorted by BeginAddress RVA when `__cxe.*` stubs are appended. `tools/pe-shape.cx` gains a
  strictly-ascending check that fails the build, with a red test that appends a stub out of order.
- `CXM-tape-crt-import-capacity` goes from 16 to 32 (`src/cx_lower_x64.cx:2139`,
  `src/cx_lower_a64.cx:800`). It stays a fixed limit with the same named refusal; tests at 32 (accepted)
  and 33 (refused) replace the current 17-import negative control in `tools/check-tape-lower-pe64.cx`.

Acceptance on `windows-x86_64` and `windows-arm64`: `cx-boot.exe -run tools/check-tape-heap-safety.cx --
cx.exe %RUNNER_TEMP%\heap` -> PASS; non-heap AV keeps 0xC0000005; G1e stack overflow keeps 0xC00000FD;
`pe-shape` unchanged for non-check images apart from the new ordering check.

## 10. Risks; closed questions

- Q1, closed (ruling): the internal builtin `__cx_centry`, not the `__cxh_sig` magic name. Implemented in M0
  (section 3.1). Correction to the ruling's premise: the `__cx_` prefix is not refused in user code today
  (`cxm_reserved` covers module exports with `cx_`, `_cx_`, `__u_`); M0 refuses the builtin name itself.
  Reserving the whole `__cx_` prefix in user code would be a separate change.
- Q2, closed (ruling): the Windows non-`--check` allocator fix is agy0's own v0.5.138 lane; it is a
  prerequisite for M2 testing, not part of this plan.
- Q3, closed (lane proposal, cc to confirm): the new `fe_darwin_calls` rows of M1 land as compiler-list rows
  and move with the rest when the 3.2i T2 table lands; M1 does not wait for T2.
- R1. A stub-entered function runs the main-thread stack-bound check (`__stk_guard`,
  `src/cx_tape_front.cx:6021-6022`). Faults on other threads would hit `__c_stack_fail`. `--check` excludes
  threads (S2 exclusions); on Windows the VEH runs on any thread, so the stub path must tolerate this or
  use the thread guard getter.
- R2. No alternate signal stack on Linux/Darwin: a fault caused by stack exhaustion cannot run the handler
  (same as today); the kernel's default action applies.
- R3. Darwin may deliver PROT_NONE faults as SIGBUS rather than SIGSEGV depending on arch and mapping; both
  are installed, and the gate's guard case runs on both Darwin cells.
- R4. Windows reserves 64 KiB per block: 8192 live slots reserve up to 512 MiB of address space, fine on
  64-bit but larger than Linux.
- R5. A future UCRT import that returns heap memory would turn into false `heap-unknown-free` reports;
  the import table change must update the forward rule.
- R6. Callee-saved preservation is only observable where the stub returns (Windows). On Linux/Darwin the
  checked handler never returns, so a register-save bug there is latent in the gate. M0 ran a returning
  SIGUSR1 handler through the x86_64 stub and restorer once by hand (three live locals kept); it is not a
  gate row because user code cannot spell `__cx_centry`. lnx/arm64 has disassembly evidence only.
- R7. Kernel32 relayout touches the Windows import table, which 3.2j asks to re-test on the 360 machine for
  every change; emitting rows only when referenced keeps non-check images unchanged.
- R8. Darwin `--check` (M1): a libSystem call that frees or reallocates a buffer the user allocated with the
  checked allocator would hand libSystem a pointer it does not own. None of the allowlisted calls takes
  ownership of a caller buffer today; a future allowlist row that does must route through the checked
  allocator or be refused under `--check`.
