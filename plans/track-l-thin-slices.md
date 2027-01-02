# Track L: thin OS slices, one compiler in the shared section (`plans/track-l-thin-slices.md`, r3)

Status: approved design. On 2026-12-21 the owner approved the direction (the compiler moves into the shared
section and each slice shrinks to its OS interface) and 2:cc ruled on the six questions in section 11.
Nothing in sections 3 to 9 ships today unless the text says "today". Code is cited by symbol, not by line.

Numbers marked *measured* come from one shared lnx/x86_64 host (Skylake VM, 16 vCPU, no SHA-NI). Section 9.1
holds the S0 baseline with its method; numbers marked *est.* are estimates.

## 0. What this is for, and where it stands

The purpose is one place for each thing: shared logic, reuse, a clear boundary, so that a correction or a faster code pattern is
made once and reaches every platform. A smaller `cx.com` only follows from it. The work is judged by four counts, first these and
the bytes last. A step that only saves bytes is not taken.

| Count | At `9566be26`, 2026-12-31 | Reads the running system | Reads the target | Goal |
|---|---:|---:|---:|---|
| `#if` on a system or processor in `src/` | 14 in 3 files | 14 | 0 | none on the running system in the shared part |
| Decisions on a system at run time | 53 in 2 files | 21 (`cx_cli_native_windows`) | 32 (`is_win`) | only on the target |
| Host interfaces side by side | 3, 402 places | 402 | 0 | 1, with a version |
| Shared files that a new platform changes | 3, with 37 places | 0 | 37 | none |

So v0.5.166 has 35 places to move behind the host interface: 14 and 21. The 32 and the 37 ask for the target and may stay in the shared part; the goal
for the 37 is one table of targets instead of names in three files.

The three host interfaces of today:

| Interface | Functions | Places | Where |
|---|---:|---:|---|
| `cli_host_*` | 8 | 36 | `cx_cli_host.cx` 16, `cx_main.cx` 11, `cx_run_cache.cx` 8, `cx_tape_codec.cx` 1 |
| `cx_host_*` | 7 | 18 | `cx_main.cx` 11, `cx_l0_a64.cx` 2, `cx_hostops.cx` 2, `cx_host_call.cx`, `cx_l0_lnx.cx` and `cx_l0_x64.cx` 1 each |
| `l0_*` | 73 | 348 | `cx_l0_core.cx` 276, `cx_l0_lnx.cx` 64, `cx_l0_a64.cx` 4, `cx_l0_x64.cx` 4 |

None of them has a version number that the other side can read.

The old back ends left the product with v0.5.159, so stage S6 is done. The figures of sections 2, 4, 6 and 9.1 compare with them or
include them; they are measured again before they decide anything. Versions: `prd.md`, section 3 (v0.5.166 for both Linux
architectures from one Tape, v0.5.168 for macOS and Windows, v0.6 for the product).

## 1. Scope and standing rulings

- No new size gates: no `facts/size-thin.tsv`, no per-release byte ceiling, no new size ratchet. Existing
  `facts/size-baseline.tsv` attribution is unchanged. Slice and shared sizes are reported.
- Cold start is measured and reported, with no threshold.
- Warm start (startup of `cx -run` on an empty `main`, and self-compile R4) must not be slower than the
  native slice, same host, paired. Tolerance: at most 1.05 on instructions and on paired wall clock
  (section 11).
- **When an image is hashed.** Every CXTB image is hashed in full with SHA-256 before it runs for the first time, and again whenever it is not the file that was
  hashed: the stamp beside it holds device, inode, size, both times, the key and the digest of the last full check, and a start may rely on it only when all of
  them agree. No stamp is written for a file that changed less than two seconds ago, and none where the system gives no such identity; there every start hashes.
  `CX_CACHE_VERIFY=full` hashes at every start. This finds accidental damage. It is no defence against the same user or root, who can write a new digest too, and it
  does not see damage by the disk that leaves the identity as it was; the switch does. Ruled on 2026-12-21 for L0, written here on 2027-01-02: this line said "before
  every execution", which costs 28 ms for an image of 4.3 MB where a start takes 4 ms. The digest in the stamp and the two seconds are new and are made in step 3
  of section 9.2.
- All six targets keep self-host fixed points, native parity, signing and PE hygiene.
- Milestones report; they do not block releases.

## 2. Where Track L stands

M0 to M3 are done; `facts/thin-slice-milestones.tsv` holds the evidence. They delivered the `CXSH0001`
shared tail, the CXTB cache path on all five shipped slices, and `cx_pe64` as a shared Tape module
(-44,944 B). The result is about 2% of `cx.com` shared.

| Part of the v0.5.146 `cx.com` (unsigned 5,325,344 B) | Bytes | Share |
|---|---:|---:|
| win/x86_64 slice (PE, uncompressed) | 2,677,760 | 50% |
| osx/arm64 slice (gzip) | 647,714 | 12% |
| osx/x86_64 slice (gzip) | 627,236 | 12% |
| lnx/arm64 slice (gzip) | 613,430 | 12% |
| lnx/x86_64 slice (gzip) | 605,100 | 11% |
| `CXSH0001` shared tail | 149,968 | 2% |

The cause is structural: every slice is still a complete compiler, and moving one leaf module at a time
leaves the rest in place five times. r3 therefore replaces per-module migration with a tier split.
`win/arm64` is built and tested as before and is not a shipped slice.

## 3. Architecture

A slice is a small per-OS/arch kernel (L0). It finds the shared section, verifies it, and turns the compiler
stored there into running host code. The compiler exists once, as Tape. On first use the Tape is lowered to
host code and stored as verified CXTB images in the user cache; later runs map the images, check their
SHA-256 and enter.

| Tier | Contents | Location |
|---|---|---|
| **L0** kernel | process entry, OS calls, `CXSH0001` reader, inflate, SHA-256, CXTB map/relocate, cache paths | each slice |
| **L1** releaser | Tape codec and the host lowerer | shared, pre-lowered image per target (section 6) |
| **L2a** driver block | CLI dispatch, version, run-cache lookup | shared Tape; mapped on every invocation |
| **L2b** compile blocks | preprocessor, front end, Tape front end, host image writer, generated tables | shared Tape |
| **L2 data** | runtime sources for user programs | shared, compressed |
| **L3** cold blocks | non-host lowerer and writers, wasm32, `pkg`, `test`; the legacy codegens until they retire | shared Tape; lowered on first use |

### 3.1 Assignment of `src/` and `cli/` (47 entries in `src/`)

| Tier | Files |
|---|---|
| **L0** (behaviour twins; L0 itself is new code) | `cx_hostops.cx`, `cx_inflate.cx`, `cx_shared.cx`, `cx_exec_path.src`; the CXTB loaders `tape_cxtb_load` (`cx_lower_x64.cx`) and `tape_cxtb_load_win` (`cx_tape_codec.cx`); host parts of `cx_cli_host.cx` and `cx_main.cx` |
| **L1** | `cx_tape_codec.cx`, `cx_tape_opset_gen.cx`, `cx_lower_x64.cx` or `cx_lower_a64.cx`, `cx_asm_x86_64.cx` or `cx_asm_arm64.cx` + `cx_asm_arm64_buf.cx` |
| **L2a** | driver part of `cx_main.cx`, `cli/cx_cli.cx`, `cli/cx_commands.cx`, `cx_module_io.cx`, `cx_limits.cx` |
| **L2b** | the rest of `cx_main.cx`, `cxmod.c`, `cx_tape_front.cx`, `cx_tape.cx`, `cx_frontend.cx`, `cx_fp_literal.cx`, `cx_string_literal.cx`, `cx_abi_return.cx`, `cx_abi_call.cx`, `cx_builtin_abi.cx`, `cx_syscalls_gen.cx`, `cx_posix_abi_gen.cx`, `cx_pe64_rets_gen.cx`, `cx_tape_stdio_gen.cx`, the host's image writer |
| **L2 data** | `cx_libc_gen.cx`, `cx_tape_stdio.tape`, `cx_tape_runtime.src`, `cx_linux_resolver.src`, `cx_linux_time.src`, `cx_native_x64_preludes.src`, `cx_tape_heap.src`, `cx_arm_math_runtime.cx`, `cx_arm_trig_runtime.cx` |
| **L3** | the non-host lowerer and encoders, the non-host writers among `cx_elf64.cx`, `cx_macho.cx`, `cx_pe64.cx`; `cx_lower_wasm32.cx`, `cx_embed.cx`, `cx_tape_wire.cx`, `cli/cx_pkg.cx`, `cli/cx_test.cx` |
| **L3 until retired** | `cx_codegen_x86_64.cx`, `cx_codegen_arm64.cx` (about 41% of the compiler's Tape, *measured*, +/-5 points) |
| **Not shipped** | `cx_tape_codec_main.cx`, `selfhost-sources.txt` |

Splits this requires:

- `cx_main.cx` mixes driver, preprocessor, run cache, Darwin JIT and the module cache. Its host `#if` blocks
  become run-time host queries, or move to L0.
- `cx_lower_x64.cx` holds the lowering core, the ELF, Mach-O, PE and CXTB sinks and the CXTB loader. L1 needs
  the core and the CXTB sink only.
- `cxmod.c` is a generated projection from `unisacc` (`compiler/README.md`). Changes go upstream.

## 4. Four constraints on the design

1. **The first prototype exists.** `tools/check-l-self-aot.cx` compiles the compiler to one Tape, lowers it to
   one CXTB image, enters it and reproduces the native compiler's output byte for byte, with negative controls
   for a wrong key, a damaged image and an image that never enters. It covers lnx/x86_64 only. S1 extends it.
2. **Tape is not host-independent today.** The front end chooses `char` signedness, `wchar_t` and `long double`
   by target (`fe_plain_char`, `fe_wchar_type`, `fe_long_double`), and `struct TapeRuntime` carries `arm64`,
   `darwin` and `win`. The runtime inside a Tape contains OS code. One Tape per target would be about
   5 x 1.5 MB compressed, larger than today's file. One shared compiler needs the hosted profile (section 5).
3. **Today's shared modules are leaves.** `cx_fp_literal` and `cx_pe64` take one request pointer, use private
   libc shims and make no host calls. A shared compiler that calls the host is new work.
4. **A single whole-compiler image misses the warm rule.** *Measured* (section 9.1): self-compile 1.24
   times the native compiler's instructions on lnx/x86_64 and 1.76 times on lnx/arm64, and about 40 ms to load
   and hash 5.3 MB with scalar SHA-256, against 1.3 ms for a cached native `-run`. Blocks
   (section 7) address the second; Tape code quality (S4) addresses the first.

| Whole compiler at `953c71b1`, lnx/x86_64, *measured* | Value |
|---|---:|
| Text Tape | 18,772,584 B (gzip -9: 1,544,271 B) |
| CXTB image | 5,296,716 B |
| Same compiler from the default backend | 2,821,672 B |
| Sources to Tape | 2.05 to 3.01 s |
| Tape to CXTB | 0.97 to 1.18 s |

## 5. Hosted Tape profile and the L0 interface

**Hosted profile.** The compiler's own Tape is compiled for a profile, not for an OS: LP64, fixed `char`
signedness, no `long double` and no host `#if` in L1/L2 sources, and all OS access through one call
`cx_host(op, a0..a5)` returning a 64-bit value or `-errno` (Linux numbering). The Linux Tape runtime already
funnels its system calls through one label, `__tape_linux_call`; the profile replaces that funnel. libc
(allocation, stdio, formatting, strings) stays in shared Tape. L0 passes the host vector at entry, so shared
images still have no imports and the CXTB format does not change for this. User-program targets are unaffected.

**Host vector.** Extends `CxHostOps` in `cx_hostops.cx`, which has a magic, a version and a validator and is
used only by `tools/check-hostops.cx` today. Changes within a major version are additive; a mismatch is refused.

| Group | Operations |
|---|---|
| Identity | host OS, architecture, page size, CPU feature bits; `self_path`; `uid` |
| Files | `open`, `close`, `read`, `write`, `seek`, `stat`, `fstat`, `mkdir`, `unlink`, `rmdir`, `rename`, `chmod`, `fsync`, `readdir`, `isatty` |
| Process | `exit`, `spawn`, `wait` with timeout, `kill`, `pipe`, `getpid` |
| Memory | `map_anon`, `unmap`, `map_file_ro`, `seal_exec`, `jit_write`, `icache_flush`, `unwind_add`, `unwind_del` |
| Other | `clock_ns`, `sleep`, `random`, `stack_limit`; the environment is passed at entry |

About 34 operations. Structures have one fixed layout on every host, open flags use the neutral `CX_O_*`
values, and paths are UTF-8 (`plans/win-utf8-argv.md`). The Tape-built compiler uses 32 distinct Linux system
calls today (*measured*). The vector must also cover what the safe-delete rules need (directory handles,
no-follow opens, file identity; `plans/p7-safedel-under.md`). A path-only file group would weaken them.

**Authoring L0.** L0 is written first in freestanding C to fix behaviour. It is then replaced routine by
routine with machine code emitted by a generator through the existing `cx_asm_*` encoders, each with a
byte-for-byte differential test against its C twin. No text assembler is needed, so Track C
(`plans/asm-and-builtins.md`) stays closed.

| L0, *est.* +/-50% | Hand-squeezed | First C version |
|---|---:|---:|
| lnx/x86_64 | 8 to 14 KB | 30 to 50 KB |
| lnx/arm64 | 10 to 16 KB | 35 to 55 KB |
| osx/x86_64 | 14 to 22 KB | 40 to 60 KB |
| osx/arm64 (50 to 66 KB file: 16 KB segments, signature) | 14 to 22 KB | 40 to 60 KB |
| win/x86_64 (stored uncompressed) | 28 to 45 KB | 60 to 90 KB |

## 6. Bringing up L1

L0 has to turn L1 into host code without containing a compiler.

| Option | Slice holds | `cx.com`, *est.* (now / legacy codegens gone) | Cold start, *est.* | Main cost |
|---|---|---:|---:|---|
| Today | whole compiler | 5.33 MB | none | |
| **B2** native L1 in each slice | L0 + 300 to 400 KB | 2.3 / 1.7 MB | 1.2 to 1.6 s | the slice is still part of a compiler |
| **B2s** L1 as a pre-lowered image per target, in the shared section | L0 | 2.1 / 1.5 MB | about the same as B2 | five native images in the shared section |
| **B1** Tape interpreter in L0 | L0 + 6 to 12 KB | 1.7 / 1.1 MB | 3 to 7 s | a second execution semantics on two architectures |
| **B5** whole compiler pre-lowered, no Tape | L0 | 6.6 MB | about 0.1 s | larger than today, because lowering differs per OS |

**Choice: B2s.** The slice is a pure OS interface from the first version, L1 is compressed on Windows too, and
the L1 images can be checked by cross-lowering (F3, section 8). B1 is decided at S5 on three measured criteria:
interpreter at most 12 KB per slice, cold start at most 5 s on the reference host, and an L1 image identical to
the native lowerer's.

## 7. Cache

- **Unit.** One image per block, so that `cx --version` or a cached `cx run` maps only L2a (target 200 KB).
  When an image is hashed in full is ruled in section 1.
- **Key.** SHA-256 over a version tag, block name, hash of the block's Tape, hash of the L1 Tape, `arch_os`,
  CXTB format version, Tape opset, host-vector major version and lowering flags. Not the hash of `cx.com`:
  signing changes those bytes. Not the CPU model: optional instructions are chosen at run time.
- **Location.** The directory of the unpacked slice, then `CX_CACHE_DIR`, `XDG_CACHE_HOME/cx`,
  `HOME/.cache/cx` with the owner and mode check of `m2_fp_dir_safe`; on Windows `%LOCALAPPDATA%\cx`.
  `cx --install` releases at install time, so read-only installs start warm.
- **Install.** Write a temporary name, `fsync`, `rename`. Lowering is deterministic, so concurrent writers
  produce the same bytes. An advisory lock with a bounded wait keeps parallel first runs from all lowering.
- **Hashing.** Section 1 says when. When an image is hashed, the bytes hashed are the ones that will execute. Hashing a private file mapping in place saves a copy but
  leaves the window described in section 7.1; hardware SHA-256 is used where present. The hot-index path of
  `tape_cxtb_load`, which skips the hash, is never used for compiler blocks.
- **Pruning.** Images take a name the launcher's existing prune covers. Today `cxtb-*.bin` files are never removed.

When the normal path is unavailable, `cx` steps down and says so once on stderr:

1. map the verified cached image;
2. lower, install, map;
3. no writable directory: lower into anonymous memory on each run, and name `CX_CACHE_DIR`;
4. no executable anonymous memory (SELinux `execmem`, Windows ACG, macOS hardened runtime without `allow-jit`):
   write a real executable image and let the OS load it (`execve`, or `SEC_IMAGE` on Windows; the latter is new);
5. neither: fail with a named diagnostic. No fat native slice is kept for such hosts.

### 7.1 Mapping per OS

| OS | Mapping | Constraint |
|---|---|---|
| Linux | anonymous RW map, read, verify, `mprotect` RX; or private file map, verify, `mprotect` RX | the file map saves a copy but can observe a later write by the same user; same-user writers are outside the threat model (`plans/p5-aot-block-cache.md`) |
| macOS arm64 | `MAP_JIT`: read, verify, copy, write-protect, flush the instruction cache | avoids the first-execution check on new Mach-O files |
| macOS x86_64 | map, verify, `mprotect` RX | |
| Windows | `VirtualAlloc` RW, read, verify, `VirtualProtect` RX, flush | ACG blocks this path: named refusal (section 9.2). The hosted image has no function table yet, see section 9.2 |

## 8. Proof and gates

Tiering is packaging, not a fork. The same sources keep building as one monolithic native compiler with a
libc-backed host vector: that is the seed build, the debug build and the CI oracle.

| Check | Definition |
|---|---|
| F1 | Tape of L1/L2/L3 from stage 2 equals stage 3, and is identical on every host |
| F2 | the image lowered by stage-2 L1 equals the one lowered by stage-3 L1, per target |
| F3 | the image for target X lowered on host Y equals the one lowered on X |
| F4 | each L0 routine matches its C twin byte for byte |
| F5 | tiered and monolithic `cx` give identical output on the self-compile and the conformance corpus |

F1 to F5 are added to the existing gates. The per-target `g2 == g3` checks stay until 2:cc rules otherwise.
`l-self-aot` grows into the main check. `tape-selfhost`, the `TAPE_BUILD` ratchets and `tape-build-ir` are
unchanged while the legacy backends exist; when those retire, the ratchets lose their denominator and are
re-anchored to absolute budgets in the same release. `check-thin-slice` stays report-only.

Required negative controls: a flipped byte in a cached image and in every shared block; a wrong key; a
truncated or empty cache file; a read-only, missing or `noexec` cache; eight concurrent first runs; an image
from another version; a host-vector or opset mismatch; proof that the hash-skipping path was not taken; and a
slice that contains front-end symbols.

## 9. Stages

Everything before S7 is built by tools behind a flag into a side artifact. `cx.com` and the release train do
not change. T-numbers are the dispatch names for the same work.

| Stage | Content | Exit criterion |
|---|---|---|
| **S0** (done, section 9.1) | `l-self-aot` numbers recorded with instruction counts and n >= 5 paired runs; lnx/arm64 added | figures for both Linux architectures |
| **T0** (first half of S3) | design and lnx/x86_64 prototype of the hosted profile | measured prototype; review by 2:cc |
| **S1 / T1** | lnx/x86_64 thin ELF: L0 in C, L1 as a shared image, L2 as one block, cache steps 1 to 3 | self-compile equal to the oracle (F5); the cache negative controls pass |
| **S2** | blocks, hardware SHA-256 in L0, prunable names | startup within the tolerance of section 1 on a SHA-NI host; scalar hosts reported |
| **S3** | hosted profile complete: one Tape for both Linux architectures | F1 on two architectures; no host `#if` in L1/L2 |
| **S4** | Tape code quality on the compiler itself (parallel track) | self-compile ratio within tolerance on both Linux architectures |
| **S5** | macOS and Windows L0 in C; five-slice side artifact; cache step 4 on Windows | F1 to F3 and F5 on all five slices; antivirus behaviour recorded; B1 decided |
| **S6** | legacy backends leave the product, if approved | ratchets re-anchored in the same release |
| **S7** | tiered `cx.com` ships | the rules of section 1 on all five slices; six-target receipts |
| **S8** | L0 squeezed routine by routine; B1 if chosen | F4 per routine |

S0 to S3 need only Linux runners. No stage is tied to a release number: the effort of S4 is unknown.

### Apple silicon reservation evidence

The P0 r2 probe used the linker's ordinary ad hoc signature, without re-signing
or a JIT entitlement. Both native runs passed all seven trials, including three
address-checked SIGBUS results (rc 90), 100 pairs, 200 images and 400 sentinel
publications:

- macos-15, build 24H241, run 53263443530: `supported=0 mode=mprotect`.
- Physical M4, macOS 26.5.1 build 25F80, issue 197 comment 8301472878:
  `supported=1 mode=thread` (reported by the hardware operator).

These results cover the probe, not the launcher. Before release repeat the
actual `--mac-arm64` launcher gate on physical Apple silicon as well as CI.
Only text uses MAP_JIT. The suffix is ordinary memory at its required address;
an adjacent hint is not a substitute. Both modes rehash and copy on every
launch, restore execute permission before cache invalidation and fail closed
on denial. No executable file fallback.

### 9.1 S0 baseline

Workload: the compiler builds itself, `-O2`, for its own architecture. Every run was checked byte for byte
against the native compiler's output. "Hosted" is the T0b image that T1 starts from (one Tape for both
architectures); "ordinary" is a CXTB image with its own system calls. lnx/arm64 has no loadable image before
T0b, so only lnx/x86_64 has figures on both trees.

| Tree, architecture, image | Native instructions | Image instructions | Ratio | Ratio without load | Paired wall clock: median (range), n |
|---|---:|---:|---:|---:|---|
| `953c71b1`, x86_64, ordinary | 21,594,417,412 | 26,822,613,412 | 1.242 | not measured | 1.172 (0.973 to 1.212), 5 |
| T0b, x86_64, ordinary | 21,675,123,587 | 26,930,405,885 | 1.242 | 1.226 | 1.174 (1.119 to 1.373), 10 |
| T0b, x86_64, hosted | 21,675,123,587 | 26,971,921,025 | 1.244 | 1.228 | 1.155 (1.011 to 1.242), 10 |
| T0b, arm64, ordinary | 15,106,463,675 | 26,652,458,937 | 1.764 | 1.605 | 1.547 (1.457 to 1.584), 5, QEMU |
| T0b, arm64, hosted | 15,106,463,675 | 26,652,778,688 | 1.764 | 1.605 | 1.546 (1.480 to 1.599), 5, QEMU |

| Load and start, hosted image | x86_64 | arm64 (QEMU) |
|---|---:|---:|
| Load instructions, SHA-256 check included | 358,614,835 | 2,410,346,328 |
| Load time, median of 5 | 42.3 ms | 1,180 ms |
| `cx -run` of an empty `main`, cached: native / image, median of 20 | 1.3 / 46.6 ms | not measured |
| The same, first run of the source | 5.0 / 49.5 ms | not measured |

- **Method.** Guest instructions from a QEMU 7.2 user-mode counting plugin, which gives 2,004 on a loop of
  2,004 instructions and the same total on a repeated arm64 run. Callgrind agrees within 0.1% on x86_64
  (hosted 1.2440). Wall clock pairs run one process at a time with the order rotated; load average 10 to 16.
- **Judge by instructions.** Wall clock on this host spreads by more than the tolerance of 1.05.
- **arm64 wall clock is emulation time.** It shows the direction only. No native arm64 machine was used.
- **The self-compile gap to 1.05 is Tape code quality**: 23% on x86_64 and 60% on arm64 remain after the load
  is taken out. S4 has more to do on arm64.
- **A whole image cannot meet the start rule on this host.** Loading adds 44 ms to a start of 1.3 ms, so S2 needs
  small blocks as well as hardware SHA-256.
- **Watch SHA-256 in the arm64 L0.** The load path of the measuring host, built by the default backend, spends
  about 444 instructions per image byte on arm64 against 67 on x86_64. That is host code, not image code; the
  software SHA-256 is the likely cause, not profiled.
- The ordinary and hosted images differ by at most 0.2%, so the hosted profile is not a cost to optimize.

Two decisions stay separate. **D-a**, the shipped compiler is itself built through Tape, is required for S7.
**D-b**, the legacy backends leave the product, is not: until then they sit in an L3 block.

### 9.2 The steps for macOS and Windows (from v0.5.168)

Counted at `782f76ef` by `v0.5.168-item1-slices-study-ompcdx2`; the report names the files and the gates of each step. Linux is done: both processors take the same
side section (`tools/check-l0.cx --pair`). macOS and Windows have no launcher yet, and the image for Linux names Linux in three places: the system that runs is fixed,
`-run` and module callbacks are bound a second time, and L1 opens `/proc/self/fd`.

| Step | What | Waits for |
|---|---|---|
| 1 | The contract is frozen: a table of each operation that L0 and L1 reach, per system, with result, error and refusal | - |
| 2 | Three things are kept apart: the system that made the image, the one that runs it, and the one that is compiled for | 1 |
| 3 | The start of L1 no longer needs Linux: it reads the shared member through the host interface. The stamp gets the digest and the two seconds (section 1) | 2 |
| 4 | macOS: launcher and host table, x86_64, then arm64 | 3 |
| 5 | Windows x86_64: launcher and host table | 3; beside step 4 |
| 6 | The old loader goes: `CxtbHostOps`, the macOS and Windows arms of `m2_fp_ops`, and their four tools, in one change | 4 and 5 |
| 7 | Five slices beside the product, compared byte by byte on real systems | 6 |

Steps 1 to 3 change nothing that a user sees and each lands alone. A step is done on its native systems; an emulator does not count. What is not done when v0.5.168 is
frozen moves to the next scope page by its number. Shipping the thin form stays with v0.6.

Settled for steps 4 and 5:

- **Cache key.** The system and the processor in the key come from the checked host vector. The text for Linux x86_64 stays as it is; old entries of Linux arm64 miss once.
- **No executable memory.** The launcher refuses by name and ends with 7. Item 4 of the list in section 7 (a real executable image) is not part of these steps; B1 is
  decided at S5. Memory is never writable and executable at the same time.
- **Reservation.** Space for an image is taken by an operation that only the start can reach; `map_rw` and the slot at byte 368 do not change. On macOS arm64 only the
  text is JIT memory. L1 is released before L2 is mapped. A probe on real hardware comes before the code for arm64.
- **Windows: two calling conventions.** The hosted image speaks System V. One bridge leads in, one leads out of each slot that the image calls; both are static code of
  the launcher with unwind data. A Win64 function pointer never stands in a slot that the image sees.
- **Windows: the stack.** A hosted image moves `rsp` without touching the pages between (the lowerer puts the probe into PE images only), and Windows commits a stack page
  by page behind one guard page. So the launcher runs the image on a stack that is committed in full, and `prlimit64` reports the size of that stack. The shared image
  does not change for this.
- **Windows: faults.** The bodies of a hosted image do not keep the frame that the unwind data of PE images describes, so a table made for them now would be wrong. No
  table is registered in step 5. A vectored handler of the launcher, which runs before any unwinding, names the fault and ends the process; no exception and no
  `longjmp` crosses a frame of the image. A right table, written by the lowerer and covered by the digest of the image, is a condition for shipping (v0.6).
- **Windows: the members in a signed file.** The offsets in the shared section count from its own start, as `cx_shared_open_buf` reads them. The launcher takes the
  logical end in front of the certificate, goes back by the total length in the footer, and reads from there; the packer moves no offset, and the members are byte for
  byte those of the side file. The test puts a certificate-shaped tail behind the section; a real signature belongs to the release.

Cases for the stamp, each has to lead to a full hash or a refusal: one byte changed and the time put back; the file replaced by another of the same size; a stamp
that is cut, edited, of another version, or of another user; a directory or a file that others may write; a link in place of the file or the stamp; a digest in the
stamp that is not the one in the header; a file that was changed within the two seconds. One case is shown to pass and is named as outside the rule: a changed byte
together with a new digest and a new stamp.

## 10. Risks

| Risk | Handling |
|---|---|
| Tape-built compiler slower at self-compile | measured in section 9.1; S4 is its own track; a ship criterion, not a prototype blocker |
| Hash cost on CPUs without SHA instructions | blocks on demand; report these CPUs separately; per-chunk verification goes to 2:cc only if S2 misses. When an image is hashed is ruled in section 1 |
| Antivirus treats a small PE that maps generated code as a loader stub | sign the side artifact and record the result in S5, before S7 |
| 1.2 to 1.6 s first run (*est.*) | release at install time; one stderr line when it exceeds 300 ms |
| Mapped images have no symbols for debuggers | the monolithic build is the supported debug build |
| Cache size, about 5.3 MB per version before D-b | prune to two versions |
| 18 MB of text Tape inflated per cold start; the module cache decompresses into a fixed 1 MiB buffer | lower from memory in S1; measure a binary encoding in S2 |

## 11. Rulings

All six ruled by cc 12-21.

| # | Question | Ruling |
|---|---|---|
| 1 | Hosted Tape profile | approved, including the `cxmod.c` changes it needs |
| 2 | Bootstrap | B2s now; B1 is decided at S5 |
| 3 | Warm tolerance | at most 1.05 on instructions and on paired wall clock |
| 4 | L0 authoring | freestanding C first, then generated machine code, squeezed routine by routine in S8; no text assembler |
| 5 | D-a and D-b | separate decisions |
| 6 | Hosts with neither a writable cache nor executable memory | named refusal until B1 exists |

## 12. Admission rule for further single-module moves

Moving one more leaf module into the shared tail under the M3 scheme still needs all three:

- `shared_gz_bytes / native_bytes_removed_from_5_slices <= 0.65`;
- a net `cx.com` reduction of at least 8 KiB;
- a compile-time instruction change of at most +1%.
