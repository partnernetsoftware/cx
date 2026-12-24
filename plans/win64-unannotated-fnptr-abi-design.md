# Win64 Function-Pointer ABI: Unannotated Pointers and MS-to-CX Entry Thunks

Status: approved for v0.5.140; implementation in progress (Tape T1-T3, then the legacy alignment).
Evidence base: ab06f845, run 50441071515 job 155637274357, `facts/o1-host-observed.tsv` row
`win/x86_64 OBSERVED_RED v0.5.140`.

## 0. Observed state (ab06f845)

| Item | Observation | Source |
|---|---|---|
| CX-internal convention on `win/x86_64` (default backend) | SysV-shaped: integer args in `rdi,rsi,rdx,rcx,r8,r9`, FP in `xmm0..`, `r10`/`eax` hints, no 32-byte home area | disassembly of `tests/o1-abi-host-caller.c` built with `-b win/x86_64` |
| Direct calls to imports | Go through a per-import SysV-to-MS stub (aligns `rsp`, 32-byte home area, `rdi..r9` to `rcx..r9`) | same PE, import stubs |
| Calls through unmarked pointers | Use the internal convention even when the target is host code | `call r11` sites in `main` |
| Marked pointers (`WINAPI`, `__attribute__((ms_abi))`, `FARPROC`) | MS convention, integer/pointer prototypes only; FP parameters refused (`x64_ms_check`) | `src/cx_codegen_x86_64.cx` around 3775 and 4917 |
| `void *` to unmarked pointer cast | No diagnostic: the GetProcAddress idiom silently gets the wrong ABI | `x64_fn_assign` |
| Address of a CX function | Raw SysV body address; host code calling it reads garbage (`rcx` instead of `rdi`) | O-1 host-bidirectional 0xC0000005 |
| Tape `win/x86_64` | Since T1-T3: an `extern` function with a prototype of at most four integer or pointer parameters becomes a kernel32.dll import; function-pointer values are MS x64 entry thunks and pointer calls use the MS x64 convention | cross builds and `tools/check-tape-lower-pe64.cx` |
| Linux/macOS | Internal convention equals SysV, so no boundary problem | O-1 `--linux-base` 24/24/24 |

`plans/indirect-call-abi.md` section 2.0 (Path A) requires the platform ABI for every function
pointer. On `win/x86_64` the default backend does not meet that requirement. This plan closes the
Win64 part only.

## 1. Calling convention for unannotated function pointers

Rule W1 (pointer ABI = platform ABI). On `win/x86_64`, every function-pointer value is an MS x64
entry point, and every call through a function pointer uses the MS x64 convention, whether or not
the pointer is annotated. `WINAPI`, `__stdcall`, `__cdecl` and `ms_abi` keep parsing but no
longer change the x64 pointer ABI. They become accepted no-ops, as they are in MSVC and
clang-cl for x64.

Rule W2 (direct calls unchanged). A direct call from CX code to CX code keeps the internal
convention. Hot paths, frozen-backend register allocation and code size of non-escaping code are
unaffected.

MS x64 marshaling for pointer calls, from the `win/x86_64` row of `src/cx_abi_call.cx`:
- Positional slots: slot i < 4 uses `rcx,rdx,r8,r9` for integers and pointers, `xmm0..xmm3` for
  `float`/`double`. Later slots go to `[rsp+32+8*(i-4)]` at the call.
- The caller always reserves 32 bytes of home space, and `rsp` is 16-byte aligned at `call`.
- Variadic: anonymous `double` is mirrored in both `xmmN` and the matching GPR, `float` is
  promoted, and `al` is not set.
- Aggregates of 1, 2, 4 or 8 bytes are passed by value in the slot. Others are passed by
  reference to a caller-owned copy.
- Returns: `rax` or `xmm0`. A hidden return buffer is passed in `rcx`, and the callee returns it
  in `rax`.
- Volatile registers: `rax,rcx,rdx,r8-r11,xmm0-5`. Everything else is preserved by the callee,
  including `rdi,rsi,xmm6-15`.

Compatibility boundary:

| Use | Result under W1 |
|---|---|
| `(T)GetProcAddress(...)`, `(T)dlsym(...)`-style casts from `void *`/`FARPROC` | Correct: the pointer is a host MS entry and is called with MS |
| CX function passed to a host DLL, CRT (`qsort`, `bsearch`, `atexit`, `_beginthreadex`) or Win32 (`CreateThread`, `EnumWindows`) | Correct: the value is the function's MS entry thunk (section 2) |
| CX-to-CX call through a pointer | Correct: MS call into the thunk, then a direct internal call. Cost is one thunk hop per indirect call, Win64 only |
| Pointer equality, `&f == &f` across units, host round trips (pointer handed to a DLL and returned) | Preserved: exactly one MS entry per function definition |
| Mixing an annotated and an unannotated pointer of the same prototype | Same ABI on x64, so no diagnostic. The `FARPROC` warning in `x64_fn_assign` goes away; the "cast FARPROC to a concrete prototype" refusal stays, because it is about the prototype, not the ABI |
| `lnx/*`, `osx/*` | Unchanged. Their internal convention already equals the platform ABI |
| `win/arm64` | Not covered by this plan. Known issue K-W64A1 (section 3.2): host interop through pointers there is unverified and is not claimed |

Rejected alternatives:
- (B) Refuse `void *`-to-unmarked casts. Owner ruled against it: it rejects valid C99 and breaks
  the GetProcAddress idiom.
- (C) Switch the whole `win/x86_64` internal convention to MS. This is the cleanest end state,
  but it touches every call, prologue and register-allocation path in the frozen backend, which
  exceeds a scoped `Legacy-Exempt`. It stays open as a later Tape-only step.

## 2. MS-to-CX entry thunk for CX functions

Each CX function definition whose address escapes gets one entry thunk symbol `f$ms` in the same
unit. Escape means an address-of, a decay outside a direct call, or a reference from a static
initializer. Every escaping use (rvalue, relocation in `.data`, export) resolves to `f$ms`, never
to the body. Escape analysis is per unit. A function referenced by address from another unit is
an `extern` reference to `f$ms`, so the defining unit must emit the thunk for every non-`static`
function that is address-taken anywhere. The simple rule is: emit `f$ms` for every external
function, and for every `static` function only if it is address-taken. Code-size impact is
measured (section 4).

Thunk body. It is generated from the function's `CxCallSig` by one shared generator in
`src/cx_abi_call.cx`, consumed by both backends:
1. Save the registers that MS requires the callee to preserve and the internal convention may
   clobber: `rdi`, `rsi` and `xmm6-15`. That is 2 GPR pushes plus 160 bytes, so the frame is
   16-byte aligned.
2. Map MS positional slots to the internal sequence: integer slot k goes to the next internal
   GPR, FP slot k to the next internal `xmm`. Stack arguments are read from
   `[entry_rsp+8+32+8*(i-4)]`, and arguments that overflow the internal register sets are copied
   into an outgoing area sized from the signature (the cap comes from `src/cx_limits.cx`, with
   2x headroom and a refusal path).
3. By-reference aggregates: MS passes a pointer, while the internal convention takes the value,
   so the thunk copies it into its own frame.
4. Hidden return buffer: the `rcx` buffer becomes the internal buffer register, and the buffer
   pointer is returned in `rax`.
5. Variadic CX functions: spill `rcx..r9` to the caller's home area, which then holds a
   contiguous `char *va_list` image as in `indirect-call-abi.md` section 2.3. The body is entered
   through its MS variadic prologue. If Wave 3 has not landed for a given variadic shape, the
   address-of is refused (`CXM-win64-variadic-fnptr`) rather than mis-marshaled.
6. `call body`, then restore and `ret`. `rax` and `xmm0` pass through unchanged.

Lifetime and placement. Thunks are static code in `.text` with image lifetime. C function
pointers carry no environment, so there are no runtime trampolines, no W^X pages and nothing to
free. DLL unload unmaps body and thunk together. Each thunk gets `.pdata`/`.xdata` unwind
entries (see `plans/win-pe-unwind.md`) so SEH unwinding and `longjmp` across a host callback
frame work, and so stack walks through `qsort` callbacks stay valid.

Exports. When CX builds a DLL, its export table points at `f$ms`.

## 3. Division of work: Tape and the legacy backend

Tape (`src/cx_lower_x64.cx`, `tape_lower_x64_pe64`) is the reference implementation:
- T1 (landed): host imports. For a call to an external function with no definition and a prototype
  of at most four integer or pointer parameters, the front end names the target `__cxw4.<name>`.
  `tape_lower_x64_pe64` binds it to a later definition if one exists, else to a kernel32.dll import
  in an extra descriptor at `.rdata + 0x800`. It calls through a thunk passing Tape r0, r1 and stack
  slots 2 and 3 as `rcx, rdx, r8, r9` with home space. At most 64 distinct imports per program
  (refused beyond). Other undefined call targets are refused by name. Programs without host imports
  are byte-identical to before. win/arm64 refuses host imports (K-W64A1).
- T2 (landed): a call through a pointer names `__cxms.<shape>`; the shape (`n<count>.d<double
  mask>.f<float mask>.r<0|1 double|2 float>.v<variadic>`) comes from the pointer type and the
  arguments as passed. The lowerer emits one stub per shape: positional `rcx, rdx, r8, r9` or
  `xmm0-xmm3`, later arguments on the stack above 32 bytes of home space, floating values mirrored into
  the integer registers for variadic or unprototyped calls, and a floating result moved back from
  `xmm0`.
- T3 (landed): the value of a function (`&f`, decay, static initializers and the stdio builtins
  `fprintf`, `getc`, `fgetc`, `getchar`) is `__cxmse.<shape>.<label>`. The lowerer emits one thunk
  per function: it saves `rbx, rsi, rdi, r12-r15, xmm6-xmm15`, builds the Tape argument block and
  returns floating results in `xmm0`; a variadic entry spills `rcx..r9` and copies 32 slots.
  Record results follow the MS rules: 1, 2, 4 or 8 bytes in `rax`, any other size through the hidden
  pointer (`rcx` in, `rax` out); shape result codes 3-7. A record argument of 1, 2, 4 or 8 bytes is loaded into
  its slot at the call; the entry's shape sets its bit in both masks, and the entry stores the slot in its home
  (or finds it on the caller's stack) and passes the body that address. Any other size is passed as the address
  of a 16-byte aligned copy. A record among the anonymous arguments of a variadic pointer call is refused
  (`CXM-win64-fnptr`). Functions with `long double` keep the Tape convention on both sides and are not reachable from host code. Taking the address of a function without a
  prototype, or an entry name over 63 bytes, is refused. Each stub and thunk has its own .pdata entry and UNWIND_INFO, emitted
  from the prologue it describes: a stub uses rbp as frame register (it realigns rsp); a thunk lists its
  pushes, both allocations and the xmm6-xmm15 saves.

Legacy backend (`src/cx_codegen_x86_64.cx`, frozen). This is a minimal matching change under one
row in `facts/legacy-exempt.tsv`:

| id | plans_path | allowed_paths | approver | expires_version | tape_alignment | max_changed_lines |
|---|---|---|---|---|---|---|
| W64-fnptr-ms-abi | plans/win64-unannotated-fnptr-abi-design.md | src/cx_codegen_x86_64.cx | cc | v0.5.141 | match Tape win/x86_64 MS-ABI function-pointer calls and f$ms entry thunks | 300/220 |

Landed (all limited to `os_kind == 2`; 132 added and 9 deleted lines of the frozen file). The machine code
comes from two generators in `src/cx_pe64.cx`: `cx_pe64_ms_bridge` (one per program, `__cx_ms_bridge`)
and `cx_pe64_ms_entry` (one `__cxmse.<name>` per function whose address is taken). The backend passes
arguments by position in `rdi..r9` and on the stack with the slot count in `r10d`, so:
- `x64_call_indirect` calls `__cx_ms_bridge`, which moves positions 0-3 to `rcx, rdx, r8, r9` and the
  same bits to `xmm0-xmm3`, and places later positions above 32 bytes of home space. A float argument
  of a pointer call is narrowed to binary32 at the call site. Pointer calls through typedef names take
  the prototyped path so that their float parameters are known.
- Every address use of a function (lea, data fixup, static initializer) is bound to its entry thunk,
  which saves `rsi, rdi, xmm6-xmm15`, widens float parameters, passes positions 0-5 in `rdi..r9` and
  the rest on the stack, and sets `r10d` (24 slots for a variadic function).
- Internal fast path (v0.5.140, measured 2.62x on the native runner without it). Each entry is preceded
  by an 8-byte header, the magic `CXMS` and the offset of the body from the entry; the bridges and entries
  form one range `[__cxms.lo, __cxms.hi)`. A pointer call with no `float` parameter and no record result
  first checks the target against that range (rip-relative), only then reads the magic at `[rax-8]`, and
  on a match calls `rax + [rax-4]`, the legacy body, exactly as a legacy pointer call did before the
  bridge; otherwise it calls the bridge. Pointer values (identity, relocations, MS callers) and unwind
  information are unchanged. `tools/check-win64-fnptr-bytes.cx` pins the sequence and the body's double
  result in `xmm0`; mutants: legacy-win64-fast-no-range-check, -float-param, -no-magic, -record-result.
- Record results follow MS x64 on both sides (v0.5.142, `Legacy-Exempt: W64-fnptr-sret`). A record of
  1, 2, 4 or 8 bytes comes back in `rax`; any other size travels through the hidden pointer in `rcx`, with
  position p in MS slot p + 1. The caller passes the bridge the CX result ring in `r11`
  (`__cx_ms_bridge<N>r`; `<N>v` for a record in `rax`) or, past 1024 bytes, a per-call-site buffer
  (`<N>b`), so the result has the lifetime of a CX record result. The entry of a record-returning
  function copies the record its body returns to the hidden pointer and returns that pointer, or loads
  the small record into `rax`. `tests/oracle/pC_fnptr_sret_host_cast.c` runs on both backends. The `FARPROC`
  warning and the `x64_ms_check` FP restriction are unchanged.
- Record arguments follow the same rules as on Tape. A call with a record in a slot always takes the bridge,
  because the legacy body expects the record's address; the entry (`cx_pe64_ms_entry`, the parameter's bit set in
  both masks) gives it the address of the home or stack slot. A 1, 2, 4 or 8 byte record among variable
  arguments is the slot's value in every call, direct or through a pointer, and `va_arg` yields the slot's address;
  other sizes are passed as the address of a copy. `tests/win64-record-va.c` checks calls between CX functions, to
  a DLL and back, on the default backend; Tape still refuses such a pointer call (`CXM-win64-fnptr`). A cast to a pointer type accepts any
  prototype and a floating or record result; the call checks each argument. `tests/win64-record-abi.c` runs both
  backends and the MSVC reference against `win64rec.dll` (`tests/win64-record-abi-host.c`) in Windows Behavioural:
  ten sizes from 1 to 24 bytes as first, stack and callback argument, result and callback result.

Out of scope: direct-call convention, register allocation, other targets.

Line cap. All commits that carry `Legacy-Exempt: W64-fnptr-ms-abi`, taken together, may change at
most 300 lines of `src/cx_codegen_x86_64.cx` (added plus deleted lines from `git diff --numstat`
against the v0.5.140 branch point), with at most 220 added lines. Budget estimate:

| Part | Added (estimate) |
|---|---|
| Pointer-call marshaling through the shared table | ~110 |
| Escaping references resolving to `f$ms`, and `f$ms` emission calls | ~50 |
| Removing the `x64_ms_check` FP restriction and the `FARPROC` warning | ~0 added, ~30 deleted |
| Provably-internal direct-convention fast path (section 4, item 5) | ~40 |

That totals about 200 added and 30 deleted, leaving 1.4x headroom on the changed-line total.
Enforcement is mechanical. The `max_changed_lines` column of `facts/legacy-exempt.tsv` is `-` (no
cap), `N` or `N/M` (N changed, M of them added); this row has `300/220`. `tools/check-legacy-freeze.cx`
sums the git numstat of the allowed frozen paths over all commits carrying the id in the checked range
and refuses once either total exceeds its cap. Its self-test commits a fixture history that reaches
exactly 300 changed lines (accepted) and then 301 (refused). Work that does not fit means more logic must move into
`src/cx_abi_call.cx`. It is never a reason to raise the cap without an owner decision.

The expiry, one version after landing, bounds any follow-up fixes. The bulk of the logic lives in
non-frozen `src/cx_abi_call.cx`, so the frozen diff stays small.

Order: shared table and thunk generator, then Tape T1-T3, then legacy. Every step is gated by the
matrix in section 4, and the two backends must agree byte for byte.

### 3.2 `win/arm64`: Known issue K-W64A1 (out of scope, explicit)

Windows ARM64 differs from AAPCS64 for variadic functions:
- every argument of a variadic function, named or anonymous and including FP, goes in `x0..x7`
  and then on the stack;
- `d0..d7` are not used;
- there is no caller home area.

The default backend already has a Windows variadic path (`src/cx_codegen_arm64.cx`, "Windows
routes even named FP arguments of variadic functions through x"). However, no native `win/arm64`
O-1 runner exists, so pointer calls into host DLLs and host callbacks into CX are unproven there,
on both backends.

Decision: this plan makes no `win/arm64` claim and changes no `win/arm64` code. Known issue
K-W64A1 is recorded in `plans/o1-abi-matrix.md`:

> win/arm64 host interop through function pointers (fixed and variadic) is not covered by O-1;
> binaries may be built but carry no interop receipt.

It is closed only by a native `win/arm64` O-1 receipt with the same fixtures as section 4. The
row has expiry v0.5.142 and needs an owner decision to extend. Shapes that are known to diverge
are refused explicitly instead of being left unspecified: a variadic CX function taken by address
for `win/arm64` is refused with `CXM-win64-variadic-fnptr target=win/arm64`, the same code as the
x64 variadic gap. Fixed-argument pointers are not refused, because their AAPCS64-for-Windows
mapping equals the internal one.

## 4. Acceptance: turning `win/x86_64` OBSERVED_RED into host_default=1/1, host_tape=1/1

O-1 (`tools/check-abi-call-matrix.cx`) additions, Win64 rows plus host fixtures in
`tests/o1-abi-host-library.c`:
- `host-bidirectional` as today: 7 mixed int/float/double arguments in both directions.
- Host to CX callback with more than 4 arguments, stack slots and a hidden return buffer.
- CX to host variadic call through a `GetProcAddress` pointer (`msvcrt!_snprintf` with mixed
  `double`/`int`).
- CRT `qsort` with a CX comparator.
- Pointer identity: `&f` taken in two units, and in the host round trip, all compare equal.
- Callee-saved check: a host-side assembly helper seeds `rdi`, `rsi`, `rbx` and `xmm6-15`, calls
  the CX callback, and verifies them afterwards. The host compiler on the Windows runner is
  selected by `target_ref_select`; the helper needs GNU-style inline assembly, and if MSVC is the
  reference it comes from a separate `.S` built by the reference toolchain.
- Unwind: a host `__try` around a CX callback that faults; the handler must run.

Mutation controls. Compiler mutations are applied to the shared generator and to each backend,
and each must be killed by the strict matrix, with receipts recorded as for f71cd7ad:
- drop the 32-byte home area;
- swap the `rcx`/`rdi` mapping;
- skip the `xmm6` save;
- skip the `rsi` save;
- leave the variadic FP mirror unset;
- return a stale `rax` for the hidden return buffer.

Landed so far:
- O-1 `host-bidirectional` also covers a variadic host function through a pointer (`va`), the host CRT
  `qsort` with a CX comparator (`qs`) and a CX pointer handed to the host and back (`id`); the expected
  line is `out=1 in=1 va=1 qs=1 id=1 fr=1` (fr: double and float host results through a global array element, a sum of two, `(*p)()` and a cast of `void *`).
- `tools/check-win64-fnptr-bytes.cx` cross-builds a fixture for both backends and requires the home space,
  the first-slot mapping, the variadic mirror, the hidden record pointer both ways, and the `rsi`/`xmm6`
  saves. `tools/check-mutation.cx` holds seven mutants it kills: drop-home, swap-rcx-rdi,
  thunk-drop-xmm6-save, thunk-drop-rsi-save, drop-vararg-mirror, thunk-stale-sret-rax and
  sret-buffer-dropped; four more cover the legacy record result: legacy-win64-sret-no-shift,
  -no-spill, -copy-to-rax and -stale-rax.
- `bench/win-fnptr.c` and `tools/check-win-fnptr-bench.cx` hold the indirect-call bound (v0.5.142, cc ruling
  B'; verdict replaced in v0.5.151). Windows Behavioural builds the bench with the candidate and the parent at
  eight layouts (`-DPAD=0..7`), runs five same-layout pairs per layout in alternating order and keeps the
  minimum of each of the four loop times over the rounds of a layout (a shared-VM neighbour only adds time).
  The direct and the pointer loop are judged separately, each by two numbers: the candidate's sum over the
  layouts against the parent's, and the candidate's slowest layout against its fastest. The limits are rows
  of `facts/win-fnptr-bench.tsv`, one per CPU family and model and tied to the parent revision: v0.5.150's
  highest measured ratio times 1.05, and 1.10 for the spread. The runs they come from are in
  `facts/win-fnptr-bench-runs.tsv`, and the self-test recomputes every limit from them. The limits stop
  further slowdown only: on Intel Family 6 Models 173 and 207 the loops take about 1.8 and 1.9 times the
  parent's time, which is still to be repaired.
  The spread also turns red when a single layout becomes more than 10% faster than the others: look at the
  layouts before calling it a slowdown. Half of the layouts 8% slower stay within the 5% margin of the sum.
- Why the median increment ((cand pointer - cand direct) - (parent pointer - parent direct), limit 500 ps) was
  replaced: on AMD Family 25 Model 17 it failed v0.5.150 (990.1 and 992.1 ps), whose loops are both faster than
  v0.5.149's, because the direct loop had gained more; and it passed v0.5.149 at -739.9 ps with the direct loop
  1.73 times the parent's. A direct loop that becomes faster alone now passes, on purpose. The increment is
  still printed, marked `unjudged`. 500.5 ps more per pointer call is still red on every registered CPU.
- A CPU without a row is `UNREGISTERED`: the numbers are printed and go to the job summary, nothing is judged
  and the step exits 0. It does not block a merge; a release signoff records the timing as not tested. To
  register a CPU, add its runs and the limits they give, checked by an independent reviewer against the logs.
- `--replay LOG` recomputes the timing verdict of the last logged sweep only (no binary comparison, no
  receipt). A build or run failure, a malformed table or a limit for another parent fails at once. A red sweep
  has two references: the eight parent executables, and the rows of `facts/win-fnptr-bench-receipts.tsv`, each
  a live `WIN_FNPTR_BENCH PASS` line (head, run, parent revision, CPU) with its eight PE SHA-256s; a row counts
  only against the same parent revision and CPU model. If the candidate's eight executables match neither, it
  fails without a retry. If they match either, byte for byte, the sweep is `ENVIRONMENT` and runs once more in
  the same job; green then passes. Red again exits 0 only with a matching receipt, and 2 without one. The table
  is empty: v0.5.149's receipt passed the old verdict only. The gate is the last Windows measurement, a step of
  its own (`win_fnptr_bench`), so a red timing hides no other result. A `WIN_FNPTR_BENCH_ENVIRONMENT` line (CPU,
  both sweeps, both comparisons, reference, final verdict, exit) goes to `win-fnptr-environment.txt`, which the
  Windows fail-late step prints and adds to the job summary; the lane receipt quotes it. Three lanes in a row
  reporting `ENVIRONMENT` on the same CPU model open a calibration item.
  The relative 1.05x ratchet is retired: on a
  3-4 cycle loop a single layout moves the ratio of one build from 945 to 1467 (3c56049d, AMD Family 23
  Model 1), while the paired increment of the 760fbcc2 fast path measured 249-266 ps. The
  legacy bridge is generated per slot count and its entry saves only `xmm6` and `xmm7`, the nonvolatile
  registers legacy code writes.
- Native-only cases run in Windows Behavioural with the MSVC reference toolchain (fail-late outcome
  `win64_native_edge`): `tests/win64-native-edge.c` on both backends against `win64edge.dll`
  (`tests/win64-native-edge.asm`, `tests/win64-native-edge-host.c`). An assembly callee overwrites its home
  slots and checks alignment, an assembly caller seeds rbx, rbp, rsi, rdi, r12-r15 and both lanes of
  xmm6-xmm15 around CX callbacks, a host `__try` catches an exception raised below one CX callback and
  below three nested CX frames, and RtlCaptureStackBackTrace from a host function called by two nested CX
  frames walks back into its host caller. Expected line on both backends:
  `home=1 nonvol=1 seh=1 seh2=1 trace=1`; the step logs the Tape run's rc, stdout, stderr and Windows exit
  status.
- Windows unwinds Tape frames through .pdata: every Tape body shares one UNWIND_INFO with r9 as frame
  register (the prologue keeps the return address at r9-64, the caller's rsp at r9-40 and the caller's r9
  at r9-8; SET_FPREG, SAVE_NONVOL r9, PUSH_MACHFRAME), and every Tape-to-host thunk (`__cxms`, kernel32 and
  UCRT import thunks, `_write`, `__tape_ms_abi_call`) pushes r9 before setting rbp and records it, since
  r9 is volatile in the host callee. `tools/check-win64-tape-unwind.cx` replays that unwind on Linux for
  every call in the fixture's Tape bodies.

Conversion criteria, all in the same commit:
1. Windows Behavioural runs O-1 strictly: drop `--observe` from `tools/ci-behav-win.cx`, and
   delete the `--observe` mode and the `HOST_WIN64_AV`/`HOST_WIN64_TAPE` classification from
   `tools/check-abi-call-matrix.cx` (no dead code).
2. Remove the `win/x86_64` row from `facts/o1-host-observed.tsv` and the fixed target list in the
   tool.
3. The receipt at the candidate SHA shows
   `O1_ABI PASS target=win/x86_64 ref=N/N default=N/N tape=N/N host_ref=1/1 host_default=1/1 host_tape=1/1`
   together with `O1_ABI_LINUX_BASE PASS` from the same SHA, as `plans/o1-abi-matrix.md` already
   requires for the base freeze.
4. Mutation receipts: every mutation above is killed.
5. Indirect-call micro-benchmark (as landed in v0.5.142): `bench/win-fnptr.c` runs a fixed number of
   CX-to-CX calls through a pointer and the same number of direct calls on the Windows runner; the gate
   pairs candidate and parent at eight layouts and bounds the per-call increment (500 ps, see above). The
   self-test fails a synthetic slow bridge (+3 ns per call) and passes +0.1 ns.

   Fast path: provably internal pointer calls use the direct convention. The compiler emits an
   internal-convention call, bypassing `f$ms`, only when every value that can reach the pointer
   is a CX function of the same unit, so that the callee's body address is known. That holds when
   the pointer is a local or a `static` with no escaping address-of, all its assignments are
   CX function designators or copies of such pointers, and it is never cast from `void *`,
   `FARPROC` or an integer, nor stored through a pointer. Anything else keeps the MS call. The
   fast path has its own O-1 rows, among them a pointer reassigned to a host entry that must
   stay MS. Mutation controls force the fast path on for a host target, and the matrix must kill
   that mutation.
6. Size and performance: Win64 PE size delta (thunks) is recorded in
   `facts/size-baseline.tsv` and stays within the size ratchet.
   Linux and macOS images are byte-identical (no change outside `os_kind == 2`).

Forcing functions:
- The row was extended once, to v0.5.141, by owner ruling (2026-12-19); it may not be extended
  again. At 0.5.141, `--observe` reports `O1_ABI_HOST EXPIRED` and Windows Behavioural turns red.
- Freeze binding: the freeze-rehearsal job runs
  `ci-ape-matrix check-freeze-observed facts/o1-host-observed.tsv`, which refuses by name
  (`FREEZE_OBSERVED REFUSE target=win/x86_64 status=OBSERVED_RED`) while the `win/x86_64` row exists.
  T1-T3 and the legacy alignment are therefore a hard gate for the v0.5.140 freeze, while the
  other v0.5.140 batches proceed in parallel. Conversion (item 2) deletes the row.

## 5. Risks and open points

- Indirect-call cost on Win64: one extra hop and the register shuffle. This is bounded by
  conversion item 5 (tighten-only ratchet, with the fast path required before conversion if
  exceeded). The full-MS internal convention (alternative C, Tape-only) remains the long-term
  removal of the hop.
- Code size: one thunk per external function, about 40-200 bytes depending on the signature.
  Restricting thunks to address-taken functions needs whole-program knowledge; cross-unit escape
  could use link-time pruning of unreferenced `f$ms`.
- Variadic CX functions taken by address depend on Wave 3 variadic state for each shape. Until
  then they are refused, never mis-marshaled.
- `win/arm64`: Known issue K-W64A1 (section 3.2), expiry v0.5.142. Variadic pointer address-of
  is refused there until a native receipt exists.
- Tape carries `host-bidirectional` since T2/T3. The O-1 observation still requires the default backend
  crash until the legacy alignment lands, and accepts any Tape result except wrong output.
