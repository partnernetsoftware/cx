# v0.5.39 Plan: Full x86_64 RIP-Relative PIC, Peephole Optimization & CXSH Source-Bootstrap

## 1. Branch & Worktree Contract

- Branch: `v0.5.39` (branched from `main` at `abf78dc`).
- Worktree: `~/repos/cx/.claude/worktrees/v0.5.39`.
- Never edit `~/repos/cx` (`main`) directly.
- All commit messages in English, with explicit `-- <paths>`.
- Strict 6/6 native `gen2 == gen3` self-hosting gate required before merge to `main`.

## 2. Scope & Deliverables

### Unit A: Full x86_64 RIP-Relative PIC & Stack Peephole (`src/cx_codegen_x86_64.cx`, `src/cx_macho.cx`, `src/cx_pe64.cx`)
1. Convert `emit_str_addr` in `src/cx_codegen_x86_64.cx` from 10-byte absolute `movabs rax, imm64` (`48 b8 imm64`) to 7-byte RIP-relative `lea rax, [rip + rel32]` (`48 8d 05 rel32`) for all code-side string/global/BSS references.
2. Make global string-pointer tables PIC (store `rodata` relative offsets or patch at load/access), enabling:
   - `MH_PIE` (`0x00200085u`) on `osx/x86_64` in `src/cx_macho.cx`;
   - `DYNAMIC_BASE` (`0x0160`) on `win/x86_64` in `src/cx_pe64.cx` (matching `win/arm64`).
3. Add safe peephole folding in `src/cx_codegen_x86_64.cx` and `src/cx_codegen_arm64.cx` (e.g., `push rax; pop rcx` -> `mov rcx, rax`; `str x0, [sp, #-16]!; ldr x1, [sp], #16` -> `mov x1, x0`), reducing slice code size while preserving `gen2 == gen3` determinism.

### Unit B: CXSH0001 Shared-Source Bootstrap Prototype (`tools/cx-src-boot.cx`, `tools/check-src-boot.cx`)
1. Build an end-to-end prototype demonstrating a `< 100 KB` native bootstrap slice reading `cx_src_gz` from `CXSH0001` via `src/cx_shared.cx` + `src/cx_inflate.cx` -> compiling to native cached binary -> running native binary at full speed.

## 3. Acceptance Commands & Expected Results

1. `UNISACC_ROOT=~/repos/unisacc sh ~/repos/unisacc/unisacc.com tests/check-ratchets.cx --` -> `4 tools run, 0 failed`.
2. All 4 `v0.5.38` checks (`check-cxsh`, `check-asm-emitters`, `check-hostops`, `check-src-slice`) PASS.
3. `cx-ape-matrix.yml` (`--ref v0.5.39`) -> **6/6 native runners PASS (`gen2 == gen3`)** with `cx.com` size < `2.0 MB`.
