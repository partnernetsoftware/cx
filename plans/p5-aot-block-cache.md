# Tape Block-Level AOT Cache Design (v0.5.126)

Status: Revised per `2:cc` review (`review-cc.md`, all 7 items incorporated)
Scope: Module-granular (user / `std` / `pkgs`) machine-code data-file AOT cache for `--via-tape` (D7 / D9)
Non-goals: No third-party linker or `.so`/`.dll` emission on disk; no DWARF/PDB in tape2 (D4).

---

## 0. Problem & Goal

Today (`v0.5.125`), `cx run --via-tape` lowers the entire merged program monolithically (~10x compile time vs legacy: ~16.5 s vs ~1.6 s, measured on candidate `da944256` on the same host as the *tape compile time ratio* of `--via-tape` compiling `cx` itself vs default compile—not a measurement of `0449926f`, and not the D2 self-compile metric) and caches only whole-program Linux executables. Every user script re-lowers the same `std` and `pkgs` code.

**Goal**: Split Tape lowering into **module-level AOT blocks** (`user`, `std`, `pkgs` each as an immutable, page-aligned machine-code data file in the run cache):
1. **Share physical pages, not only files**: `.text` is strictly position-independent with **zero text relocations**. On Linux, `.text` is `mmap`'d directly from the file as `PROT_READ|PROT_EXEC` (`MAP_PRIVATE`), so concurrent processes share the same physical RAM pages and warm start performs zero code copying.
2. **Near-zero warm start**: Warm `cx run --via-tape` skips Tape front-end/lowering, maps verified blocks, fills only the small per-block GOT, and enters `main` (`<= +10 ms` over today's cache hit, G2-f).
3. **Unified D7 multi-platform sink**: One lowering core produces a relocatable block image (`CXTB`); `cx run` loads it via direct file `mmap` (Linux fast path) or an in-memory W^X copy fallback (`noexec`/SELinux, Windows CXIMG1, macOS arm64 `MAP_JIT`).

---

## 1. Block Binary Format (`CXTB` v2)

Every cached block is a single immutable, little-endian, self-contained **data file** (mode `0600`, never `chmod +x`). To support direct file `mmap` on both 4 KiB (x86_64/Linux) and 16 KiB (Apple Silicon / ARM64) hosts, `.text`, `.rodata`, and `.data` file offsets are **16 KiB-aligned** (`0x4000`).

### 1.1 Fixed Header (192 bytes)

| Offset | Size | Field | Description |
|---:|---:|---|---|
| 0 | 4 | `magic` | `"CXTB"` (`0x42545843`) |
| 4 | 2 | `format_ver` | `2` (bump on any incompatible layout change; it is part of every cache key) |
| 6 | 1 | `arch` | `1=x86_64`, `2=arm64` |
| 7 | 1 | `os_abi` | `1=Linux`, `2=Darwin`, `3=Windows` |
| 8 | 4 | `tape_opset` | Tape minor/opset version used to lower this block |
| 12 | 4 | `flags` | Bit 0: `HAS_ENTRY`; Bit 1: `PIC_ZERO_TEXT_RELOC` (both must be `1`); Bit 2: `HOSTED`; reserved bits must be 0 |
| 16 | 8 | `file_size` | Exact total file size in bytes (must equal `fstat.st_size`) |
| 24 | 4 | `text_off` | 16 KiB-aligned offset to `.text` (RX, position-independent, zero text relocs) |
| 28 | 4 | `text_size` | Byte length of `.text` (cap: `<= 64 MiB`, headroom for `cx.com` compiler blocks) |
| 32 | 4 | `rodata_off` | 16 KiB-aligned offset to `.rodata` (R-only strings / constants) |
| 36 | 4 | `rodata_size` | Byte length of `.rodata` (cap: `<= 64 MiB`) |
| 40 | 4 | `data_off` | 16 KiB-aligned offset to initialized `.data` (RW) |
| 44 | 4 | `data_size` | Byte length of `.data` |
| 48 | 4 | `bss_size` | Zero-initialized `.bss` size (RW, not stored in file) |
| 52 | 4 | `got_slots` | Number of 8-byte GOT/import slots in the RW region (each external/data ref goes through GOT) |
| 56 | 4 | `reloc_off` | Offset to relocation table (`RelocEntry[reloc_count]`) |
| 60 | 4 | `reloc_count` | Number of relocations (cap: `<= 1 << 21`) |
| 64 | 4 | `import_off` | Offset to import symbol table (`SymEntry[import_count]`) |
| 68 | 4 | `import_count` | Number of imported symbols (cap: `<= 65536`) |
| 72 | 4 | `export_off` | Offset to export symbol table (`SymEntry[export_count]`) |
| 76 | 4 | `export_count` | Number of exported symbols (cap: `<= 65536`) |
| 80 | 4 | `strtab_off` | Offset to NUL-terminated UTF-8 string table |
| 84 | 4 | `strtab_size` | Byte length of string table (cap: `<= 16 MiB`; last byte must be `0x00`) |
| 88 | 4 | `entry_sym` | Export index of the block entry point (`0xffffffff` when there is no export table; the C-ABI entry is the start of `.text`) |
| 92 | 4 | `reserved` | Must be `0` |
| 96 | 32 | `sha256` | SHA-256 of bytes `[0..96)` concatenated with `[128..file_size)` |
| 128 | 32 | `key_digest` | Binary cache key, included in the content digest |
| 160 | 32 | reserved | Zero on write |

Every writer (`x64_write_cxtb`, `tape_image_cxtb_win`, `darwin_save`) starts the header with `tape_cxtb_begin`, and every loader (`tape_cxtb_load`, `tape_cxtb_load_win`, `dj_read`) checks it with `tape_cxtb_check` before it maps anything. A loader states the one target it runs; an image for another architecture, another OS ABI or another format version, v1 included, is refused by name (`tape_cxtb_refusal`: `magic`, `version`, `target`, `hosted`, `header`, `key`).

A `HOSTED` image makes no system call of its own. Its entry takes a fourth argument, the host call `int64_t (*)(uint64_t op, int64_t a, ... int64_t f)` in the platform C ABI; the low word of `op` is the x86_64 Linux number and the high word the arm64 one, and structures and flags have the x86_64 Linux layout. src/cx_host_call.cx is the Linux side. A loader that passes no host call refuses such an image, and the other way round. Only the compiler's own Tape is built this way (`struct TapeRuntime.hosted`); tools/check-hosted-tape.cx checks it.

The Linux loader's hot path skips a full rehash on a matching non-forced hot index (device, inode, size, mtime seconds and expected key); this is not a claim of per-hit content verification.

### 1.2 Position-Independent Layout & GOT Addressing (Zero Text Relocations)

On Linux and Darwin x86_64, reserve contiguous virtual space per block:

```
[ .text (RX, page-aligned) | .rodata (R, page-aligned) | .data + .bss + GOT (RW, page-aligned) ]
```

Because the relative distance from `.text` to `.rodata` and to the per-block `GOT` is fixed at lowering time:
- **Intra-block branches/calls**: PC-relative (`R_REL32` on x64, `B`/`BL` on arm64) resolved at lowering time (never relocated at load time).
- **Cross-block calls & host/OS FFI**: Blocks may be mapped more than 2 GiB (x64) or 128 MiB (arm64) apart, so cross-block calls **never** use direct `REL32` or `BRANCH26`. Instead, all external calls and data references go through the per-block RW GOT:
  - x86_64: `call [rip + got_slot_disp32]` / `mov reg, [rip + got_slot_disp32]`
  - arm64: `ADRP x9, got_slot; LDR x9, [x9, :lo12:got_slot]; BLR x9` (or per-block veneer)
- **Result**: `.text` has **zero relocations**. On the Linux fast path it can be `mmap`'d directly from the file as `PROT_READ|PROT_EXEC` (`MAP_PRIVATE`), and physical pages are shared across all processes.

Darwin arm64 instead uses one process MAP_JIT arena for text, a separate read-only constant mapping and ordinary RW data/BSS/GOT. Its block context in x28 supplies section bases and cross-block entry/context pairs; preserve x27 for envp. Include the x28 ABI in canonical options for that target only. No MAP_FIXED overlays or linear address assumption. The internal bank and native argument bank in facts/tape-lower-abi.tsv are distinct.

### 1.3 Section Tables

- **Relocation Entry (`RelocEntry`, 16 bytes)**:
  - `uint32_t offset`: byte offset within `src_sec`
  - `uint8_t src_sec`: explicit source section (`2=.data`, `4=GOT`; `0=.text` and `1=.rodata` are **forbidden** and rejected by the loader)
  - `uint8_t target_sec`: `0=.text`, `1=.rodata`, `2=.data`, `3=.bss`, `4=IMPORT`
  - `uint16_t type`: `1 = R_ABS64` (64-bit absolute pointer written into `.data` or `GOT`)
  - `uint32_t sym_idx`: index into `import` table when `target_sec == 4`, else `0`
  - `int32_t addend`: signed addend in bytes

- **Symbol Entry (`SymEntry`, 16 bytes)**:
  - `uint32_t name_off`: offset into `strtab`
  - `uint32_t value`: section-relative byte offset (exports) or `0` (imports)
  - `uint16_t sec`: `0=.text`, `1=.rodata`, `2=.data`, `3=.bss`, `4=HOST_FFI`, `5=OS_FFI`
  - `uint16_t flags`: visibility / ABI tag (`0=Tape ABI`, `1=C ABI`)
  - `uint32_t dep_idx`: for imports, index into dependency block list (`0xffff` = host/OS FFI)

### 1.4 Structural Validation (Fail-Closed)

Before allocating or mapping any executable memory, the loader verifies:
1. `file_size >= 192`, `magic == "CXTB"`, `format_ver == 2`, `arch` and `os_abi` name the current host, `flags` is `3`, or `7` when the loader passes a host call, `reserved == 0`.
2. `text_off`, `rodata_off`, `data_off` are 16 KiB-aligned; every `(off, size)` range is non-overlapping and strictly within `[192, file_size]` (overflow-safe `off <= file_size && size <= file_size - off`).
3. `strtab_size > 0 && strtab[strtab_size - 1] == '\0'`; all `name_off < strtab_size`.
4. Every `RelocEntry` has `src_sec == 2 || src_sec == 4` (zero `.text`/`.rodata` relocations) and `offset + 8` stays strictly inside its source section.
5. `sha256` over `[0..96) || [128..file_size)` matches header `sha256` byte-for-byte.

---

## 2. Cache Key Specification

Each block's cache key is a 64-hex-char SHA-256 digest computed over a canonical, length-prefixed byte stream:

```
key = SHA256(
    "CXTB-KEY-v2\0"
  || u32(tape_ver) || u32(tape_opset)
  || lp_str(target_triple)          // e.g. "lnx/x86_64"
  || lp_str(cx_version_and_build)   // e.g. "v0.5.126+<g3_self_sha256>"
  || lp_str(codegen_opts_canonical) // sorted flags affecting lowering
  || u32(dep_count)
  || for each dep sorted by module name:
       lp_str(dep.name) || dep.block_key[32]
  || u64(tape_bytes_len) || tape_bytes
)
```

- **Storage path**: `$CX_CACHE_DIR/blocks/<key[0..2]>/<key>.cxtb` (default `$XDG_CACHE_HOME/cx` or `$HOME/.cache/cx`).
- **Automatic invalidation**:
  - Upgrading `cx.com` changes `cx_version_and_build` -> automatic cache miss.
  - Changing any `std`/`pkgs` module changes its `dep.block_key`, cascading only to dependent blocks while unrelated blocks stay warm.
  - Changing lowering options changes `codegen_opts_canonical`.

---

## 3. Threat Model, Integrity Verification & W^X Load Flow

### 3.1 Threat Model & TOCTOU Prevention

- **In scope**: Disk corruption, torn/partial writes, accidental modification, and cross-user tampering in shared directories.
- **Out of scope**: A same-user attacker who already has write access to the user's cache directory (they already own the account). Cross-user isolation is enforced via `0700` directory permissions, `0600` file permissions, `O_NOFOLLOW`, and `fstat` `st_uid == geteuid()`.
- **Verify what you execute (no TOCTOU)**:
  - On the **copy fallback path** (`noexec`/SELinux, Windows, macOS), the loader reads the file into a **private** memory buffer, computes SHA-256 over that private buffer, and then copies/executes from that exact same private buffer (never hashing a shared mapping and then re-reading the file).
  - On the **Linux direct-`mmap` fast path**, cached `.cxtb` files are strictly immutable (written to temp + `fsync` + atomic `rename`, never modified in place). The loader opens with `O_RDONLY | O_NOFOLLOW`, checks `fstat` ownership/mode, hashes the opened `fd` contents, and maps from that same `fd`.

### 3.2 Three-Protection Load Flow (RX / R / RW)

1. **Directory & ownership check**: Verify cache root and `blocks/` are owned by `geteuid()`, mode `0700`, not symlinks. Open `<key>.cxtb` with `O_RDONLY | O_NOFOLLOW`; `fstat()` confirms regular file, `st_uid == geteuid()`, `(st_mode & 0077) == 0`.
2. **Integrity & structural check**: Run Section 1.4 validation + SHA-256 verification. On **any** mismatch: log diagnostic, unlink corrupt entry (if owned), and fall back to fresh lowering.
3. **Dependency graph resolution**: Recursively load/compile all imported `std` / `pkgs` blocks into a `BlockSet` (deduplicated by `key`, cycle-checked).
4. **Three-protection mapping**:
   - Reserve contiguous virtual space for the linear layout only. For target 6 use Section 1.2's separate mappings.
   - **Fast path (Linux)**:
     - `.text`: `mmap(base + text_va, text_len, PROT_READ|PROT_EXEC, MAP_PRIVATE|MAP_FIXED, fd, text_off)` -> **RX, zero copy, shared physical pages**.
     - `.rodata`: `mmap(base + ro_va, ro_len, PROT_READ, MAP_PRIVATE|MAP_FIXED, fd, rodata_off)` -> **R only** (matches PE `.rdata`, minimizes gadget surface).
     - `.data` + `.bss` + `GOT`: anonymous `PROT_READ|PROT_WRITE` (`MAP_PRIVATE|MAP_ANON|MAP_FIXED`), copy `.data`, zero `.bss` and `GOT`.
   - **Copy fallback** (if `mmap` RX fails with `EACCES`/`EPERM` on `noexec` or SELinux, or on Windows/macOS):
     - Allocate RW pages, copy verified private buffer's `.text` and `.rodata`, transition `.text` to **RX** and `.rodata` to **R only** via `mprotect`/`VirtualProtect`/`pthread_jit_write_protect_np` (never `RWX`).
5. **GOT & `.data` relocation**:
   - Build an O(1) open-addressed export hash table across all loaded blocks + host/OS FFI table (D8).
   - Apply all `RelocEntry` patches (strictly in `.data` and `GOT`).
6. **Entry invocation**: Jump to `entry_sym` of the root user block with standard Tape `(argc, argv, envp)`.

---

## 4. Three-Platform Sink Roadmap (D7 / D9)

| Milestone | Target | Primary Sink | Fallback / Notes |
|---|---|---|---|
| **v0.5.126** | **Linux x86_64** | Direct file `mmap`: `.text` RX (shared pages), `.rodata` R, `.data`/GOT RW | Automatic copy fallback on `noexec` / SELinux `execmem` denials. |
| **v0.5.127** | **Windows x64** | Reuse `v0.5.124` CXIMG1 in-process loader: `VirtualAlloc(PAGE_READWRITE)` -> copy verified private buffer -> `VirtualProtect` (`.text` `PAGE_EXECUTE_READ`, `.rodata` `PAGE_READONLY`) + `RtlAddFunctionTable` (`.pdata`) | Strictly **zero DLL/EXE written to disk** (D9); `.cxtb` is a pure data file. |
| **v0.5.127** | **macOS arm64** | One `MAP_PRIVATE\|MAP_ANON\|MAP_JIT` mapping. With per-thread protection, bracket the copy with `pthread_jit_write_protect_np(0)` and `(1)`. Otherwise map RW, copy, then require `mprotect` RX. Invalidate the instruction cache before entry in either case. | Mapping or permission failure refuses execution. No unprotected RWX fallback. |

The current ad-hoc Darwin host does not use Hardened Runtime. Enabling Hardened Runtime requires com.apple.security.cs.allow-jit. Refuse block execution when JIT capability is absent; test this failure without falling back to a disk executable. Report arm64 block vs default timing separately.

(`cx build` continues to use the same lowering IR/image to emit standalone ELF / PE / Mach-O executables.)

---

## 5. Mandatory Gate Checklist

Every gate below is written in `.cx` under `tools/` and registered in `facts/prepush-gates.tsv` (90 s ceiling per command):

1. **Physical page sharing (`tape-block-share`)**:
   - Launch two concurrent processes executing programs that share a `std` block.
   - Inspect `/proc/self/smaps` (`Shared_Clean > 0`) or `/proc/self/pagemap` to prove both processes share the same physical pages for `.text`.
2. **`noexec` / `execmem` fallback (`tape-block-noexec`)**:
   - Point `CX_CACHE_DIR` at a `noexec` mount (or simulated `EPERM` hook in test mode) -> assert automatic fallback to private-buffer copy path succeeds with identical output.
3. **Corruption & tamper rejection (`tape-block-corrupt`)**:
   - Flip 1 byte in `.text`, `.rodata`, `header`, and `sha256`; truncate file; inject `src_sec == 0` (`.text` reloc) or out-of-bounds `reloc.offset`.
   - Assert loader refuses with non-zero diagnostic (never executes tampered bytes) and falls back cleanly to re-lower + atomic overwrite.
4. **Atomic concurrent writes (`tape-block-race`)**:
   - Spawn `N=8` concurrent `cx run --via-tape` workers targeting the same cold cache key.
   - Writers write to `<key>.tmp.<pid>.<rand>`, `fsync`, and `rename()` atomically into `<key>.cxtb`.
   - Assert 8/8 workers succeed with identical stdout and zero partial-read failures.
5. **Cross-user `0700` isolation (`tape-block-perm`)**:
   - Verify cache dir created with `0700`, block files with `0600`.
   - Negative test: `0777` cache dir or symlinked `.cxtb` -> loader refuses to map and falls back safely.
6. **Capacity cap & safe eviction (`tape-block-evict`)**:
   - Default cap `256 MiB` (configurable via `CX_CACHE_MAX_MB` for testing).
   - **Never rely on `atime`** (`noatime`/`relatime` mounts): touch `mtime` (`utimensat`) on use or maintain a compact LRU index.
   - **Never evict an in-flight mapped block**: hold a shared `flock` (or active lock file) while loading/mapping; evictor skips locked entries and trims unlocked oldest-`mtime` blocks to `<= 80%` of cap.
7. **Version upgrade invalidation (`tape-block-version`)**:
   - Simulate bumped `cx_version_and_build` or `tape_opset` -> assert cache miss, new key created, old block never executed.
8. **G2-f three-tier timing (`tape-block-perf`)**:
   - Measure **cold** (`<= 2.0x` full compile), **half-warm** (`std`/`pkgs` cached, user module changed: `<= 50%` of cold), and **warm** (`<= +10 ms` over today's cache hit).
9. **Tri-parity (`tape-tri-parity`)**:
   - Assert byte-identical stdout and exit code across: (a) in-memory block cache (`cx run --via-tape`), (b) standalone AOT (`cx build --via-tape`), and (c) default legacy backend, on conform + real-user corpus.
   - Under the D8 plan, run defaults to system libraries and build to own libc; verify both policies with actual binding receipts. These are planned defaults, not current coverage.

---

## 6. Constraints for Future Self-Hosting of `cx.com`

To allow `cx.com` to evolve in the future into **"1 shared compiler Tape + 5 tiny native bootstrap slices"** sharing the exact same `CXTB` block format, W^X loader, and run cache with user programs, `std`, and `pkgs`, the v0.5.126 format and loader must accommodate compiler-scale blocks from day one (without changing the current v0.5.126/v0.5.127 schedule):

1. **Capacity Ceilings (2x+ Headroom)**:
   - Single-block `.text` and `.rodata` caps: **`64 MiB`** (current compiler binary is ~2 MiB per target; >10x headroom).
   - Default cache size cap (`256 MiB`) accommodates pinned compiler blocks (~5-15 MiB) alongside `std`, `pkgs`, and user blocks; compiler blocks use a `PINNED` quota so user-program churn cannot evict the active compiler.
2. **Symbol Table & Relocation Scale**:
   - `import_count` / `export_count` ceiling: `65,536` per block (`uint32_t` indices); `reloc_count` ceiling: `2,097,152` (`1 << 21`); `strtab_size` ceiling: `16 MiB`.
   - Cross-block symbol resolution uses an **O(1) open-addressed hash table**, keeping link time for compiler-scale symbol graphs (`> 3,000` exports, `> 20,000` GOT/data relocs) under `2 ms`.
   - All cross-block calls go through GOT, so large compiler blocks (>1 MiB) never hit PC-relative range limits.
3. **Bootstrap & Load Order**:
   - The tiny native bootstrap slice in `cx.com` carries only: minimal OS I/O & W^X primitives, SHA-256, the `CXTB` loader, and the host Tape lowerer.
   - On startup: bootstrap computes the cache key of the bundled compiler Tape -> if warm, verifies SHA-256 and directly `mmap`s the compiler `CXTB` blocks RX (zero copy, shared physical pages across concurrent `cx` invocations) -> enters the compiler. If cold, lowers the bundled compiler Tape into `CXTB` blocks (atomic `rename`) and loads them via the exact same path.
4. **Latency Targets (Informational Targets, Not v0.5.126 Gates)**:
   - Today (`v0.5.125`), `--via-tape` compiling `cx` itself is ~10x the default compile (~16.5 s vs ~1.6 s, `2:ompcdx2` same-host measurement on candidate `da944256`; this is the *tape compile time ratio* of `--via-tape` compiling `cx` itself vs default compile—not a measurement of `0449926f`, and not the D2 self-compile metric).
   - Long-term **targets** (recorded in the target column of the `tape compile time ratio` metric, not blocking gates in v0.5.126):
     - Cold compiler AOT lowering on first invocation after install/upgrade: **target `<= 1.5 s`** (via modular compiler blocks + lazy lowering of non-host backends).
     - Warm compiler startup (direct `mmap` RX of cached compiler `CXTB` blocks): **target `<= 5 ms`**.
