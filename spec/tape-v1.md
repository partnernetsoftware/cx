# Tape IR v1 Specification (Minor 2, Opsets 1 and 2)

Tape is the target-neutral linear IR contract between front ends and back ends in `cx`
(see `plans/p5-tape-ir-design.md`). It has a deterministic canonical text form and a
binary encapsulation (`tapebin` v1, minor 2) that round-trip byte for byte.

## 1. Binary Container (`tapebin` v1, minor 2)

All fixed-width integer fields are little-endian. All offsets are measured from byte 0
of the file. Section payloads start on 8-byte boundaries; padding bytes MUST be zero.

### 1.1 Header (64 bytes)

| Offset | Size | Field | Value / Rule |
|---:|---:|---|---|
| 0 | 8 | `magic` | `"UTAPEBIN"` |
| 8 | 2 | `major` | `1` (any other value MUST be rejected) |
| 10 | 2 | `minor` | `2` (minor 0/1 MUST be rejected as truncated) |
| 12 | 2 | `opset` | `1`, or `2` when the tape uses an opset-2 opcode (any other value MUST be rejected) |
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
- `3` (`insn`): `u8 opcode` (`0..71` in opset 1, `0..73` in opset 2), followed by operands per `facts/tape-opset1.tsv`
- `4` (`.global`): `ULEB128 name_idx`
- `5` (`.extern`): `ULEB128 name_idx`
- `6` (`.unit_ver`): `ULEB128 version` (object version header = 2)
- `7` (`.gdef`): `ULEB128 name_idx`
- `8` (`.unit`): `ULEB128 tu` (`0..127`), `ULEB128 len`, `len` raw filename bytes (no NUL)
- `9` (`.end`): no payload; MUST be the final record of a minor 2 tape

## 3. Opsets 1 and 2 (`facts/tape-opset1.tsv`)

Opcodes `0..71` (opset 1) are frozen and never renumbered. Opset 2 adds `72 tpush` and `73 tpop`;
a writer records opset 2 only when one of them occurs, and an opset-1 reader rejects them. Operand
shape characters:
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

## 4. Canonical Text & Strict Rejection

- Canonical text prints one record per line (`label:`, `.global name`, `.extern name`, `.gdef name`,
  `.str name len:HEX`, `.bss name size`, `.unit N B:HEX`, `opcode operands...`, `.end`).
- Any unknown magic, major/minor/opset/flags/target, SHA-256 mismatch, out-of-bounds offset,
  non-zero padding, unknown opcode (`>71` in opset 1, `>73` in opset 2), invalid register (`>7`), out-of-range index,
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
