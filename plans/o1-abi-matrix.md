# O-1: x86_64 ABI call-shape matrix

O-1 is a runtime oracle for the Linux SysV and Windows x64 boundaries in `plans/indirect-call-abi.md`. It complements the ABI table gate, which cannot detect wrong values in generated code. The target is the native host; cross-compilation never carries a native receipt.

Linux base evidence for v0.5.139 through v0.5.142 is the native three-way matrix (`--linux-base`): GCC and both CX backends must agree byte for byte, including a callback that takes mixed register and stack arguments and returns a floating value. The separate real host-to-CX/CX-to-host case still runs. Only the exact static-ELF `dlopen`/`dlsym` link refusal in both CX backends may be recorded as `OBSERVED_RED`; `facts/o1-host-observed.tsv` expires the exception at v0.5.143. This is not a strict host-interoperation pass. Windows records one exception in the same file until v0.5.141 (extended once by owner ruling; no further extension, and the freeze rehearsal refuses any release while the row exists): in `host-bidirectional` the default-backend PE must die with exactly 0xC0000005 and Tape must refuse with `CXM-tape-unsupported` (run 50441071515). The cause is that unmarked function-pointer calls into host code use the CX SysV convention, with no shadow space and no MS-to-SysV callback thunk. All 17 rows stay strict on both backends, and a missing tool, timeout or any other result still fails.

## Cases and reference

`tools/check-abi-call-matrix.cx` generates C fixtures with stable case IDs from a single table: 24 SysV and 17 Win64 shapes, plus a separately reported bidirectional host case on each target. The direct-call control and local, global, indexed-array and member function-pointer calls share the same value checks. Cases cover:

- SysV integer slots 5/6/7, FP slots 7/8/9, and exhaustion of either register bank while the other still has capacity.
- Win64 positional slots 3/4/5, mixed stack arguments, and variadic FP mirroring through `va_arg`.
- Narrow integer and float promotions, exact FP values and returns, pointer arguments and returns, and distinct per-slot values. Small and mixed aggregates exercise both register and stack boundaries; hidden-return cases check that subsequent scalar arguments remain correct.
- A separately compiled native `.so`/`.dll` with two entry points: CX calls one through a typed pointer, and the other calls a CX function pointer. This result is never folded into same-compiler coverage.

The host compiler must agree at `-O0` and `-O2` and produce the known byte sequence and zero exit status. The fixed values do not depend on padding, pointer address values, LLP64/LP64 differences, or undefined behavior. Per-case diagnostics distinguish compile/execute errors from wrong bytes. Control inputs prove that losing a row, duplicating an ID or changing the first spilled argument is detected.

## Acceptance

- `cx -run tools/check-abi-call-matrix.cx -- --host-only` validates the generator, independent reference, and controls. Strict mode takes a native CX executable and requires every row on both backends and both host-call directions. Linux Behavioural uses `--linux-base`. Windows Behavioural still uses `--observe` while Win64 host binding is being developed; that receipt cannot count as a Windows freeze receipt. Reference, control, launch and timeout failures are not accepted by observation mode.
- The base-freeze receipt requires `O1_ABI_LINUX_BASE PASS` and strict Windows `O1_ABI PASS` at the same candidate SHA, with exact row denominators. Once the Linux exception expires, the Linux side must also report strict `O1_ABI PASS`. Compiler mutations should exercise register-bank/stack-placement faults and be killed by the strict matrix; the harness controls are not evidence for those compiler mutations.
- No continuation semantics are included. The `setjmp`/`longjmp` suite can reuse native reference selection without changing the O-1 gate.
