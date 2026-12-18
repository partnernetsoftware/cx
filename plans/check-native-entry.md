# Native fault entry for `cx run --check` on six targets (`plans/check-native-entry.md`)

| Milestone | Scope | Target version | Status | Owner |
|---|---|---|---|---|
| M0 | This plan; Linux switch from the runtime trampoline to a lowerer-emitted entry stub | v0.5.138 | plan written; Linux switch planned | cc (direction), claude |
| M1 | `osx/x86_64` and `osx/arm64`: checked allocator, `sigaction`, entry stub | v0.5.139 | planned | team |
| M2 | `win/x86_64` and `win/arm64`: checked allocator, vectored handler, entry stub | v0.5.140 | planned | team |
| Side | Windows Tape allocator routes to the Linux mmap arena (agy0 report) | v0.5.138 | open | agy0 |

Ruling (cc, v0.5.138): on every OS, `cx run --check` enters its fault handler through a C-ABI entry stub that
the Tape lowerer emits into the image's text, targeting a named Tape function. This replaces the trampoline
that the checked runtime writes at run time. Reasons: keep W^X (no page is ever written and then made
executable), no `MAP_JIT` on Darwin, one path for six targets. Windows evidence comes only from native
Windows CI jobs, never from Wine. Reviewer: agy0.

## 1. Current state

- `--check` is accepted only for `lnx/x86_64` and `lnx/arm64`; every other target and `cx build --check`
  exit 2 (`src/cx_main.cx:5339-5347`).
- The checked allocator is a C source string fed back through the Tape frontend
  (`cx_checked_alloc_src`, `src/cx_tape_front.cx:4776-4920`). It uses only Linux-call rows: `__mmap`,
  `__mprotect`, `__munmap`, `__rt_sigaction` (`:4291-4294`), plus `write`, `kill`, `getpid`, `_exit`.
- Fault entry today: `__cxh_init_x64` / `__cxh_init_a64` (`:4830-4854`) mmap one RW page, write trampoline
  bytes, `mprotect` it to `PROT_READ|PROT_EXEC` (`:4840`, `:4852`) and register it with `rt_sigaction` for
  SIGSEGV (11) and SIGBUS (7). The arch variant is chosen by patching the string (`strstr` on
  `"__cxh_init_x64();"`, `:4950-4953`).
- What the trampoline does: x86_64 `mov rax,rdi; mov rcx,rsi; mov r9,__cxh_sf; mov r10,__cxh_sig; jmp r10`;
  arm64 `mov x19,x0; mov x20,x1; ldr x26,=__cxh_sf; ldr x16,=__cxh_sig; br x16`. It sets Tape `r0`/`r1`
  and the Tape frame register `r7` to a 4 KiB static (`__cxh_sf`, `:4829`), saves nothing, and jumps.
  This is sound only because `__cxh_sig` never returns (`_exit(120)` or re-raise, `:4817-4828`).
- Flags: x86_64 `0x44000004` = `SA_SIGINFO|SA_RESTORER|SA_NODEFER` with the restorer pointing at the
  trampoline itself (`:4841`); arm64 `0x40000004` = `SA_SIGINFO|SA_NODEFER`, no restorer (`:4853`).
  `si_addr` is read at `info + 16` (`:4819`).
- Darwin: `fe_posix_builtin` sends any name in `fe_darwin_calls` (`:4367-4398`) straight to `.d.<name>`
  (`:4579-4582`), including `malloc calloc realloc free strdup` (`:4380-4381`), and `fe_emit_posix` drops
  `FPX_ALLOC` on Darwin (`:4929`). The allowlist has `mmap/mprotect/munmap` and their `__` aliases
  (`:4395-4396`) but no `sigaction` and no `malloc_zone_from_ptr`.
- Windows: the `win_rt` runtime is built with `memset(0)` and has no `heap_check` (`src/cx_main.cx:5594-5599`).
  Any Windows Tape program that calls `malloc` or `getenv` is rejected today (reproduced on 5ce8dc2, both
  `win/x86_64` and `win/arm64`: `cx: CXM-unimplemented-builtin: __mmap`). Cause: `FPX_ALLOC` is pulled in
  (`:4307`, `:4595-4596`), `fe_emit_posix` has a Darwin arm but no Windows arm, so the non-check branch emits
  the Linux mmap arena (`:4955-4964`), whose `__mmap` the PE path refuses (`:4611-4618`). The PE writer's
  comment that Tape `malloc` goes to UCRT (`src/cx_tape_codec.cx:411-412`) does not match the frontend.
- Gate: `tools/check-tape-heap-safety.cx` (`facts/prepush-gates.tsv:138`, Linux CI only) asserts rc 2 for
  `run --check -b win/x86_64`, `-b osx/arm64` and `build --check` (`:113-121`, `refuse=3/3`).
- W^X: `tools/check-wx-segments.cx` checks static image segments for six targets x two backends. It cannot
  see the run-time `mprotect(...,5)` above, and `build --check` is refused, so no gate covers it.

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

The checked runtime writes `__cx_centry(__cxh_sig)`. The frontend lowers it to `.lea rN __cxe.<label>`,
where `<label>` is the function's Tape label (`fe_fn_label`, `src/cx_tape_front.cx:1327-1333`). The
lowerer sees a reference to an undefined `__cxe.` label and emits one stub per distinct target, after the
body. No new Tape record kind or opcode is needed (`facts/tape-records.tsv` unchanged).

`__cx_centry` is a compiler-runtime builtin (F4i, internal, `__cx_` prefix reserved): user code spelling it
is refused with the reserved-name diagnostic. It is not base surface and no user callback is enabled by it.
User callbacks into native code (`qsort` from libSystem, user `sigaction`) remain refused at `:4449`; their
general form is the reverse direction of the platform calling convention (freeze spec 3.2i) and is out of
scope. Fallback if cc rejects a builtin: the lowerer emits the stub for the single reserved label
`__cxh_sig` (name magic, no frontend change). Either way: needs cc agreement (section 7).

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
| Registration | `rt_sigaction` syscall row (exists) | libSystem `sigaction` (new allowlist row) | kernel32 `AddVectoredExceptionHandler(1, stub)` (new import row) |
| Record | kernel `struct sigaction`, 32 bytes: handler, flags, restorer, mask | user `struct sigaction`, 16 bytes: handler (8), `sa_mask` (u32), `sa_flags` (i32) | none |
| Flags | x86_64 `SA_SIGINFO|SA_RESTORER|SA_NODEFER`; arm64 `SA_SIGINFO|SA_NODEFER` | `SA_SIGINFO` = 0x40, `SA_NODEFER` = 0x10 | first handler (`1`) |
| Signals / codes | SIGSEGV 11, SIGBUS 7 | SIGSEGV 11, SIGBUS 10 | `ExceptionCode == 0xC0000005` only |
| Fault address | `siginfo + 16` | `siginfo + 24` (after six 32-bit fields) | `EXCEPTION_POINTERS->ExceptionRecord` (+0), `ExceptionInformation[1]` at +0x28 |
| Heap fault | report, `_exit(120)` | report, `_exit` via `.d._exit` (`src/cx_tape_front.cx:3245`) | report via `_write(2)`, `ExitProcess(120)` |
| Other fault | `SIG_DFL`, `kill(getpid(), sig)` (unchanged) | `sigaction(sig, SIG_DFL)`, `kill(getpid(), sig)` | return `EXCEPTION_CONTINUE_SEARCH` (0) |

- Linux x86_64 restorer: with a real stub the restorer must not point back at the handler. The lowerer emits
  a two-instruction `rt_sigreturn` helper (`mov eax,15; syscall`) on reference, like `__tape_linux_call`.
  The handler still never returns on Linux; the helper makes a future return path correct.
- Windows is the one OS where the stub returns into the OS (non-heap faults), so callee-saved preservation
  is exercised there. Filtering on 0xC0000005 leaves stack overflow (0xC00000FD, G1e in
  `plans/win-pe-unwind.md`) and breakpoints untouched; the entry already sets `SetThreadStackGuarantee`
  (`src/cx_lower_x64.cx:2089`), which gives the handler stack after a guard hit.
- Constants come from `facts/posix_abi.tsv` (`SIGSEGV` row `:102`, `MAP_PRIVATE`/`MAP_ANON` `:126-127`
  already differ per OS). New rows: `SIGBUS` (7, 7, 10, 10, -), `SA_SIGINFO` (4, 4, 0x40, 0x40, -),
  `SA_NODEFER` (0x40000000, 0x40000000, 0x10, 0x10, -). The checked source uses names, resolved per
  target by `cx_tape_abi_const` / `cx_tape_darwin_const` / `cx_tape_win_const` (`src/cx_main.cx:78-106`);
  the literals `34`, `11`, `7` in the current string go.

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
- Windows, without `--check` (agy0 bug, independent): give `fe_emit_posix` a Windows arm that routes the
  heap group to UCRT `malloc calloc realloc free` (already imported, `src/cx_tape_codec.cx:419-433`) and
  builds `strdup` on them, so the heap is one group with one owner (freeze spec 3.2j rule 1).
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
- The Linux arch split (`__cxh_init_x64` / `_a64`) disappears: the stub is per arch in the lowerer, and the
  runtime source is arch-neutral.

## 7. Base-seal classification (freeze spec 3.2i / 3.2j)

| Piece | Kind | Note |
|---|---|---|
| C-ABI entry stub | standard part (platform calling convention, reverse direction) | 3.2i: "call-in is the reverse direction of the calling convention plus registration"; no new channel |
| `__cx_centry` builtin (or reserved `__cxh_sig` label) | new internal mechanism, F4i | not base surface; **needs cc agreement** |
| `sigaction`, `malloc_zone_from_ptr`, `__free`, `__realloc` rows in `fe_darwin_calls` | existing channel (libSystem binding list; becomes T2 rows when 3.2i T2 lands) | uses existing `FD_ALIAS` |
| kernel32 `VirtualAlloc`, `VirtualProtect`, `VirtualFree`, `AddVectoredExceptionHandler` | existing channel (PE import table) | layout work is F1i internal |
| `SIGBUS`, `SA_SIGINFO`, `SA_NODEFER` rows, `alloc_granularity` column | fact rows (knowledge) | existing tables |
| Linux `rt_sigreturn` helper | compiler runtime, internal | same pattern as `__tape_linux_call` |
| Run-time trampoline | removed | it was machine code generated at run time inside Tape output, which 3.2i T4 lists as "Tape: refused" |

## 8. Tests and gates

- Red first per target. Before a target lands, `cx run --check` of each heap red case on that target's
  native runner exits 2 (`--check is unsupported for target=...`); after, it exits 120 with the expected
  `cx-check: ERROR heap-*` line. The commit records the red run per case (observed rc 2 vs expected 120).
- Linux switch (M0) is behaviour-neutral, so its red test is new: the heap gate asserts that the checked
  runtime source contains no executable protection (no `PROT_EXEC` bit, no `PAGE_EXECUTE*`), with a
  negative control that re-inserts the old `__mprotect(c, 4096, 5)` line. Red on 5ce8dc2 (`:4840`), green
  after M0.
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

M0, v0.5.138 (this plan; Linux switch if it stays small: frontend builtin, two lowerer stubs, removal of
`:4829-4857` and `:4950-4953`):

```
export CX_CACHE_DIR=/tmp/cxb/cache-<lane> CX_PKGS=<cx-pkgs>
xargs -a src/selfhost-sources.txt -rx sh /tmp/cxb/cx-boot.com -b lnx/x86_64 -o /tmp/cxb/<lane>-g1
/tmp/cxb/<lane>-g1 -run tools/check-tape-heap-safety.cx -- /tmp/cxb/<lane>-g1 /tmp/cxb/<lane>-scr
  -> TAPE_HEAP_SAFETY PASS ... refuse=3/3 (counts unchanged, plus the no-exec assertion)
/tmp/cxb/<lane>-g1 -run tools/check-wx-segments.cx -- /tmp/cxb/<lane>-g1 /tmp/cxb/<lane>-scr  -> WX_SEGMENTS PASS
g2 and g3 byte-identical (cmp); linux-arm64 native cell runs the heap gate green
```

M1, v0.5.139 (Darwin, both archs): allowlist rows, routing bypass, `malloc_zone_from_ptr` forward, Mach-O
stubs with x28 reload, `--check` accepted for `osx/*`. Acceptance on `macos-arm64` (m4pro) and
`macos-x86_64`: `cx.com -run tools/check-tape-heap-safety.cx -- ./cx.com "$RUNNER_TEMP/heap"` -> PASS with
detection rows for the host target; plus `getcwd(NULL,0)` + `free` and `realpath(p,NULL)` + `free` run clean
under `--check` (negative control for the forward path: a stack pointer passed to `free` still reports).

M2, v0.5.140 (Windows, both archs): kernel32 table group, primitives, VEH, Win64 and arm64 stubs with unwind
data, `ExitProcess(120)`, `--check` accepted for `win/*`. Acceptance on `windows-x86_64` and
`windows-arm64`: `cx-boot.exe -run tools/check-tape-heap-safety.cx -- cx.exe %RUNNER_TEMP%\heap` -> PASS;
non-heap AV keeps 0xC0000005; G1e stack overflow keeps 0xC00000FD; `pe-shape` unchanged for non-check images.

## 10. Risks and open questions for cc

- Q1. `__cx_centry` builtin (recommended) or the reserved-label fallback? Both are internal; the builtin is
  general enough to serve a later thread entry or `atexit` bridge without another special case.
- Q2. Should the Windows non-check allocator fix (agy0) land in v0.5.138 independently? Today every Windows
  Tape program that touches the heap is rejected, so it blocks M2 testing either way.
- Q3. Do new `fe_darwin_calls` rows wait for the T2 table (3.2i, v0.5.138), or land as compiler-list rows and
  move with the rest?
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
  handler never returns, so a register-save bug there is latent until a returning use appears.
- R7. Kernel32 relayout touches the Windows import table, which 3.2j asks to re-test on the 360 machine for
  every change; emitting rows only when referenced keeps non-check images unchanged.
