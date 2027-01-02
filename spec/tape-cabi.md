# Tape C calling convention

This page specifies calls between C and cx functions on the six native targets
in `facts/tape-lower-abi.tsv`. It supplements [Tape v1](tape-v1.md), sections
3 and 6. It does not change the instruction set. Offsets are in bytes, indices
start at zero, and address comparisons are unsigned. A test after a rule names
a witness to its observable effect, not a requirement to emit identical text.
`O/`, `C/` and `F/` below mean `tests/oracle/`, `tests/c99-conform/` and
`tests/tape-foreign-stack/`. Run the F cases with `tools/check-tape-foreign-stack.cx`;
the driver supplies stack sizes, additional units and expected trap sites.

## 1. Call boundary

**C1. Transfer.** `call L` transfers to the entry named by L. `callr rS`
uses the value of rS; `callm rB off` reads an eight-byte code pointer at
rB + off, not the address of that cell. Read the target before clobbering
any inputs. `ret` resumes the continuation of the innermost outstanding call.
The return address is not a Tape operand. A trap has no continuation.
Tests: `C/call-fnptr-array-update.c`, `O/p33_member_fnptr_call.c`,
`F/threadtrap.c`.

**C2. Registers.** Each virtual register holds 64 bits. On a normal return
r7 has its value at the call instruction. Treat r0 through r6 as killed
except for specified results. In particular neither an incoming argument nor
the address of an indirect target survives by convention. Save live values
in non-overlapping storage before the call. Native register preservation at a
platform entry is a separate obligation of the bridge.

| Tape | x86_64 | arm64 | Ordinary use at the boundary |
|---|---|---|---|
| r0 | rax | x19 | first argument; scalar result |
| r1 | rcx | x20 | second argument; high word of a wide pair |
| r2 | rdx | x21 | actual argument count for indirect dispatch |
| r3 | rbx | x22 | incoming row base after entry saves r7 |
| r4 | rsi | x23 | caller's result buffer when required |
| r5 | rdi | x24 | register target for an indirect call |
| r6 | r8 | x25 | native stack pointer transfer and scratch |
| r7 | r9 | x26 | argument row at a call; local frame in the body |

Tests: `tools/check-tape-lower-proto.cx` (six mappings),
`C/call-nested-mixed-stack.c` (live values across calls).

**C3. Expression stack.** A call does not consume the caller's live pushes.
The callee starts with an empty expression stack of its own. Match each
`tpop` to the most recent `tpush` by slot; keep at most 16 distinct live
slots, each eight bytes. Do not use those bytes for an outgoing row or a
spill. Require an empty stack at labels, `jump`, `ret`, `.end` and end of
input. With live pushes, `jumpz` may only branch to a nonreturning
`__c_trap` block. See Tape v1 section 3.1 for the memory restrictions.
Test: `tools/check-tape-stack.cx` (`pop_other_slot`, `label_inside`,
`ret_inside` and the nested expression cases).

## 2. Call shape and storage

**C4. Agreement.** Compare a call with its resolved signature: calling
convention, result class, ordered fixed parameter classes, fixed count and
whether there is a variadic tail. A nonvariadic prototype requires exactly
its fixed count; a variadic one requires at least that count. Count source
arguments, not the hidden output pointer, padding or extra record words.
The front end accepts at most 127 arguments. Apply parameter conversions
before placement; apply default promotions to the unnamed tail and arguments
without a prototype. A declaration without a prototype is not a zero-argument
prototype. Tests: `O/pC_fnptr_list_and_no_list.c`,
`C/promotion-narrow-varargs.c`, `C/bool-call-argument-and-return.c`.

**C5. Evidence.** Check defined inputs on every reaching path, not a fixed
sequence of moves. For ordinary indirect dispatch require r2 = actual count
and either the target in r5 or the target cell for `callm`. Direct calls do
not require a count in r2. Extra live registers are not extra arguments.
A bare `call L` carries no C prototype; neither a `ret` nor a register write
encodes a type. Do not infer an exact signature from those instructions or
from unused spill slots. Distinguish an unavailable signature from a proven
mismatch. Use the resolved function type or encoded bridge shape where
available. Reserved `.arg` and `.frame` are not signature declarations.
Tests: `O/pC_fnptr_declared_without_list.c`, `O/p33_member_fnptr_call.c`,
`tools/check-tape-lower-proto.cx` (operand forms).

**C6. Row.** Let B be r7 at the call. For ordinary one-word arguments, pass
indices 0 and 1 in r0 and r1, if present. Place index k >= 2 at B + 8*k.
B+0 and B+8 need not contain copies of the registers. For example, a call
with four integers needs r0, r1, [B+16] and [B+24], not [B] and [B+8].
A caller with frame base P and stride D can store at P+D+8*k, advance r7 to
B = P+D, call, then subtract D. D may be zero. An existing contiguous row
or a separate workspace is valid if the same inputs remain accessible until
return. Do not overwrite a live argument object, result buffer or target.
Tests: `O/p07_stackargs_int.c`, `C/call-mixed-fp-stack.c`,
`O/pT_stack_per_call.c`.

**C7. Values.** A scalar occupies one word, including pointers and floating
values in their Tape representation. A fixed by-value record travels by
address; the callee makes an independent, suitably aligned copy of the
object, not an alias to the caller's original. A wide floating argument
passed by address needs a 16-byte copy aligned to at least 16. A scalar
result is in r0; void promises no result. For an ordinary record or wide
buffer result the caller supplies writable storage in r4 without shifting
argument 0. The callee saves that pointer before reuse. Read the record from
that storage, not from an assumed register result. The wide pair path uses
r0 and r1 for the words at offsets 0 and 8 respectively.
Tests: `O/pC_aligned_struct_params.c`, `O/pC_fnptr_callback_record_result.c`,
`O/pC_fnptr_double_ret.c`, `O/pT_stack_per_call_wide.c`.

**C8. Variadic row.** Keep B valid for the whole invocation. With one named
parameter, home r1 at B+8 for the first unnamed position. Keep the incoming
base separately from local copies; do not read a speculative last argument.
For a platform `va_list` entry marked `__cxvh<n>` with `__cx_va_word`,
reserve B-8: zero for a Tape caller, the list record address for a platform
entry. Startup supplies zero for main without reading below its row.
For an unnamed record carried inline, round the slot cursor up to its
alignment in words, then advance by ceil(size/8); the next argument follows
that span. Use one address word instead for by-reference forms, including
large nonhomogeneous AAPCS64 records. Do not expand fixed record pointers
into inline tail words. Tests: `O/pT_variadic_struct_param.c`,
`C/call-varargs-copy-position.c`, `C/call-varargs-copy-pass-through.c`.

## 3. Entry and exit

**F1. Native entry.** With a runtime, `call __tape_get_sp` reads the entry
stack pointer S into r6; `mov r3 r7` saves B. These operations are not C
calls. Preserve r0, r1, B and any required r4 through allocation and the
slow check. For a plain checked frame let A be the required alignment
(at least 16), H the local and spill high-water mark and W the helper
workspace below the frame rounded up to A. Compute
`Q = align_down(S - H - W, A)`. Check Q before committing the frame;
then the body base P is Q+W. Do not check just P when W is nonzero.
`call __tape_set_sp` installs r6 as the native stack pointer. Copy named
arguments 2 and above from r3+8*k, not the new r7+8*k. Home the first two
as needed and preserve the hidden destination before making further calls.
Tests: `O/pT_stack_alignment.c`, `O/pT_stack_per_call.c`, `F/altlarge.c`.

**F2. Link layout.** The following offsets are relative to P. The saved r7
is B, not the caller's base before any stride adjustment.

| Form | Native stack pointer in body | Saved S | Saved B |
|---|---|---|---|
| Plain | P-16 | -16 | -8 |
| Arena, without or with context | P-32 or P-48 | -16 | -8 |
| Compacted links at offset L | P | L | L+8 |
| Win64 x86_64 machine frame of size M | P-M | 16-M | 8-M |

Compaction keeps complete objects and rows together. Reserve L+16 bytes
before rounding down for compacted links. A link-free body may omit the two
words only if its exit still restores the entry state. A recursive call can
release unused frame space temporarily, never the live part. On Windows
x86_64 M is 48 with arena or workspace, otherwise 32. The machine frame
also holds the return address at -M and S+8 at 24-M. The unwind description
must remain correct while r7 points at an outgoing row.
Tests: `O/pT_stack_per_call.c`, `F/fnbytes.c`, `tools/check-win64-tape-unwind.cx`,
`tools/check-win-pe-unwind.cx`.

**F3. Exit.** All normal exits must restore the entry arena cursor if used,
finish the result, recover S and B before losing access to the links,
install S and return with r7 = B. For example, the plain exit is:

```text
load64 r6 r7 -16
load64 r7 r7 -8
call __tape_set_sp
ret
```

An arena saves its entry and start cursors at -32 and -24 (Windows x86_64:
-16 and -8). Check each allocation against its arena limit; stack space is
not a substitute for an exhausted arena. Tests: `F/ctxthreads.c`,
`F/ctxjump.c`, `F/ctxfull.c`, `C/call-nested-mixed-stack.c`.

**F4. Without a runtime.** The raw profile uses an aligned `__stk` region
of 16 times 4096 usable bytes, not a fresh native frame per function. Keep
the caller-managed row in r7. Do not require a native prologue, guard or
fixed recursion count from this storage budget. Tests: `tools/check-tape-e2e.cx`
and `tools/check-tape-lower-proto.cx` (raw entry and return).

## 4. Guard words and leaf reserve

**G1. Main stack.** The reserve R is 512 bytes. On Linux the simple main
stack uses the `AT_EXECFN` address T and soft `RLIMIT_STACK` U. In the
16-byte `__stk_guard` pair the limit query writes soft and hard limits;
replace the first word by `T + 16384 - U + R` if U < T+16384, otherwise
zero. The second word is not a second threshold. On Darwin use the pthread
high address minus stack size plus 16384+R in the single eight-byte guard
word. The 16384 bytes leave room for diagnostics; they are not R.
Tests: `F/overflow.c`, `F/altmaindeep.c` (also unlimited),
`darwin_saves_guard` in `tools/check-tape-foreign-stack.cx`.

**G2. Admission.** For a simple guard G the fast test is G < Q. A failed
fast test must enter the slow check, not immediately write the prospective
frame. In the simple unregistered-stack path S < G-65536 distinguishes a
different stack from overflow near the floor. Do not give a known stack
this exemption in place of its own limit. On a rejected frame report
`cx: stack limit exceeded at <file>:<line>` and exit 125. Windows uses
page probes and native exception handling instead of this Unix comparison;
its 65536-byte exception guarantee is not the leaf reserve.
Tests: `F/clone.c`, `F/overflow.c`, `F/ownsmall.c`,
`tools/check-tape-lower-pe64.cx`.

**G3. Stack selection.** A started Linux thread includes R in its floor
(TCB word 1). The execution-context guard is at byte 40. In table mode the
main fast test is `Q - root[72] < span[0]` with byte offsets and unsigned
subtraction. A miss must resolve the active stack, including a registered
signal stack, before admitting the frame. The simple `__stk_alt` record has
four words: low, high, low+R and saved main guard. Registration sets the
fast guard to all ones; for low < S <= high require Q >= low+R. Clearing
the range restores the saved main guard. Tests: `F/leafthread.c`,
`F/ctxswitch.c`, `F/altrange.c`, `F/altclear.c`, `F/altbelow.c`.

**G4. Leaf exemption.** An ordinary checked caller reserves R below the
admitted frame. Omit a separate check only for a proven non-growing leaf
whose `H + 16 + A - 1 <= 512`. Count both link words and worst alignment
loss. Exclude weak bodies, arena use, an already taken address and bodies
whose calls can grow the stack. Inlined get/set-SP operations are not
nested calls. An explicit no-stack-check function is a separate contract,
not proof of leaf status; it cannot require an arena. If the address is
taken after an exempt body, all values of that function must designate the
same checked entry `__ck<n>`. Check S there, then transfer to the leaf
without a second call. Tests: `F/fnleaf.c` versus `F/fnbytes.c`,
`F/bigleaf.c`, `F/leafdeep.c`, `F/leafaddr.c`, `F/leafentry.c`.

## 5. Platform boundaries

**P1. Dispatch.** Do not apply C2-C8 mechanically to intrinsics, trap
blocks or startup. Use Tape v1 section 6.4 for runtime labels. An imported
function, callback entry or mapped code pointer requires its selected
platform bridge. An entry such as `__cxe.<label>` marshals in the reverse
direction. A native integer result in rax or x0 is not a new Tape result
register. Use the selected target row in `facts/tape-lower-abi.tsv` for
external register banks. Tests: `tools/check-cx-abi-call.cx`,
`tools/check-abi-call-matrix.cx`, `tools/check-win-host-calls.cx`.

**P2. Microsoft shape.** `__cxms.nN.dD.fF.rR.vV` uses decimal argument
count N, hexadecimal double and float masks D and F (bit zero is argument
zero), decimal result code R and variadic or unprototyped flag V (0 or 1).
Masks must be disjoint. Codes 0, 1, 2 mean integer or void, double, float;
3 means hidden record output and 4 through 7 mean records of 1, 2, 4, 8
bytes respectively. Count positions before inserting a native hidden pointer.
Tests: `tools/check-win-host-calls.cx`, `O/pC_fnptr_callback_record_result.c`.

**P3. System V and AAPCS64 shapes.** For `__cxsvs.<result>.<arguments>`
parse one result and a sequence of complete argument items, not characters.
`v` denotes integer or void result, `i` an integer-class argument, `f` and
`d` float and double. Apple arm64 also uses `b`, `h`, `w` for 1-, 2-, 4-byte
named stack integers and `_` before the unnamed tail. The marker is not an
argument. The host shape builder handles at most 31 arguments, not 127.

- `M`, `L`, `X` introduce a memory record size in 3, 5, 7 hex digits.
- `S` plus two hex digits gives a record size up to 16 bytes. On System V
  x86_64 read one class per eightbyte (`i` integer, `s` SSE, `n` empty);
  prefix a 16-aligned record with `a`. Do not consume these class letters
  for AAPCS64.
- AAPCS64 `H` plus count 1 through 4 and `f` or `d` is a homogeneous
  floating aggregate. A larger nonhomogeneous record passes by reference.

A missing platform form is not an integer-only signature. Resolve a Tape
callee by its internal convention rather than fabricating a bridge.
Tests: `tools/check-abi-call-matrix.cx`, `C/call-mixed-fp-stack.c`,
`O/pC_fnptr_callback_record_result.c`.
