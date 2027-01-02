# `wasm32` Target Design (`plans/wasm32-design.md`)

Status: not scheduled. Only M0 exists (shipped in `v0.5.133`): `src/cx_lower_wasm32.cx` and its check. `cx -b wasm32` is refused with `CXM-target-unknown`.
Starts when: a scope page in `plans/scope/` names it, after the present main lines (memory safety, modules, one shared Tape). Nothing waits for it now.
Users, in this order: the documentation API search of `openc99.com` (`docsearch.wasm`, replacing `sql.js`); then `apps/ujs` of `cx-pkgs`, whose `compiler_min.cx` names eight exports with `export_name`, an attribute the front end does not read yet.
Reference: Public WebAssembly Core Specification (MVP 1.0) only.

---

## 1. Target Scope and Versioned Roadmap

`cx` adds a `wasm32` target family in two stages:

1. **Stage 1 (`M0..M2`): `wasm32-freestanding`**
   - CLI target: `-b wasm32` (canonical name `wasm32-freestanding`).
   - Execution environment: browser `WebAssembly.instantiate` (zero WASI imports, zero JS glue beyond loading the `.wasm` module and reading/writing linear memory).
   - Data model: **ILP32** (`sizeof(void*) == 4`, `sizeof(size_t) == 4`, `sizeof(long) == 4`, `sizeof(int) == 4`, `sizeof(long long) == 8`, little-endian). This is an explicit target-table exception to the LP64 rule used by the six native 64-bit targets, dictated by WebAssembly 1.0 32-bit linear memory addressing.
   - **Instruction set**: strictly **WebAssembly MVP 1.0** only. Post-MVP proposals (such as `bulk-memory` `memory.copy`/`memory.fill`) are excluded and require a separate direction ruling.
   - **Steps**:
     - **M0**, done in `v0.5.133` (minimal `add` spike, ILP32 audit + gate, 6-host bit-identical `.wasm`, Linux CI oracle).
     - **M1**, no version yet (full Tape ALU/memory/CFG dispatcher, shadow stack with overflow trap, `pkgs/wasm-rt`).
     - **M2**, no version yet, after M1 (structured hot-loop fast-path, `apps/docsearch` building `docsearch.wasm`, golden parity vs `openc99.com` JS/`sql.js`).
     - Post-M2: **M3** (`openc99.com` integration and size/latency comparison vs `sql.js`).
2. **Stage 2 (follow-up): `wasm32-wasi`**
   - CLI target: `-b wasm32-wasi` (`wasi_snapshot_preview1` imports). Out of scope for Stage 1.

---

## 2. ILP32 Frontend & Tape Audit (Pre-M0 Prerequisite)

Before M0 code generation lands, enumerate and parameterize every site in the frontend and Tape IR emitter (`src/cx_tape_front.cx`, `src/cx_main.cx`, and shared type tables) that currently assumes 8-byte `void*`, `long`, or `size_t`:

- Scalar type widths and alignments (`long`, `unsigned long`, `size_t`, `ssize_t`, `ptrdiff_t`, `intptr_t`, `uintptr_t`, all pointer types).
- Pointer arithmetic stride (`ptr + n`, `ptr1 - ptr2`) and array-to-pointer decay.
- Struct/union field offset, alignment, and total size calculation (`sizeof`, `_Alignof`, `offsetof`).
- Global/static pointer initializer width (4 bytes vs 8 bytes) and Tape `.data`/relocation width.

**ILP32 `sizeof`/`offsetof` Gate** (part of M0):
- Compile-time assertions (`char _chk[(expr) ? 1 : -1];`) verifying `sizeof(void*) == 4`, `sizeof(long) == 4`, `sizeof(size_t) == 4`, `sizeof(long long) == 8`, struct layout/offsets for pointer-bearing structs, and representative `cx-pkgs` public header structs under `-b wasm32`, while verifying LP64 (`8`) remains unchanged on all six native targets.

---

## 3. Code Generation Path: Tape IR -> Direct `.wasm` Binary Lowerer

### 3.1 Architecture

Add a new Tape backend module `src/cx_lower_wasm32.cx`:

- **Zero external toolchain**: emits a complete WebAssembly MVP 1.0 `.wasm` binary directly (no `lld`, `wasm-ld`, or `binaryen`):
  - Header: `\0asm` (`0x00 0x61 0x73 0x6d`) + version `1` (`0x01 0x00 0x00 0x00`).
  - Sections (unsigned LEB128 length-prefixed):
    1. **Type (1)**: function signatures.
    2. **Import (2)**: optional host imports (empty for `docsearch.wasm`).
    3. **Function (3)**: type index per defined function.
    4. **Memory (5)**: single linear memory (`min` pages).
    5. **Global (6)**: mutable `i32` `$__stack_pointer` (global 0) and `$__heap_ptr` (global 1).
    6. **Export (7)**: `"memory"` + explicitly exported functions.
    7. **Code (10)**: per-function locals and MVP 1.0 bytecode ending with `0x0b` (`end`).
    8. **Data (11)**: active segments initializing `.rodata` and `.data`.
- **Virtual register mapping**: Tape registers `r0..r7` map to Wasm locals (`i64` for general Tape values; narrowed via `i32.wrap_i64` for linear-memory addresses, `br_if`/`br_table`, and `i32` exported ABI parameters/returns).

### 3.2 Tape CFG -> Wasm Structured Control Flow

1. **M0/M1 Baseline: Basic-Block State Machine (`loop` + nested `block`s + `br_table`)**
   - Split each function's Tape stream into basic blocks `B_0 .. B_{n-1}` at labels and branch targets.
   - Straight-line functions (`n == 1`, e.g., `add(a, b)`) emit directly with no dispatch wrapper.
   - Multi-block functions (`n > 1`) use a local `$pc : i32` initialized to `0` inside a single outer `loop $dispatch` with nested `block`s and `br_table`:
     - `jump L_k` -> `local.set $pc (i32.const k); br $dispatch`
     - `jumpz r, L_k` -> `local.set $pc (select k next (i64.eqz r)); br $dispatch`
     - `ret` -> `return`
   - Covers 100% of C99 control flow (including `goto`, `switch`, and irreducible loops) in ~150 lines with O(N) lowering time and zero code duplication.
2. **M2 Hot-Loop Fast-Path**
   - Recognize single-entry, single-backedge loops (such as `docsearch` trigram scanning and `memcpy`/`strlen`) and forward diamond `if`/`else` to emit direct Wasm `block`/`loop`/`br_if` and `if`/`else` without `$pc` dispatch overhead. Complex/irreducible CFGs fall back to the M0/M1 dispatcher.

---

## 4. Memory Model, Export Convention, and Minimal Runtime

### 4.1 Linear Memory Layout

Single exported linear memory (`"memory"`), 64 KiB page size, growable via `memory.grow`:

```
0x00000000 .. 0x00000FFF   (4 KiB)   Reserved, never allocated
0x00001000 .. __data_end             .rodata + .data (active Data segments) + .bss (zero-init)
__data_end .. __stack_top  (64 KiB)  Shadow stack (16B aligned; global $__stack_pointer grows down)
__stack_top .. mem_end               Dynamic heap (bump/arena allocator; grows via memory.grow)
```

- **Shadow stack overflow guard**: Every function that allocates a shadow stack frame checks `sp - frame_size < __data_end` in its prolog and executes Wasm `unreachable` (`0x00`) to trap deterministically rather than silently overwriting `.data`/`.bss`. M1 includes a deep-recursion-must-trap negative control.
- **Known limitations**: WebAssembly linear memory has no hardware page protection. `[0x0000, 0x1000)` is reserved and never allocated so no valid object has address `0`, but NULL pointer dereferences are **not** trapped at runtime.

### 4.2 Export Convention (Single Syntax)

- Use **`__attribute__((export_name("name")))`** only (consistent with existing `cx` attribute syntax). Do **not** add a parallel `#pragma cx export` syntax.
- `"memory"` is always exported. Exported functions use C scalar ABI (`int` -> `i32`, `long long` -> `i64`, pointers -> `i32` byte offset, `double` -> `f64`).

### 4.3 Minimal Freestanding Runtime Subset

Zero OS syscalls, zero `stdio`/`errno`, MVP 1.0 instructions only:
- `memcpy`, `memmove`, `memset`, `memcmp`, `strlen`, `strncmp` (simple MVP 1.0 loops).
- Bump/arena allocator (`wasm_alloc`, `wasm_mark`, `wasm_reset`) backed by `memory.size` / `memory.grow`.

---

## 5. `cx-pkgs` Layout and Milestone Acceptance

### 5.1 `cx-pkgs` Layout

- `pkgs/wasm-rt/`: freestanding `mem.cx` and `alloc.cx` (bump/arena allocator with native-host unit test fallback).
- `apps/docsearch/`:
  - `export int docsearch_alloc(int n)` -> allocates `n` bytes in linear memory for JS to write `index.tsv` or query UTF-8 bytes.
  - `export int docsearch_init(int tsv_ptr, int tsv_len)` -> parses `index.tsv` in-place, builds a compact 3-gram (trigram) inverted index in the bump heap, returns row count (`< 0` on error).
  - `export int docsearch_search(int q_ptr, int q_len, int filter_mask, int out_ptr, int out_cap)` -> intersects trigram postings, ranks matching rows, writes sorted `int32_t` row IDs to `out_ptr`, returns match count. Elapsed ms is measured by the browser caller (zero host imports).
  - **Case-folding rule**: ASCII-only (`'A'..'Z' -> 'a'..'z'`); non-ASCII bytes are compared verbatim.
  - **M2 golden parity**: compare ranked row IDs one-to-one against the current `openc99.com` JS/`sql.js` implementation on the exact same `index.tsv`.

### 5.2 M0 Acceptance (`v0.5.133`)

- Program: `__attribute__((export_name("add"))) int add(int a, int b) { return a + b; }` compiled via `cx -b wasm32 add.c -o add.wasm`.
- Required checks:
  1. **ILP32 `sizeof`/`offsetof` gate**: PASS on `wasm32` (and LP64 unchanged on all 6 native targets).
  2. **Pure-`.cx` structural gate** (`tools/check-wasm32-mvp.cx`): validates `\0asm` header, version 1, MVP 1.0 section order, LEB128 bounds, export `"add"`, and rejects 1-byte header/section corruption (negative control).
  3. **6-host determinism**: compiling the same source on all 6 host targets produces bit-identical `.wasm` bytes.
  4. **Linux CI runtime oracle**: `node` (Linux CI test oracle only, never invoked by `cx` product or tools) verifies `WebAssembly.validate(bytes) === true` and `instance.exports.add(19, 23) === 42`.
