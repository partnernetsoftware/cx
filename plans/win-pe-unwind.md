# Windows Per-Function PE Unwind Info (`.pdata`/`.xdata`) & `SetThreadStackGuarantee` Design (`v0.5.132`)

- **Owner**: `2:agy0`
- **Current contract**: All four PE entry stubs and the C1 Windows worker trampoline request a 64 KiB (65,536-byte) stack guarantee. The worker must use the same constant and emission path as the process entry.
- **Scope**: Both backends (`default`, `--via-tape`) x both Windows architectures (`win/x86_64`, `win/arm64`)
- **References**: Microsoft public PE/COFF, x64 Exception Handling, and ARM64 Exception Handling documentation only (no third-party compiler source inspection).

## 1. Problem Statement & Observed Native Evidence

On Windows, stack-exhaustion (`G1e` in `tools/check-tape-struct-limits.cx`) must terminate with `STATUS_STACK_OVERFLOW` (`0xC00000FD`). Native CI evidence collected across `v0.5.130` and `v0.5.131` shows:

| Runner / Job | Target | OS / Image | CPU (`G1E_WIN_ENV`) | Default / Tape | 20-run Probe |
|---|---|---|---|---|---|
| `441799d0` (`152537871564`) | `win/x86_64` | Win Server 2025 (`20261207.335.1`) | *(unlogged)* | `0xC00000FD` / `0xC00000FD` | `20 FD / 0 AV` |
| `bac89808` (`152568512369`) | `win/x86_64` | Win Server 2025 (`20261207.335.1`) | *(unlogged)* | `0xC0000005` / `0xC0000005` | `0 FD / 20 AV` |
| `v0.5.131` `G1E_WIN_ENV` | `win/x86_64` | Win Server 2025 | Intel Xeon 6973P-C | `0xC0000005` / `0xC0000005` | `0 FD / 20 AV` |
| `v0.5.131` `G1E_WIN_ENV` | `win/arm64` | Win Server 2025 | Microsoft Cobalt 100 | `0xC00000FD` / `0xC00000FD` | `20 FD / 0 AV` |

Key observations:
1. Within a single job, outcomes are 100% uniform (`20/20 FD` or `20/20 AV`), never mixed.
2. Two independent issues exist in `v0.5.131`:
   - **Defect A (confirmed)**: Missing/incomplete per-function PE unwind tables (`.pdata`/`.xdata`) on `default` ARM64 (`ExceptionDirectory = 0`), `Tape` x64 (entry-only `.pdata`), and `Tape` ARM64 (entry-only `.pdata`, no LR save).
   - **Defect B (hypothesis to verify on native runner)**: Without sufficient space reserved by `SetThreadStackGuarantee`, `KiUserExceptionDispatcher` may fault into `PAGE_NOACCESS` when pushing `CONTEXT` + `EXCEPTION_RECORD` (especially on CPUs with extended XSAVE / AVX-512 / AMX / CET state such as Xeon 6973P-C), turning `0xC00000FD` into `0xC0000005`.

## 2. Two-Patch Implementation Plan (`v0.5.132`)

Implementation is strictly split into **two independent patches**, each with its own native CI evidence:
1. **Patch 1 (Four-path per-function `.pdata`/`.xdata`)**: Emit and verify full per-function `.pdata`/`.xdata` across all 4 paths (`default`/`Tape` x `win/x86_64`/`win/arm64`), plus native Windows `RtlLookupFunctionEntry` + `RtlVirtualUnwind` verification.
2. **Patch 2 (`SetThreadStackGuarantee` + G1e exemption removal)**: The four PE entry stubs request 64 KiB. The [C1 Windows worker trampoline](threads-design.md) must request the same amount using the same constant and emission path. Workers take the same exception-dispatch path as the main thread and need the same headroom for extended processor state.

## 3. Per-Function `.pdata`/`.xdata` Design

### 3.1 Common Invariants (All 4 Paths)
- Every executable function in `.text` — including the PE entry stub, all user functions, and all runtime helpers (`__tape_write_fd`, UCRT thunks, `__chkstk`) — MUST have a `RUNTIME_FUNCTION` entry in `.pdata`.
- `.pdata` entries MUST be strictly sorted by `BeginAddress`, non-overlapping, and cover exact `[func_start_rva, func_end_rva)`.
- **No hardcoded entry length constants**: Tape entry stub lengths MUST be computed from the actual emitted byte/word span (`entry_end - entry_start`) and cross-checked by the coverage verifier against the first following function/helper label.

### 3.2 ARM64 Packed Unwind (`Flag = 1`) vs Full `.xdata` (`Flag = 0`) — Multi-`ret` Rule
Per Microsoft ARM64 Exception Handling documentation, packed unwind (`Flag = 1`) requires a **single prolog at function start and a single epilog at function end**:
- **Policy**:
  - Functions with a **single epilog at the end** (`N <= 512`, 16-byte aligned, `words <= 2047`, standard chained `stp x29, x30, [sp, #-N]!; mov x29, sp` ... `ldp x29, x30, [sp], #N; ret`) MAY use packed unwind (`Flag = 1`, `CR = 3`).
  - Functions with **multiple `ret` sites** (early returns) MUST either **branch all returns to a single shared epilog at the end of the function** (eligible for `Flag = 1`), OR emit **full `.xdata` (`Flag = 0`) with explicit per-epilog unwind scopes** (`E = 0`, epilog scope table).
  - Default choice for `cx` ARM64 (`cx_codegen_arm64.cx` & `cx_lower_a64.cx`): emit a **single shared epilog** at function end (all early `return` statements branch to `.L_epilog`) so every standard function has exactly one prolog and one epilog; fall back to full `.xdata` (`Flag = 0`) whenever frame size `> 512 B`, length `> 2047` words, or non-standard callee-saved registers are present.
  - **Negative control**: A multi-`ret` function test verifies that a mid-function `ret` cannot be described by `Flag = 1` packed unwind without a shared epilog (or explicit `.xdata` epilog scope).

### 3.3 Four Emission Paths
1. **Default `win/x86_64` (`src/cx_pe64.cx`, `src/cx_codegen_x86_64.cx`)**:
   - Audit all runtime helpers and PE entry stub for 100% `.text` function coverage and exact `UNWIND_INFO` (`UWOP_PUSH_NONVOL`, `UWOP_SET_FPREG`, `UWOP_ALLOC_SMALL`/`LARGE`).
2. **Default `win/arm64` (`src/cx_pe64.cx`, `src/cx_codegen_arm64.cx`)**:
   - Record `(start_off, end_off, frame_bytes, epilog_count)` per function/helper; emit `.pdata` (+ `.xdata` when required) and populate `DataDirectory[3]` (Exception Table).
3. **Tape `win/x86_64` (`src/cx_tape_codec.cx`, `src/cx_lower_x64.cx`)**:
   - Compute entry span dynamically from emitted bytes (not hardcoded), record every lowered Tape function and runtime helper (`__tape_write_fd`, UCRT thunks), emit sorted dynamic `.pdata`/`.xdata`, and reject any non-`__tape_exit` label overlapping the entry span.
4. **Tape `win/arm64` (`src/cx_tape_codec.cx`, `src/cx_lower_a64.cx`)**:
   - Emit ABI-compliant chained entry frame (`stp x29, x30, [sp, #-32]!; mov x29, sp` ... `ldp x29, x30, [sp], #32; ret`) so LR is saved before any `BL`/`BLR`, compute entry span dynamically from emitted words, record every lowered Tape function and helper, and emit sorted dynamic `.pdata`/`.xdata`.

## 4. Same-Job 3-Variant Causality Experiment & `SetThreadStackGuarantee`

To prove or refute the root cause of `0xC0000005` on `win/x86_64` without runner-to-runner confounding:
1. Run **all three variants in the same CI job on the exact same machine**, 20 runs each:
   - **Variant 1 (baseline)**: Neither per-function unwind tables nor `SetThreadStackGuarantee`.
   - **Variant 2 (unwind only)**: Per-function `.pdata`/`.xdata` only (no `SetThreadStackGuarantee`).
   - **Variant 3 (unwind + guarantee, historical v0.5.132 experiment)**: Per-function `.pdata`/`.xdata` + `SetThreadStackGuarantee(16 KiB)`. This was an experimental input, not the production stack guarantee.
2. In the same job, log `[Environment]::OSVersion.Version`, `(Get-CimInstance Win32_Processor).Name`, and `GetEnabledXStateFeatures()` (hex bitmask).

## 5. G1e Exemption Exit Criteria & Regression Test Matrix

### 5.1 G1e Exemption Exit Criteria
Remove the temporary `v0.5.131` `allow_av` branch from `tools/check-tape-struct-limits.cx` ONLY when ALL of the following are satisfied:
1. Both `win/x86_64` and `win/arm64`, across both `default` and `--via-tape`, pass `20/20` `0xC00000FD` (`av == 0`, `other == 0`).
2. Native evidence covers **at least two runs on different CPU models** (explicitly printed by the job via `G1E_WIN_ENV`).

### 5.2 Regression Test Matrix
| Gate | Coverage | Negative Controls |
|---|---|---|
| **Native Windows Unwind Probe** (new, runs on `win/x86_64` & `win/arm64` CI) | Small program calling `RtlLookupFunctionEntry` on every function (entry, user, multi-return, recursive, helper) to assert non-NULL entry, then calling `RtlVirtualUnwind` to unwind back to caller and assert exact return address match | Unregistered PC / synthetic out-of-range PC returns NULL |
| `tools/check-pe-shape.cx` | Default `win/x86_64` + `win/arm64`: every `.text` function has sorted, non-overlapping `.pdata` matching decoded prolog/epilog instructions and frame size; `PE_SHAPE_K32` updated in Patch 2 with `SetThreadStackGuarantee` attribution | Short-coverage (`end - 1`), over-coverage (`end + 1`), unsorted `.pdata`, missing function, wrong `FrameSize`, invalid ARM64 `Flag=2` on prolog function, multi-`ret` function without shared epilog / `.xdata` |
| `tools/check-tape-lower-pe64.cx` | Tape `win/x86_64` + `win/arm64`: dynamic entry span + minimal function (`main: ret`) + multi-function recursive & multi-`ret` probes + UCRT helper `.pdata`/`.xdata` instruction-decoded verification | Short-coverage, over-coverage, missing `FrameSize`, `Flag=2` misuse, entry-overlap refusal |
| `tools/check-tape-struct-limits.cx` | Native 6-target `G1e`: strict `20/20 0xC00000FD` on both `win/x86_64` and `win/arm64` (default + `--via-tape`) after Patch 2 exit criteria are met | 33-arg refusal, `first_other=0x%08x` diagnostic on any non-FD exit |
