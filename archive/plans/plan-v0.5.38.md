# v0.5.38 Plan: Pure-CX Assembly Layer, CXSH Shared Segment & Deflate Packing

## 1. Branch & Worktree Contract

- Branch: `v0.5.38` (branched from `v0.5.37` at `653bb6b`; will merge final `v0.5.37` once 6/6 strict self-hosting is green).
- Worktree: `~/repos/cx/.claude/worktrees/v0.5.38`.
- Never edit `~/repos/cx` (`main`) directly.
- All commit messages in English, with explicit `-- <paths>`.
- Zero new IR wheels: keep direct-to-assembly architecture; focus on assembly quality, PIC readiness, and binary-level cross-slice sharing.

## 2. Scope & Deliverables

### Unit A: CXSH Cross-Architecture Shared Tail Segment & Pure-CX Deflate (`tools/ape-pack.cx`, `src/cx_shared.cx`)
1. Implement `CXSH0001` shared tail segment in `tools/ape-pack.cx`:
   - 16-byte aligned payload at EOF + fixed 64-byte footer (`magic[8]="CXSH0001"`, `toc_off(u64)`, `toc_count(u32)`, `flags(u32)`, `total_len(u64)`, `sha256[32]`).
   - 32-byte TOC entries (`name[16]`, `off(u64)`, `len(u64)`), supporting named shared blobs (`syscalls`, `posix_abi`, `rodata`, future `core_x64`/`core_a64`/`nn_weights`).
2. Add `tools/check-cxsh.cx` + `tests/mini_ape6.cx` verification that packs and reads back a `CXSH0001` shared segment zero-copy.
3. Upgrade `gz_store` in `tools/ape-pack.cx` to pure-`.cx` LZ77 fixed-Huffman deflate (RFC 1951), shrinking 6-slice `cx.com` from ~5.5 MB to ~1.5-2.0 MB while keeping `gzip -d` 100% compatible on all Unix targets.

### Unit B: Semantic Pure-CX Assembly Emitters (`src/cx_asm_x86_64.cx`, `src/cx_asm_arm64.cx`)
1. Extract raw byte-emission primitives from `cx_codegen_*.cx` into clean, testable assembly emitter helpers (registers, addressing, labels/relocations, RIP-relative `lea`, `ADRP+ADD`).
2. Convert `x86_64` string/global/BSS addressing from fixed-base `movabs` to RIP-relative `lea rax, [rip + rel32]`, enabling `MH_PIE` / ASLR natively on `osx/x86_64` and laying the foundation for OS-agnostic PIC cores (`core_x64`, `core_a64`) in `v0.5.39`.
3. Add peephole pass eliminating redundant stack-machine roundtrips (`push rax; pop rcx` / `str x0, [sp, #-16]!; ldr x1, [sp], #16`).

## 3. Acceptance Commands & Expected Results

1. `UNISACC_ROOT=~/repos/unisacc sh ~/repos/unisacc/unisacc.com tests/check-ratchets.cx --` -> `4 tools run, 0 failed`.
2. `tools/ape-pack.cx` self-compiled by `cx` itself -> packs 6-slice `mini-ape6.com` with `CXSH0001` + deflate, `sh mini-ape6.com` -> `mini-ape6 ok`, rc=42.
3. 6-slice `cx.com` packed size <= 2.5 MB (down from 5.7 MB) with `gen2 == gen3` strict self-hosting preserved.
