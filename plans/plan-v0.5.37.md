# v0.5.37 Plan: 6-Target Strict Self-Hosting & Full arm64 Runtime

## 1. Branch & Worktree Contract

- Branch: `v0.5.37` (branched from `v0.5.36` at `e170496`).
- Worktree: `~/repos/cx/.claude/worktrees/v0.5.37`.
- Never edit `~/repos/cx` (`main`) directly.
- All commit messages in English, with explicit `-- <paths>`.
- No public release, no tags, and no merge to `main` until all 6 native targets pass strict `gen1 -> gen2 -> gen3` byte-identical self-hosting in CI.

## 2. Scope & Deliverables (One Coherent Theme: Strict 6-Target Self-Hosting)

### Unit A: Complete arm64 Runtime Builtins (`src/cx_codegen_arm64.cx`)
Replace the 3 remaining stubbed runtime helpers in `src/cx_codegen_arm64.cx` (`rt_srcs[]`) with full implementations, each backed by a red/green conformance fixture:
1. `cx_sha256_hex`: pure-logic SHA-256 implementation (matches `x86_64` output byte-for-byte on empty string, `"abc"`, and multi-block inputs).
2. `getenv`: real environment lookup (Linux/macOS `environ` scan; Windows `GetEnvironmentVariableA` via PE64 IAT).
3. `cx_runv_timeout`: real child process spawn + wait + timeout (Linux/macOS `fork`/`execve`/`waitpid`/`kill`; Windows `CreateProcessA`/`WaitForSingleObject`/`GetExitCodeProcess`/`TerminateProcess`).

### Unit B: 6-Slice Self-Compiled `tools/ape-pack.cx` & Checksums
1. Extend `tools/ape-pack.cx` to pack all 6 slices (`win/x86_64`, `lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, `osx/arm64`, `win/arm64`) with zero external dependencies and zero `FILE *`.
2. Emit `SHA256SUMS.txt` using `cx_sha256_hex` (self-compiled by `cx` itself).
3. Verify `tools/ape-pack.cx` compiles cleanly on both `x86_64` and `arm64` targets.

### Unit C: 6-Target Native Strict Self-Hosting CI Gate (`.github/workflows/cx-ape-matrix.yml`)
1. On all 6 native GitHub Actions runners (`ubuntu-latest`, `ubuntu-24.04-arm`, `macos-15-intel`, `macos-14`, `windows-latest`, `windows-11-arm`), run:
   - `gen0` (bootstrap `cx.com`) compiles `cx` sources -> `gen1`
   - `gen1` compiles `cx` sources -> `gen2`
   - `gen2` compiles `cx` sources -> `gen3`
   - Assert `sha256(gen2) == sha256(gen3)` (byte-identical strict self-hosting).
2. Pack the final 6-slice `cx.com` using the self-compiled `ape-pack` from `gen2`/`gen3` slices and smoke-test `cx.com --version` and a compile-and-run fixture on every runner.
3. No secrets added to workflows; keep read-only default token.

## 3. Acceptance Commands & Expected Results

1. Local 6-target self-compile + 3-gen x86_64 selfhost:
   - `sh ~/repos/unisacc/unisacc.com tests/check-selfhost.cx --` -> `SELFHOST_CHECK PASS (gen1==gen2==gen3 byte-identical)`
   - All 6 targets (`lnx/x86_64`, `osx/x86_64`, `win/x86_64`, `lnx/arm64`, `osx/arm64`, `win/arm64`) compile `cx` sources with rc=0.
2. Ratchets:
   - `UNISACC_ROOT=~/repos/unisacc sh ~/repos/unisacc/unisacc.com tests/check-ratchets.cx --` -> `4 tools run, 0 failed`.
3. Conformance shards:
   - All 6 conform shards pass with 0 failures (each < 60s under 85s bound), including new `cx_sha256_hex`, `getenv`, and `cx_runv_timeout` fixtures.
4. CI Matrix:
   - `gh workflow run cx-ape-matrix.yml --ref v0.5.37` -> 6/6 native runners PASS with `gen2 == gen3` byte-identical receipts.

## 4. Architecture Boundary (Forward Compatibility)

- Current `cx.com` logic backend corresponds to future `--arm=lgc`.
- Future `unisacc` 6-slice NN migration will land as `--arm=nn` behind the same CLI/driver boundary (`src/cx_main.cx`) without breaking `--arm=lgc`.
- `cx-pkgs` (`std`, `pkgs`, `ports`) remains in its own repository for now; `cx/src/` stays self-contained and zero-`FILE *`.
