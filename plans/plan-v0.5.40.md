# v0.5.40 Plan: x86_64 Peephole Folding & Native CXSH Self-Inspection

## 1. Branch & Worktree Contract

- Branch: `v0.5.40` (branched from `main` at `bfd7994`).
- Worktree: `~/repos/cx/.claude/worktrees/v0.5.40`.
- Never edit `~/repos/cx` (`main`) directly.
- All commit messages in English, with explicit `-- <paths>`.
- Strict 6/6 native `gen2 == gen3` self-hosting gate required before merge to `main`.

## 2. Scope & Deliverables

### Unit A: x86_64 Stack Peephole Folding (`src/cx_codegen_x86_64.cx`)
1. Track `last_push_rax_end` in `Cg` (`src/cx_codegen_x86_64.cx`), safely folding adjacent `push rax` (`50`) + `pop rcx/rdx/rsi/rdi/rax` (`59`/`5a`/`5e`/`5f`/`58`) into register-to-register `mov` (`48 89 c1`/`c2`/`c6`/`c7`, or eliding `push rax; pop rax`) whenever no jump target lands between them.
2. Measure before/after code size across all 3 `x86_64` slices (`lnx/x86_64`, `osx/x86_64`, `win/x86_64`) and 6-slice deflate `cx.com`.
3. Verify 4/4 ratchets + local 3-gen selfhost + **6/6 native CI `gen2 == gen3` strict self-hosting**.

### Unit B: Minimal `< 100 KB` Bootstrap Slice Prototype (`tools/check-mini-boot.cx`)
1. Measure and verify a minimal single-target bootstrap slice (`cx_mini_boot`) + `CXSH0001` compressed full-source slice (`138 KB`), recording exact per-slice compressed size vs the `< 100 KB` target.

## 3. Acceptance Commands & Expected Results

1. `UNISACC_ROOT=~/repos/unisacc sh ~/repos/unisacc/unisacc.com tests/check-ratchets.cx --` -> `4 tools run, 0 failed`.
2. `cx-ape-matrix.yml` (`--ref v0.5.40`) -> **6/6 native runners PASS (`gen2 == gen3`)** with `x86_64` slices visibly smaller than `v0.5.39` (`bfd7994`).
