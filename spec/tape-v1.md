# Tape IR v1 Specification (Minor 2, Opsets 1 and 2)

Tape is the target-neutral linear IR contract between front ends and back ends in `cx`
(see `archive/plans/p5-tape-ir-design.md`). It has a deterministic canonical text form and a
binary encapsulation (`tapebin` v1, minor 2) that round-trip byte for byte.

Status: current for cx v0.5.150. This file describes what the code does today. Where the code
and an older plan differ, the code wins and the difference is listed in section 8. Sections 1, 2, 4
and the table-driven parts of section 3 are normative and checked against `facts/tape-opset1.tsv`
and `facts/tape-records.tsv`. Sections 3.2, 3.3, 6 and 7 were written by reading the front end
(`src/cx_tape_front.cx`), the codec (`src/cx_tape_codec.cx`, `src/cx_tape_wire.cx`) and the
x86_64 and arm64 lowerers (`src/cx_lower_x64.cx`, `src/cx_lower_a64.cx`); they are descriptive until a
check ties each clause to a test (section 8, gap G13).

## 0. Provenance and scope

- Tape began in the unisacc nn arm as a target-neutral linear IR; `archive/plans/p5-tape-ir-design.md`
  records the decision (12-11) to make it the contract between front ends and back ends for both
  arms. The origin of the name is not documented in this repository.
- Shape in one paragraph: a program is a flat sequence of records (labels, data, instructions) over
  eight 64-bit virtual registers `r0..r7`, with no types, no basic-block structure and no SSA. All
  values are 64-bit integers or the bit patterns of IEEE binary64/binary32 floats held in the same
  registers. Control flow is labels plus `jump`/`jumpz`. Memory is reached through registers plus
  a constant offset.
- Producers: the C and `.cx` front end (`cx --via-tape`, `src/cx_tape_front.cx`) and the nn arm.
  Consumers: the x86_64 and arm64 lowerers (ELF, Mach-O, PE64). A wasm32 lowerer exists only as an
  M0 module emitter (`src/cx_lower_wasm32.cx`) and does not read Tape.
- Out of scope here: the default (non-Tape) backend, which does not use Tape.

## 1. Binary Container (`tapebin` v1, minor 2)

All fixed-width integer fields are little-endian. All offsets are measured from byte 0
of the file. Section payloads start on 8-byte boundaries; padding bytes MUST be zero.

### 1.1 Header (64 bytes)

| Offset | Size | Field | Value / Rule |
|---:|---:|---|---|
| 0 | 8 | `magic` | `"UTAPEBIN"` |
| 8 | 2 | `major` | `1` (any other value MUST be rejected) |
| 10 | 2 | `minor` | `2` (minor 0/1 MUST be rejected as truncated) |
| 12 | 2 | `opset` | `1`, `2`, `3` or `4`; a writer uses the lowest opset that includes every opcode in the tape |
| 14 | 2 | `flags` | `0` (unknown flag bits MUST be rejected) |
| 16 | 4 | `target` | `0` (ISA-neutral tape; non-zero MUST be rejected) |
| 20 | 4 | `section_count` | Number of 24-byte directory entries following header |
| 24 | 4 | `header_bytes` | `64` |
| 28 | 32 | `digest` | SHA-256 of bytes `[64 .. file_size)` (directory + sections) |
| 60 | 4 | `origin_target` | `0`=unknown/handwritten, `1`=lnx/x86_64, `2`=lnx/arm64, `3`=osx/x86_64, `4`=osx/arm64, `5`=win/x86_64, `6`=win/arm64 |

### 1.2 Section Directory (24 bytes per entry)

Each entry at offset `64 + i * 24` contains:
`kind:u16`, `flags:u16`, `offset:u64`, `size:u64`, `reserved:u32` (must be 0).

Required section kinds:
- `1` (`NAMES`): ULEB128 count, followed by `count` entries of `ULEB128 len + raw name bytes`.
- `2` (`CONSTS`): ULEB128 count, followed by `count` entries of `ULEB128 len + raw bytes`.
- `3` (`RECORDS`): ULEB128 count, followed by `count` records in original program order.

Optional section kinds: `4` (`SOURCE_SHA`, 32 bytes), `5` (`TEXT_EXACT`).

## 2. Records (`facts/tape-records.tsv`)

Each record begins with a 1-byte `kind`:
- `0` (`label`): `ULEB128 name_idx`
- `1` (`.str`): `ULEB128 name_idx`, `ULEB128 const_idx`
- `2` (`.bss`): `ULEB128 name_idx`, `ULEB128 byte_size` (<= 2^63-1)
- `3` (`insn`): `u8 opcode` (`0..71` in opset 1, `0..73` in opset 2, `0..75` in opset 3, `0..77` in opset 4), followed by operands per `facts/tape-opset1.tsv`
- `4` (`.global`): `ULEB128 name_idx`
- `5` (`.extern`): `ULEB128 name_idx`
- `6` (`.unit_ver`): `ULEB128 version` (object version header = 2)
- `7` (`.gdef`): `ULEB128 name_idx`
- `8` (`.unit`): `ULEB128 tu` (`0..127`), `ULEB128 len`, `len` raw filename bytes (no NUL)
- `9` (`.end`): no payload; MUST be the final record of a minor 2 tape

## 3. Opsets (`facts/tape-opset1.tsv`)

Opcode numbers never change. Opset 2 adds `72 tpush` and `73 tpop`. Opset 3 adds `74 cvtdi32`
and `75 cvtdu32`. Opset 4 adds `76 .chk` and `77 .chk2` (section 3.5). A reader rejects instructions not in the recorded opset. Operand shape characters:
- `r`: virtual register `0..7`, packed two per byte (low nibble first; odd trailing high nibble `0xf`).
- `i`: 1-byte sign kind (`0`=signed SLEB128, `1`=unsigned ULEB128) + shortest LEB128 64-bit value.
- `L` / `s`: 1-byte kind (`0`=numeric, `1`=NAMES index) + shortest ULEB128.
- `c`: ULEB128 count.

### 3.1 Expression stack (`tpush rS SLOT`, `tpop rD SLOT`)

`tpush rS SLOT` means exactly `store64 r7 SLOT rS` and `tpop rD SLOT` exactly `load64 rD r7 SLOT`;
a lowerer may keep the value in a machine register instead, because the following hold, and a
lowerer rejects a tape that breaks them (`CXM-tape-stack`):
- pushes and pops pair last-in first-out, each pop naming the slot of the innermost live push, at
  most 16 deep, and a push never names a live slot;
- the stack is empty at every label, `jump`, `ret`, `.end` and the end of the tape;
- a `jumpz` while the stack is not empty targets a `__c_trap` block, which does not return;
- no `load64`, `store64`, `.ld` or `.st` with base `r7` touches the 8 bytes of a live slot.
`call` and `callr` may occur while the stack is not empty. Once the matching `tpop` has run, the
slot's bytes are unspecified until the next store to them. The C front end pushes the left operand
of a binary operator and pops it after the right operand, and falls back to `store64`/`load64` when
the right operand's code contains a label, `jump`, `ret` or a non-trap `jumpz`.

### 3.2 Opcode reference

Source of truth for numbers and operand shapes is `facts/tape-opset1.tsv`. This table adds meaning.
`rD` is the destination, `rA`/`rB`/`rS` sources; any register may repeat. "Wraps" means two's
complement modulo 2^64. Unless noted a register holds an untyped 64-bit value.

| Op | Name | Meaning |
|---:|---|---|
| 0 | `imm rD I` | `rD = I` (64-bit constant). |
| 1 | `mov rD rA` | `rD = rA`. |
| 2-7 | `add64 sub64 mul64 xor64 and64 or64` | 64-bit ALU, wraps; `rD = rA op rB`. |
| 8 | `shl64` | `rD = rA << (rB mod 64)` (verified, section 3.4). |
| 9 | `shr64` | arithmetic (sign-propagating) right shift by `rB mod 64`. |
| 10 | `lshr64` | logical right shift by `rB mod 64`. |
| 11-14 | `.div .mod .udiv .umod` | signed and unsigned quotient and remainder. `INT64_MIN / -1` gives `INT64_MIN` and `INT64_MIN % -1` gives zero. A zero divisor faults (SIGFPE on Linux/macOS; the integer divide-by-zero exception on Windows). |
| 15-20 | `slt64 sle64 ult64 ule64 eq ne` | `rD = 1` if the relation holds between `rA` and `rB`, else `0`; `s` signed, `u` unsigned. |
| 21 | `load64 rD rB off` | `rD` = 8 bytes at `rB + off`. |
| 22 | `store64 rB off rS` | store 8 bytes of `rS` at `rB + off` (base first, value last). |
| 23 | `.ld rD rB off w` | load `w` in {1,2,4,8} bytes at `rB + off`, zero-extended. Signed narrow values are made by `shl64`/`shr64` pairs. |
| 24 | `.st rB off rS w` | store the low `w` in {1,2,4,8} bytes of `rS`. |
| 25 | `.lea rD sym` | `rD` = address of a label, `.str`, `.bss`, extern or runtime symbol. |
| 26 | `.zero rB off n` | store `n` zero bytes at `rB + off`; the lowerers accept `0 <= n <= 512`. |
| 27 | `jump L` | unconditional branch. |
| 28 | `jumpz rS L` | branch when all 64 bits of `rS` are zero. |
| 29 | `call L` | call a label; return address is not visible to Tape. Targets that start with `__tape_`, `__cx`, or `.d.` name runtime helpers or inlined builtins (section 6.4). |
| 30 | `callr rS` | call the address in `rS`. |
| 31 | `callm rB off` | call the address stored at `rB + off`. |
| 37 | `ret` | return to the caller. The result is in `r0`. |
| 41 | `.write rBuf rLen` | write `rLen` bytes at `rBuf` to file descriptor 1. |
| 47 | `nop` | no effect on values; the lowerers treat it as a barrier that ends their local caching of frame slots. |
| 48-51, 55-58 | `fadd fsub fmul fdiv` (64 and 32) | IEEE arithmetic on the bit patterns in `rA`, `rB`; the 32-bit forms use the low 32 bits. |
| 52-54, 59-61 | `flt fle feq` (64 and 32) | `rD = 1` or `0`. With a NaN operand the result is `0` for all three on both targets (verified). |
| 62, 63 | `cvtid cvtud` | signed or unsigned 64-bit integer to binary64. |
| 64, 65 | `cvtis cvtus` | signed or unsigned 64-bit integer to binary32. |
| 66, 67 | `cvtdi cvtdu` | binary64 to signed or unsigned 64-bit integer: truncate toward zero, then clamp to the destination range; NaN gives zero. |
| 68 | `cvtsd` | binary32 to binary64. |
| 69 | `cvtds` | binary64 to binary32. |
| 70, 71 | `fsqrt64 fsqrt32` | square root, correctly rounded on the host instruction. |
| 72, 73 | `tpush tpop` | expression stack, section 3.1. |
| 74, 75 | `cvtdi32 cvtdu32` | binary64 to signed or unsigned 32-bit integer, with the same truncation and clamp and NaN rule as the 64-bit forms. Sign-extend or zero-extend the result, respectively. |
| 76 | `.chk rB off w kind` | under `--check` only: check the `w` bytes at `rB + off` before the access that follows (section 3.5). No register or program memory changes. |
| 77 | `.chk2 rS offS rD offD w` | under `--check` only: check a copy of `w` bytes (`w` 0: `r0` bytes) from `rS + offS` to `rD + offD` before its load (section 3.5). |

Opcodes 32-36, 38-40 and 42-46 (`.hostcall .librarycall .libraryaddr .libraryfn .hostaddr .frame .arg
.print .exit .sys .sys6 .argc .argv`) are numbered and shaped in the table but are not produced by the
C front end, and the x86_64 and arm64 lowerers reject them as `unimplemented opcode`. They are
reserved; do not rely on any meaning. Linux system calls and host entry points are reached
through `call` to runtime helpers instead (section 6.4).

### 3.3 Text-only forms

The lowerers' text reader accepts these in addition to the records of section 2. They have no
opcode in `facts/tape-opset1.tsv`. The tapebin encoder refuses them (section 3.4, gap G6): a tape that uses them cannot be written as tapebin.

- `.stdio`: directive; marks a tape that supplies its own exit and write helpers (no stub is added).
- `.str name len:HEX text`: the same as `.str` but the bytes go to the code section
  (`section(".text")` objects).
- `.jtab n` followed by `n` lines `.jtab_entry L`: jump-table dispatch on `r2` used for `switch`
  (internal opcodes 250 and 251).
- `.unit`, `.global`, `.extern`, `.gdef` are accepted and ignored by the lowerers; they carry
  source-file and visibility information for tools.

### 3.4 Verification record (v0.5.150)

Run on the public `cx.com` v0.5.150 (sha256 512a5fcd...68de). Raw tapes were lowered with
`tape_lower_x64_elf` / `tape_lower_a64_elf` and run without `.stdio`, so the program prints `r0`. x86_64 ran
natively; arm64 ran under `qemu-aarch64` (qemu-user 8.2.2), so arm64 results are emulation evidence only.

| Case (`r1` op `r2`, result `r0`) | x86_64 | arm64 |
|---|---|---|
| `shl64` 1 by 64 / 65 / -1 | 1 / 2 / INT64_MIN | same |
| `shr64` -8 by 64 | -8 | same |
| `lshr64` INT64_MIN by 64 / 65 | INT64_MIN / 2^62 | same |
| `.div .mod .udiv .umod` by zero | SIGFPE | `0, x, 0, x` |
| `.div` / `.mod` INT64_MIN by -1 | SIGFPE | INT64_MIN / 0 |
| `flt64 fle64 feq64 flt32 feq32` with NaN | 0 | 0 |
| `cvtdi` NaN / 1e30 / -1e30 / -3.9 | INT64_MIN / INT64_MIN / INT64_MIN / -3 | 0 / INT64_MAX / INT64_MIN / -3 |
| `cvtdu` NaN / 2^64 / 2^63 / -1.0 / 1e30 | INT64_MIN / INT64_MIN / 2^63 / -1 / INT64_MIN | 0 / UINT64_MAX / 2^63 / 0 / UINT64_MAX |

Through the C front end the same constructs (shift by 64 and 65, NaN compares, `(long long)` of NaN and 1e30,
division by zero) gave identical output with and without `--via-tape` on both targets.

Tapebin round trip with `tape encode|decode` (`src/cx_tape_codec_main.cx`): `.unit`, `.global`, `.extern`,
`.gdef` and plain `.str`/`.bss` encode and decode to identical text. `.stdio`, `.jtab`, `.jtab_entry` and the
four-token `.str name len:HEX text` are rejected by the encoder (`unknown opcode`). Not verified: macOS and
Windows lowerers, real arm64 hardware, `.zero` and `.ld`/`.st` edge widths, `cvtud`/`cvtid` rounding.

### 3.5 Checks of `--check` (`.chk`, `.chk2`)

The C front end emits them only under `--check`, never in the functions of the checked allocator, for accesses whose base
is not `r7` (the frame); in the C library the runtime adds, for its stores only. `kind` tells why the access is made: `0`
value (a load whose value is used), `1` char (a load through a character type, or a record passed in a register), `2`
rmw (the read of a bit-field before its store), `3` store (a store or `.zero`), `5` fill (`r0` bytes written when
`r0 > 0`: `.memset` with its count in `r0`, or after a Linux system call that wrote `r0` bytes), `6` filled (the `w`
bytes written when `r0` is 0: a record a system call filled); `w` is `1..512`. `.chk2` stands before a load and a
store of the same width with nothing between them (a record copy, a byte copied by `unsigned char`); with `w` 0 it
stands before `.memcpy` and its width is `r0`. A lowerer reads the range `__cxh_cr` (start, size, start of the
shadow) of the checked allocator; an address outside it passes. Inside, a `.chk` of kind `0..3` and width 1, 2, 4 or
8 whose shadow bytes are all `2` (written) passes at once; every other check, and every `.chk2` of width 0, calls
`__tape_chk_slow`, a stub of the image that keeps every Tape register and calls
`__cxh_chk_slow(a, b, w | kind << 16, r0)` (a pair has kind `4`). Shadow states: `0` no access, `1` given and never
written, `2` written, `3` released; the allocator sets them when it gives out, releases and reuses a block, and
`realloc` moves them with the bytes. `0` and `3` end the program with 120 for every kind and every byte of a range; a
value load with no byte `2` is `heap-read-never-written`: 120 on a target of `facts/check-never-written-stop.tsv`,
elsewhere a `cx-check: WARNING` line, after which its bytes count as written. A target has its row there when the sweep
of `tools/check-never-written-sweep.cx` (the tests of `std/` and `pkgs/` under `--check` on that target) gives no
report; the compiler holds the same targets. A store, fill or filled writes `2`; a
pair puts the states of its source on its target, `2` where the source is outside the range. The x86_64 lowerer
writes only `r10` and `r11`, the arm64 lowerer only `x9`, `x16` and `x17`; a body with a check is not a leaf. The
wasm32 lowerer does not accept them.

## 4. Canonical Text & Strict Rejection

- Canonical text prints one record per line (`label:`, `.global name`, `.extern name`, `.gdef name`,
  `.str name len:HEX`, `.bss name size`, `.unit N B:HEX`, `opcode operands...`, `.end`).
- Any unknown magic, major/minor/opset/flags/target, SHA-256 mismatch, out-of-bounds offset,
  non-zero padding, opcode outside the declared opset, invalid register (`>7`), out-of-range index,
  truncated record, missing `.end`, or trailing bytes MUST be rejected with non-zero exit code.

## 5. Execution modes

On Linux x86_64 and arm64, `cx --via-tape` uses native stack frames sized
for each C function. Recursion is limited by available stack space, not
by a frame count. The runtime stack guard prints `cx: stack limit exceeded at
<file>:<line>` to stderr and exits with status 125. It guards Tape's own
stacks only (the main thread and threads Tape starts): Tape code entered on
another stack (a sigaltstack, a coroutine or raw clone stack) runs without a
limit. Machine code placed with `section(".text")` is called by the platform
convention (SysV or AAPCS64), as host library code is.

`tape_compile` and `tape_c_to_asm` are for prototype protocol tests only.
They use 16 unguarded frames without the runtime. Without `.stdio`, native
lowerers also write the eight-byte value of r0 to stdout on return.

## 6. Calling convention and runtime contract (C front end, `--via-tape`)

Tape itself only has `call`, `callr`, `callm` and `ret`. The convention below is what the C and `.cx`
front end emits and the lowerers rely on today. The normative text is `tape-cabi.md`; where this section and that page differ,
that page holds.

### 6.1 Registers

`r0..r7` map to host registers per `facts/tape-lower-abi.tsv`: on x86_64 `rax rcx rdx rbx rsi rdi r8 r9`,
on arm64 `x19..x26`. `r7` is the frame pointer. Every other register is clobbered by `call`; the
front end keeps live values in frame slots across calls.

### 6.2 Frames, arguments, results

- A frame is a block of 8-byte slots addressed `r7 + off`. `r7` must be the same on return as at the call.
- Argument 0 travels in `r0` and argument 1 in `r1`. Argument `k >= 2` is stored by the caller at
  `r7 + stride + 8*k`; the caller then runs `add64 r7 r7 stride`, so the callee reads it as `load64 rN r7 8*k`.
  After the call the caller subtracts `stride` again. `stride` is the caller's outgoing area, rounded to keep
  its live slots below it.
- The result is in `r0`. A function that returns an aggregate receives the address of the result slot in `r4`.
- An indirect call through a function pointer puts the target in `r5` (`callr r5`) or reads it from a frame
  slot (`callm r7 off`), and passes the argument count in `r2`.
- Functions that run on the machine stack (`hw_stack` mode of the front end) begin with
  `call __tape_get_sp`, keep the caller's `r7` in `r3` as the base of the incoming arguments, allocate their
  own frame below the native stack pointer aligned to 16, and end with `call __tape_set_sp`. The exact
  entry and exit sequence is generated by `fe_frame_finish` in `src/cx_tape_front.cx`.

### 6.3 Foreign calls

A call to a function outside the tape goes through a lowerer-generated stub chosen by a shape string:
`call __cxms.<shape>` (Microsoft x64 convention), `call __cxsvs.<shape>` (System V), and for callbacks into
Tape an entry thunk (`__cxe.<label>`). The shape encodes return and argument classes (integer, float, double,
record). A call whose callee has no definition and no recognised shape is refused by name.

### 6.4 Runtime labels

The lowerers define these labels; a tape may `call` them. Names beginning `.d.` are inlined host
builtins on the Darwin lowerer and have no stable meaning elsewhere.

| Label | Contract |
|---|---|
| `__tape_exit` | exit the process with status `r0` |
| `__tape_write_fd` | write `r1` bytes at `r0` to file descriptor `r2` |
| `__tape_linux_call` | Linux system call: arguments `r0..r5`, low word of `r6` is the number, result `r0`; PE64 returns -38 |
| `__tape_linux_envp` | `r0` = environment pointer |
| `__tape_get_sp`, `__tape_set_sp` | read and set the native stack pointer, inlined (section 6.2) |
| `__c_trap<n>` | noreturn trap block of the front end; stack-limit trap exits with status 125 |
| `__entry`, `main` | image entry; `__entry` wins when present |

## 7. Limits (as enforced today)

| Limit | Value | Where |
|---|---:|---|
| virtual registers | 8 (`r0..r7`) | format |
| expression stack depth | 16 | section 3.1 |
| `.zero` size | 512 bytes | lowerers |
| `.ld`/`.st` offset | signed 32-bit | lowerers |
| `.ld`/`.st` width | 1, 2, 4, 8 | lowerers |
| `.str` and `.unit` blob in text input | 256 bytes | `src/cx_tape_wire.cx` |
| translation unit index (`.unit`) | 0..127 | section 2 |

## 8. Known gaps

Each gap names the evidence. Items marked (plan) are tracked in the Tape improvement plan.

- G1. Closed: the Tape-level C calling convention is `spec/tape-cabi.md`. Open in it: a bare `call L` carries no prototype, so a tape
  alone does not show whether the number and classes of the arguments are right (clause C5).
- G2. Closed: entry and exit (`__tape_get_sp`, `__tape_set_sp`) are in clauses F1 to F4 of `spec/tape-cabi.md`, the guard words and the leaf
  reserve in its section 4. The clauses G1 to G4 there are not the gaps of this list.
- G3. No structural verifier. Section 4 rejects malformed containers only; a tape with an undefined label, a
  jump into an expression stack, or a wrong call shape is found by a lowerer, if at all.
- G4. Shift counts are taken mod 64 on both targets; this is stable but not yet a normative rule. Division is defined in section 3.2.
- G5. Resolved in section 3.2: float-to-integer conversion clamps to the destination range and NaN gives zero.
- G6. `.stdio`, `.jtab`, `.jtab_entry` and the `text` variant of `.str` are not in `facts/tape-opset1.tsv` or
  `facts/tape-records.tsv`, and the tapebin encoder refuses them. Any program with a dense `switch` (`.jtab`) or a
  `section(".text")` object therefore has no tapebin form.
- G7. Eight registers and 64-bit only ALU: 8/16/32-bit arithmetic is built from `shl64`/`shr64` pairs and the
  lowerers re-fuse them. No unbounded registers (design plan T4).
- G8. Missing operations that front ends currently model with runtime helpers or refuse: tail call, indirect
  jump other than `.jtab`, bit counting and byte swap, atomics, 128-bit and vector operations.
- G9. No data relocations: `.str` bytes cannot hold the address of a symbol, so tables of pointers are built by code.
- G10. No per-instruction line records. Source file indexes exist (`.unit`); source lines reach a trap message
  only as text the front end embeds.
- G11. Opcodes 32-36, 38-40, 42-46 are numbered but unimplemented in both lowerers (section 3.2). Opcodes are
  never renumbered, so each must be implemented or marked retired.
- G12. Tape is untyped, so safety checks (bounds, lifetime) live in the front end and the runtime, not in the IR.
- G13. Sections 3.2, 6 and 7 are descriptive. Each clause needs a test row that fails when it is violated.

## 9. Change rules

- Opcodes and record kinds are append-only. A new opset number is required for a new opcode; a writer records
  the lowest opset that covers the tape, and a reader rejects any higher one.
- A new opcode lands with: a row in `facts/tape-opset1.tsv`, regenerated `src/cx_tape_opset_gen.cx`
  (`tools/gen-tape-opset.cx`), codec support, both lowerers or an explicit refusal row, a round-trip case, and a
  line in this file.
- A change to section 6 changes the front end and every lowerer together and needs a new version note.
