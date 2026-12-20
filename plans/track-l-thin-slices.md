# Track L: Thin-Slice APE Architecture & Shared Tail Plan (`plans/track-l-thin-slices.md`, r2)

## 1. Goal and Scope

Track L evolves `cx.com` from five fat native slices (four Unix slices plus `win/x86_64`, while `win/arm64` is built separately as a PE replay input, not shipped as a standalone release asset) carrying duplicate architecture-independent compiler logic toward **thin native slices** backed by a single **shared tail (`CXSH0001`)** and **AOT-cached Tape modules (`CXTB`)**.

- **No new byte-target or size-thin gates**: Per the chairman's ruling, Track L does **not** introduce `facts/size-thin.tsv`, `tools/check-size-thin.cx`, per-release byte ceilings, or new monotonic size ratchets. Existing `size-baseline.tsv` continues its current role (per-commit attribution and existing checks unchanged).
- **Non-blocking milestones**: M0 / M1 / M2 / M3 are architectural milestones that report measured data without blocking releases.
- **Zero-regression baseline**: All six targets (`lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, `osx/arm64`, `win/x86_64`, `win/arm64`) retain full self-host fixed-point (`g2 == g3`), native execution parity, and embedded code-signing / PE hygiene.

## 2. Milestones

| Milestone | Target Version | Deliverable | Blocking? |
|---|---|---|---|
| **M0** | `v0.5.133` | This design document (`plans/track-l-thin-slices.md`), complete 48-file ownership table for `src/`, plus ordinary compression improvements (`src/cx_inflate.cx` RFC 1951 BTYPE=2 dynamic Huffman + `tools/ape-pack.cx` dynamic Huffman + lazy matching) | Report only |
| **M1** | `v0.5.140` (slipped from `v0.5.134`) | `CXSH0001` shared tail in `ape-pack` + runtime loader: store architecture-independent payloads (embedded `.src` runtimes/preludes, `.tape` stdlib, generated tables) once in a 16-byte-aligned tail verified by SHA-256. Owners: `cc` (design), `agy1` (implementation), `agy0` (review). Slip reason: prioritized Tape parity, `W^X`, and base-freeze gates. | Report only |
| **M2** | `v0.5.142` (slipped from `v0.5.136`) | First compiler module (`cx_fp_literal` priority) compiled to Tape IR in `CXSH0001` and AOT-lowered on first run into the `CXTB` cache, verified against the warm-start performance criteria below. Owners: `cc` (design), `agy1` (implementation), `agy0` (review). Slip reason: deferred behind M1. | Report only |
| **M3** | `v0.5.143+` | Retire legacy native codegens (`src/cx_codegen_x86_64.cx`, `src/cx_codegen_arm64.cx`) once Tape lowering (`cx_tape_front` + `cx_lower_x64`/`cx_lower_a64`) reaches full parity and sign-off | Report only |

## 3. M2 Performance Acceptance Criteria (Chairman's Ruling)

1. **Cold start (first-time Tape -> `CXTB` AOT cache build)**:
   - Measure and record wall-clock time only. No pass/fail threshold and no ratchet.
2. **Warm start (load from `CXTB` cache and execute)**:
   - Same-host paired benchmark against the current native slice on two metrics:
     1. **Startup latency**: `cx -run` on an empty `main` (wall-clock).
     2. **Compile throughput**: self-compile R4 metric (same manifest and flags).
   - **Rule**: The warm path must **not** be slower than the native slice (any gap must stay within measurement noise; exact tolerance will be set by `2:cc` from M2 empirical data).
3. **Mandatory per-load integrity verification**:
   - Every `CXTB` cache load **must** perform a cryptographic SHA-256 check before execution (never bypassed or disabled).
   - Both copy (where required by OS) and hash verification costs are included inside the measured warm-start time.
   - Use existing L0b hardware SHA acceleration (`SHA-NI` on x86_64, `ARMv8 SHA` on arm64) to keep verification overhead sub-millisecond.

## 4. M2 First-Module Selection Criteria and Candidate

**Selection criteria** (all three required):
1. **Not on the C-bootstrap (`gcc`/`clang`) seed path**: excludes `src/cxmod.c` and any host-C bootstrap dependency.
2. **Narrow external interface**: small, explicit function boundary with pure buffer/value semantics (no deep mutable global coupling).
3. **Executed during self-compilation**: exercised on every self-compile so R4 warm-start throughput directly measures it.

**Recommended M2 first-module candidate**:
- **Primary**: `src/cx_fp_literal.cx` (388 lines) — floating-point literal parser/converter. Not on the C-bootstrap seed path, narrow pure-function interface, and invoked during self-compilation and user compiles.
- **Secondary (Tape-native)**: `src/cx_tape_wire.cx` (474 lines) — Tape wire encoder/decoder. Narrow buffer API, exercised on every `--via-tape` compile, zero host OS dependencies.

## 5. Unix Unpacked Cache & `CXSH0001` Tail Location

Two options were evaluated for how an unpacked Unix slice locates `CXSH0001`:
- **Option A (Recommended): Unpack `CXSH0001` alongside the slice into `$CX_CACHE_DIR/cx-<key>.sh` (mode `0400`)** at the same time `cx.com`'s shell header inflates `cx-<key>`.
  - Shell header embeds `(sh_off, sh_len, sh_sha256)`. On cache miss, it extracts `cx-<key>.sh` atomically (`.tmp -> mv`), verifies `sh_sha256`, and `chmod 400`. The unpacked binary simply opens `<self_path>.sh` (`sy_self_path` + `.sh`), never needing to know where `cx.com` originally lived.
  - **Rename (`mv cx.com mycx`)**: Works seamlessly — `<key>` is content-addressed, so `mycx` reuses the same cached `cx-<key>` and `cx-<key>.sh`.
  - **Copy (`cp cx.com /tmp/cx2`)**: Works seamlessly — identical content hash reuses the same cache without re-unpacking.
  - **Read-only media / RO `$HOME`**: Works seamlessly — shell header already falls back through `CX_CACHE_DIR -> XDG_CACHE_HOME/cx -> $HOME/.cache/cx -> $TMPDIR/cx-cache -> /dev/shm/cx-cache-$uid -> /tmp/cx-cache-$uid`; both `cx-<key>` and `cx-<key>.sh` land in the same writable cache directory.
- **Option B (Fallback / rejected as primary)**: Pass `CX_APE_PATH="$0"` in env from the shell launcher. Fragile if `$0` is relative and the process `chdir`s or re-execs, or if the original `cx.com` is on slow/unmounted media; kept only as a fallback diagnostic path if `<self_path>.sh` is absent.

On **Windows**, `cx.com` runs directly as a PE64 image without unpacking; `GetModuleFileNameW` locates `cx.com` directly and reads the `CXSH0001` tail from the end of the file (works under rename, copy, and read-only media).

## 6. Per-OS Executable Mapping for `CXTB` Cache

| OS / Arch | Primary Mapping Strategy | Alternative / Security Constraint | Included in Warm Start |
|---|---|---|---|
| **Linux (`x86_64`, `arm64`)** | Option A (zero-copy): `open` -> `mmap(PROT_READ, MAP_PRIVATE)` -> SHA-256 verify -> `mprotect(PROT_READ\|PROT_EXEC)`; Option B (TOCTOU-free): `open` -> `mmap(PROT_READ\|PROT_WRITE, MAP_PRIVATE\|MAP_ANON)` -> `read` -> SHA-256 verify -> `mprotect(PROT_READ\|PROT_EXEC)` | Cache file is mode `0400`, owned by the current user; threat model excludes same-user writers (consistent with `p5-aot-block-cache` §3.1). Option B eliminates the TOCTOU window at the cost of one extra copy; M2 paired measurements decide between Option A and Option B | `open` + `mmap`(+`read` if B) + SHA-256 + `mprotect` |
| **macOS `arm64`** | **`MAP_JIT` copy**: `mmap(PROT_READ\|PROT_WRITE\|PROT_EXEC, MAP_PRIVATE\|MAP_ANON\|MAP_JIT)` -> read + SHA-256 -> `pthread_jit_write_protect_np(0)` -> `memcpy` -> `pthread_jit_write_protect_np(1)` -> `sys_icache_invalidate` | Alternative: emit ad-hoc `LC_CODE_SIGNATURE` Mach-O and `mmap`, but macOS 26 `syspolicyd` imposes ~78 ms synchronous first-exec tax on new Mach-O files; `MAP_JIT` avoids `syspolicyd` completely | `open` + read + SHA-256 + `memcpy` + `icache` |
| **macOS `x86_64`** | `mmap(PROT_READ, MAP_PRIVATE)` -> SHA-256 -> `mprotect(PROT_READ\|PROT_EXEC)` (or `MAP_JIT` parity) | No `syspolicyd` JIT restriction on Intel | `open` + `mmap` + SHA-256 + `mprotect` |
| **Windows (`x86_64`, `arm64`)** | `VirtualAlloc(MEM_COMMIT\|MEM_RESERVE, PAGE_READWRITE)` -> read + SHA-256 -> `VirtualProtect(PAGE_EXECUTE_READ)` + `FlushInstructionCache` | **Under ACG (`ArbitraryCodeGuard`)**: `VirtualProtect(PAGE_EXECUTE_READ)` is blocked; fall back to `CreateFileMapping(SEC_IMAGE)` of a pre-emitted PE cache image (or native slice fallback) | `CreateFile` + read + SHA-256 + `VirtualProtect` + `FlushInstructionCache` |

## 7. `CXTB` Size & L0b Hardware SHA-256 Verification Budget

- **Estimated `CXTB` sizes**:
  - M2 single module (`cx_fp_literal` / `cx_tape_wire`): **~16–64 KB**.
  - Full Tape-ified L1 compiler (`cx_tape_front` + helpers + emitters): **~0.8–1.5 MB**.
- **L0b hardware SHA-256 throughput**:
  - x86_64 `SHA-NI` (EPYC 7763 / 9V45 / Zen3+): ~1.5–2.5 GB/s -> **64 KB: ~0.03 ms**; **1.5 MB: ~0.6–1.0 ms**.
  - arm64 `ARMv8 SHA` (Apple M4 Pro / Graviton3): ~2.0–3.5 GB/s -> **64 KB: ~0.02 ms**; **1.5 MB: ~0.4–0.75 ms**.
  - Software SHA-256 fallback (older CPUs without SHA-NI): ~200–350 MB/s -> **1.5 MB: ~4–7 ms** (exceeds sub-millisecond).
- **Verification policy & fallback (for `2:cc` ruling)**:
  - Regardless of whether hardware SHA is present, M2 starts with **full-image SHA-256 verification** on every load.
  - Warm-start paired measurements report CPUs **with hardware SHA** and **without hardware SHA** separately.
  - If CPUs without hardware SHA cannot meet the "no slower than native" warm-start criterion under full-image verification, bring the **64 KB per-block / on-demand chunk verification** option to `2:cc` for ruling: partition `CXTB` into 64 KB chunks with a hashed chunk-digest table in the `CXTB` header, verifying header + only the chunks actually mapped/executed (~64–128 KB -> **<0.1 ms** even on software SHA), while still guaranteeing **100% of executed bytes are cryptographically verified before execution** (never skipping verification).

## 8. Complete Per-File Ownership Table (`src/` at `262203ab`, 48 files / 61,954 lines)

Every file under `src/` is assigned to exactly one of three categories: **`切片`** (Native slice), **`共享 tape/数据`** (Shared Tape IR or shared data in `CXSH0001`), or **`M3 删除`** (Retired in M3).

| File | Lines | Category | Milestone | Role / Notes |
|---|---:|---|---|---|
| `src/cx_abi_return.cx` | 171 | `共享 tape/数据` | M2+ | Target-neutral ABI return classification |
| `src/cx_arm_math_runtime.cx` | 326 | `共享 tape/数据` | M1 | Embedded arm64 math runtime payload |
| `src/cx_arm_trig_runtime.cx` | 67 | `共享 tape/数据` | M1 | Embedded arm64 trig runtime payload |
| `src/cx_asm_arm64.cx` | 232 | `切片` | 保持 | L0 arm64 instruction encoder (needed by `cx_lower_a64`) |
| `src/cx_asm_arm64_buf.cx` | 181 | `切片` | 保持 | L0 arm64 code buffer |
| `src/cx_asm_x86_64.cx` | 222 | `切片` | 保持 | L0 x86_64 instruction encoder (needed by `cx_lower_x64`) |
| `src/cx_builtin_abi.cx` | 334 | `共享 tape/数据` | M2+ | Target-neutral builtin ABI table/lowering |
| `src/cx_cli_host.cx` | 187 | `切片` | 保持 | L0 host CLI argument & process bridge |
| `src/cx_codegen_arm64.cx` | 8,132 | `M3 删除` | M3 | Legacy native arm64 codegen (replaced by Tape + `cx_lower_a64`) |
| `src/cx_codegen_x86_64.cx` | 18,128 | `M3 删除` | M3 | Legacy native x86_64 codegen (replaced by Tape + `cx_lower_x64`) |
| `src/cx_elf64.cx` | 63 | `切片` | 保持 | L0 ELF64 binary emitter |
| `src/cx_exec_path.src` | 41 | `共享 tape/数据` | M1 | Embedded `.src` runtime source |
| `src/cx_f64_format_runtime.cx` | 161 | `共享 tape/数据` | M1 | Embedded f64 formatting runtime |
| `src/cx_fp_literal.cx` | 388 | `共享 tape/数据` | **M2** | **M2 first-module candidate**: pure FP literal parser/formatter |
| `src/cx_frontend.cx` | 269 | `共享 tape/数据` | M2+ | Frontend glue |
| `src/cx_hostops.cx` | 154 | `切片` | 保持 | L0 host OS primitives |
| `src/cx_inflate.cx` | 247 | `切片` | M0 | L0 RFC 1951 BTYPE=0/1/2 decoder (unpacks `CXSH0001`) |
| `src/cx_libc_gen.cx` | 3,440 | `共享 tape/数据` | M1 | Embedded libc/runtime tables (eliminates 6x duplication) |
| `src/cx_linux_resolver.src` | 832 | `共享 tape/数据` | M1 | Embedded Linux resolver `.src` payload |
| `src/cx_linux_time.src` | 127 | `共享 tape/数据` | M1 | Embedded Linux time `.src` payload |
| `src/cx_lower_a64.cx` | 861 | `切片` | 保持 | L0 Tape -> arm64 AOT lowerer (builds `CXTB` on arm64) |
| `src/cx_lower_x64.cx` | 1,963 | `切片` | 保持 | L0 Tape -> x86_64 AOT lowerer (builds `CXTB` on x86_64) |
| `src/cx_macho.cx` | 430 | `切片` | 保持 | L0 Mach-O emitter + embedded ad-hoc `LC_CODE_SIGNATURE` |
| `src/cx_main.cx` | 5,179 | `切片` | 保持 (瘦身) | L0 entry, `CXSH0001`/`CXTB` loader, CLI dispatch |
| `src/cx_math_runtime.cx` | 232 | `共享 tape/数据` | M1 | Embedded math runtime payload |
| `src/cx_module_io.cx` | 86 | `切片` | 保持 | L0 module file I/O |
| `src/cx_native_a64_preludes.src` | 192 | `共享 tape/数据` | M1 | Embedded arm64 prelude `.src` payload |
| `src/cx_native_x64_preludes.src` | 1,606 | `共享 tape/数据` | M1 | Embedded x86_64 prelude `.src` payload |
| `src/cx_pe64.cx` | 719 | `切片` | 保持 | L0 PE64 emitter + `.pdata` unwind + imports |
| `src/cx_posix_abi_gen.cx` | 797 | `共享 tape/数据` | M1 | Generated POSIX ABI tables |
| `src/cx_shared.cx` | 183 | `切片` | 保持 | L0 shared bootstrap/loader helpers |
| `src/cx_string_literal.cx` | 143 | `共享 tape/数据` | M2+ | Pure string literal parser/unescaper |
| `src/cx_syscalls_gen.cx` | 545 | `共享 tape/数据` | M1 | Generated per-OS syscall number tables |
| `src/cx_tape.cx` | 16 | `切片` | 保持 | L0 Tape core definitions |
| `src/cx_tape_codec.cx` | 1,189 | `切片` | 保持 | L0 Tape binary codec (needed to read Tape modules from `CXSH0001`) |
| `src/cx_tape_codec_main.cx` | 11 | `切片` | 保持 | Standalone codec driver entry |
| `src/cx_tape_front.cx` | 7,868 | `共享 tape/数据` | M2+ | Target-neutral C/CX -> Tape IR frontend (largest L1 Tape module) |
| `src/cx_tape_opset_gen.cx` | 79 | `切片` | 保持 | L0 Tape opset table |
| `src/cx_tape_runtime.src` | 302 | `共享 tape/数据` | M1 | Embedded Tape runtime `.src` payload |
| `src/cx_tape_stdio.tape` | 1,630 | `共享 tape/数据` | M1 | Pre-compiled Tape stdio payload |
| `src/cx_tape_stdio_gen.cx` | 616 | `共享 tape/数据` | M1 | Tape stdio table generator |
| `src/cx_tape_wide_format.cx` | 239 | `共享 tape/数据` | M1 | Embedded wide-format runtime |
| `src/cx_tape_wide_math.cx` | 418 | `共享 tape/数据` | M1 | Embedded wide-math runtime |
| `src/cx_tape_wire.cx` | 474 | `共享 tape/数据` | M2 | Runner-up M2 Tape candidate: pure Tape wire codec |
| `src/cx_trig_reduce.cx` | 61 | `共享 tape/数据` | M1 | Embedded trig range reduction |
| `src/cx_trig_runtime.cx` | 47 | `共享 tape/数据` | M1 | Embedded trig runtime |
| `src/cxmod.c` | 2,895 | `切片` | 保持 | On gcc/clang C-bootstrap seed path (excluded from M2) |
| `src/selfhost-sources.txt` | 11 | `切片` | 保持 | Self-host build manifest |

## M3 Admission Criteria (v0.5.143+ Ruling)

- **Measured ratio**: `(shared_gz_bytes) / (5_slice_removed_native_bytes) <= 0.65`
- **Net APE savings**: `cx.com` net reduction `>= 8 KiB`
- **Compile-time Ir budget**: Callgrind Ir delta `<= +1%`
- **Candidate order**: `M3-1 = src/cx_pe64.cx`, `M3-2 = src/cx_macho.cx`
