# cx v0.5.116

Release date: Pending freeze
Release tag: Pending
Freeze authorization: Pending
Freeze candidate: `28004fa07d8432440837d598aade4f3aa324c5ce`
`cx-pkgs` lock (`std.lock.tsv`): `86ba8860c8848c21b81708f09e90a70f89a5453f`

## North Star 4-Dimension Comparison (`v0.5.115` -> `v0.5.116`)

| Dimension | Measure | `v0.5.115` | `v0.5.116` | Delta / Status |
|---|---|---:|---:|---|
| **Quality** | `C99_CONFORM` (262-case expanded corpus) | 259/262 SAME, 3 refused, 0 DIFF | **262/262 SAME, 0 refused, 0 DIFF** | +3 SAME; the Tape path also reached 262/262 on the corpus |
| **Quality** | x86_64 pointer stride and write width | Known silent wrong values and adjacent-memory clobber | **Fixed**; 70 generated cases / 280 arms | 258 SAME, 22 registered native x86_64 refusals, 0 DIFF |
| **Performance** | Release runtime and self-compile wall time | See `notes-v0.5.115.md` | Pending freeze measurements | T4 size reduction is not a runtime speedup claim |
| **Size** | T4 Slice 1 x86_64 Tape self-host image | Not measured here | **-405,408 B (-9.11%)** | Slice 1 change against its immediate pre-slice baseline, not a platform asset size |
| **Size** | Linux x86_64 Logic fixed-point ELF | Same 2,438,608 B cumulative cap | **2,438,580 B** | 28 B below the unchanged cap; not a packaged asset size |
| **Engineering** | P5 Tape bootstrap | Prior release used the Logic bootstrap fixed point | **`g1_tape == g2_tape == g3_tape`** | Byte-identical generations on the recorded Tape self-host run |
| **Engineering** | Pinned dependency staging | Clean checkout of the pinned `cx-pkgs` commit | **`archive-cx-pkgs.cx`** can stage the pin with `git archive` | No new Git worktree or change to the source checkout |

## Highlights
- **C99 Conformance Reaches 100% on the Expanded Corpus**:
  - The Logic path reached 262/262 SAME (`cc8419c`), and the P5 Tape path reached the same corpus result (`a4e77d8`). This is a corpus result, not a claim of complete C99 coverage on every target.
  - `tools/check-c99-features.cx --release-summary`: C99 language: 44 supported, 31 partial, 1 refused of 76 subclauses; C99 library: 17 supported, 3 partial, 6 refused of 26 headers; C99 env/annex-F: 0 supported, 3 partial, 0 refused of 3 clauses. The environment/Annex F clauses are not counted as library headers (`cb60080`).
- **x86_64 Pointer Miscompilations Fixed**:
  - Restored element-sized stepping for 16-bit signed and unsigned pointer increment/decrement, and for statement-level prefix increment/decrement on 32-bit signed and unsigned pointers.
  - Parenthesized dereference stores now use the pointee width for 8-, 16-, and 32-bit pointers. An `int` store through `*(p)` no longer overwrites the adjacent `int`.
  - Unified 62 `is_char_ptr` sites under `ptr_kind` (`f72d47c`). The 70-case / 280-arm matrix reported 258 SAME, 22 registered native x86_64 refusals, 0 DIFF, and 3 negative controls. The pre- and post-refactor runs were byte-identical across all 280 arms (`2ab05ea`).
- **P5 Tape Self-Hosting and T4 Slice 1**:
  - Recorded the byte-identical Tape bootstrap fixed point (`9f0921c`). The Tape path also matched 28/28 programs in the real-corpus gate, with 0 DIFF (`71d52df`).
  - T4 Slice 1 reduced the x86_64 Tape self-host image by 405,408 B (9.11%) (`c9a53ca`). This is not a measurement of the published `cx.com` or any other platform slice.
- **Deterministic Module Lookup and Read-Only Package Staging**:
  - `cxmod` resolves dotted imports hierarchically, using the nearest `cxroot.tsv` for root mappings. Ambiguous lookups, including mixed-position hyphen/underscore collisions in subdirectories, are refused rather than silently resolved (`71d52df`, `df56019`).
  - `tools/archive-cx-pkgs.cx` stages the exact `std.lock.tsv` commit with `git archive` and records the commit identity. Gates can verify that staged tree against the source repository without creating a worktree (`cb60080`).
- **Windows Directory Lookup**:
  - Windows now distinguishes missing module candidate directories from access and other errors. The directory runtime maps missing paths to `ENOENT` and treats normal end of enumeration as success. Same-file checks use the volume serial number and file index; ambiguity checks remain in force.
  - The fixed bootstrap seed predates the Windows directory error fix. Until the seed is upgraded, the compiler checks candidate paths before opening them. The `win32-seed-opendir` exception expires at `v0.5.118`; the rule gate rejects it at that version if it has not been removed.
- **Implicit Function Declarations Are Rejected**:
  - x86_64, ARM64, and Tape reject calls without a declaration, target import, or shared builtin ABI signature. The check uses the complete declarations rather than their order in backend input.
  - A declared but undefined `extern` function still passes `cx check`; `cx build` reports an unresolved symbol and produces no output. The CLI gate covers declarations both before and after the call.
  - The freeze candidate recorded zero implicit-declaration diagnostics in self-hosting, six-target cross-builds, C99 (262 cases), the native Linux x86_64 oracle (229 cases), and both locked real-corpus modes (28 cases each). The undeclared-call negative control exits 1 with a named diagnostic and no artifact.
- **`nn-arm` Lowering Progress**:
  - The Wave 2j NN Tape emitter checkpoint reached 294/488 SAME across its recorded suite, with 84.7% on the C99 subset (`cb60080`, `#670` / `#673`). These are NN checkpoint results, not release qualification for Linux arm64 or a replacement for the 262-case Logic/Tape results.

## Fixed-In Summary
| Issue | Fix | Scope |
|---|---|---|
| Remaining 3 explicit refusals in the expanded C99 corpus | `C99_CONFORM` now reports 262/262 SAME with 0 refusals and 0 DIFF | `cc8419c`, `a4e77d8`, `tests/c99-conform/` |
| x86_64 `short *` / `unsigned short *` `++` and `--` used the wrong element stride | Advance or retreat by the 16-bit element width; the compound assignment fix was already shipped in `v0.5.115` | `df56019`, `src/cx_codegen_x86_64.cx` |
| x86_64 statement-level prefix `++p` / `--p` on 32-bit pointers used the wrong stride | Use the 32-bit element width for `int *` and `unsigned int *` | `df56019`, `src/cx_codegen_x86_64.cx` |
| x86_64 `*(p) = v` clobbered neighboring bytes for 8-, 16-, and 32-bit pointees | Emit a store of the actual pointee width | `df56019`, `src/cx_codegen_x86_64.cx` |
| Ambiguous `#pragma cx use` resolution | Diagnose collisions in hierarchical lookup, including nested mixed-position names | `71d52df`, `df56019`, `src/cxmod.c`, `tools/check-mod-lookup-det.cx` |
| Pinned dependency staging required a checkout | Allow a verified read-only archive of the pinned commit | `cb60080`, `tools/archive-cx-pkgs.cx`, `tools/cx_pkgs_archive.cx` |
| Pointer-returning builtins could lose the upper address bits (#691) | Share builtin return signatures across the x86_64, ARM64, and Tape backends | `185119a`, `src/cx_builtin_abi.cx` |
| Narrow external integer results could retain unrelated upper register bits (#692) | Sign- or zero-extend signed and unsigned 8-, 16-, and 32-bit results at the call boundary | `185119a`, `src/cx_abi_return.cx` |
| Windows module lookup failed on missing candidate directories | Preserve missing-directory semantics in Windows directory enumeration and during fixed-seed bootstrap | `9ba7e8d`, `a76ceaa`, `src/cxmod.c` |
| Undeclared calls could reach linking or escape checking in an unselected generic association | Reject undeclared calls at compile time while preserving the link-time error for declared but undefined functions | `3bdb614`, `acab373`, `tests/cli/check-build-check.cx` |

## Intermediate Unverified Commits & Fixes (Audit Trail)
- `2ab05ea` introduced the pointer-matrix gate -> `3d0889e` made its generator portable for ARM64 and Windows compilation. Cross-compilation does not establish native runtime parity.
- `d2e4390` and `c9a53ca` were pushed together with `212f1bb`. T4 Slice 1 had independent patch verification but no separate six-target CI result.
- `212f1bb` expanded the native specification collector to 13 clauses and made the discovered cross-compile tool arms run concurrently. Earlier native receipts in `facts/spec-native.tsv` do not qualify the Wave 2k commit.

### Independent Sign-offs by Wave

These sign-offs cover the listed commits or patches, not the release freeze.

| Wave or follow-up | Commit SHA | Independent reviewer and result |
|---|---|---|
| 2d | `9f0921c086e021b813cc10a6e70cb0a22c804943` -> `6bf8b0ae7b14998fc8f596b625660ee7128b8acb` | `2:ompcdx2` signed the follow-up on [one complete 6/6 native attempt](https://github.com/partnernetsoftware/cx/actions/runs/48878296602). The initial commit's native run did not pass. |
| 2e | `71d52df1f46c7c3eb1709ada79bdc980b11ba86b` | `2:ompcdx2` signed [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48884460244) and Modsys. |
| 2f | `df5601962bbb38bdd16bca7eb56b4930e14c22b5` | `2:ompcdx1` signed [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48885993488). |
| 2g | `ed615c7812b71b1d72b8d0ee6ba1db046f33b68b` | `2:ompcdx2` signed [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48888888536) and Modsys. |
| 2h | `f72d47ca1da9fb9ed53168f524bebd9a467a592e` | `2:ompcdx1` signed [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48889995341). |
| 2i | `2ab05eadc05831c1e4dd9f72839c05d3eb3cd81f` -> `3d0889e5396725c5fa0838365e8b655de9459335` | `2:ompcdx2` verified [6/6 native on the portability fix](https://github.com/partnernetsoftware/cx/actions/runs/48898169377). The initial run was 3/6. |
| 2j | `cb600809ddc3ca0383a07bc93456cc4795fdf6df` | `2:ompcdx2` verified [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48902644866) and Modsys, but withheld commit sign-off under the strict `NO_TEST_SHRINK` gate. |
| T4 Slice 1 and 2k | `d2e4390da73dc5a6aa3cd54a191c04d734552254`, `c9a53cac26227ca128a9a7574db3d8e6767df027`, `212f1bbe5dfb7391f78483d0077dd8920999ae31` | `2:ompcdx2` signed the T4 Slice 1 patch. [The exact Wave 2k native run did not pass](https://github.com/partnernetsoftware/cx/actions/runs/48904413479). |
| 2k collector follow-up | `766b9329e57d196d1c6a5f20112a732eb410f24a` | [Native run did not pass](https://github.com/partnernetsoftware/cx/actions/runs/48906117277); no 6/6 sign-off recorded. |
| Call result ABI fixes | `185119a972d61dab51693528c3959c3d7c20743a` | `2:ompcdx2` signed #691 at patch scope and #692 at integration scope; the combined commit remained on hold at [4/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48912133354). |
| Windows ABI and oracle follow-up | `0349f24b1c5d8bb5e9bef34f90887c9528bff24f` | `2:ompcdx2` signed the per-file review; `2:cc` concurred. [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48913447914). |
| 2l | `512218bec2f97d2acb8b76922a8c753a805f4034` | `2:ompcdx2` signed integration: [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48915213396) and Modsys. The 15/28 real-corpus result matched the parent's known failures and did not satisfy the 28/28 freeze gate. |
| Locked corpus and size recovery | `38248228c9c059ef961f9a362f2d67b89e019eeb` | `2:ompcdx2` verified 28/28 with locked packages in both behavior and compile-only modes. No 6/6 sign-off: [4/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48917140019), with both Windows jobs failing. |
| Windows module lookup follow-up | `9ba7e8d55635bbbc34e64ed9b4e97edb8d882398` | `2:ompcdx2` signed the fix: [6/6 native](https://github.com/partnernetsoftware/cx/actions/runs/48919454431) and [Modsys](https://github.com/partnernetsoftware/cx/actions/runs/48919454435). This did not sign off the release freeze. |
| Windows seed expiry and historical probes | `a76ceaa7a38168a90cb6e6f8f4e178fc41ae2de0` -> `cb36a49248c95a66477e9ba1398a4d04a187349b` | `2:ompcdx2` signed the expiry check and the final tree's [6/6 product run](https://github.com/partnernetsoftware/cx/actions/runs/48942434604) and [Modsys](https://github.com/partnernetsoftware/cx/actions/runs/48942434589). The separate [historical run](https://github.com/partnernetsoftware/cx/actions/runs/48942434671) was 5/6; its macOS ARM64 reference failed. |
| Initial implicit-declaration rejection | `3bdb61410d3a4e65769f4896304160f46d2dc4b4` | Patch verification passed, but [native CI was 5/6](https://github.com/partnernetsoftware/cx/actions/runs/48944184396) and the commit did not receive native sign-off. Linux x86_64 incorrectly rejected a declared but undefined `extern` at check time. [Modsys](https://github.com/partnernetsoftware/cx/actions/runs/48944184480) passed. |
| `extern` follow-up and Darwin historical fixture | `acab3737b746b6b3dbe3dd3b6864719ebbc204ed` -> `28004fa07d8432440837d598aade4f3aa324c5ce` | `2:ompcdx2` signed [6/6 product](https://github.com/partnernetsoftware/cx/actions/runs/48945807403) and [Modsys](https://github.com/partnernetsoftware/cx/actions/runs/48945807411) on the final SHA. The [historical probes](https://github.com/partnernetsoftware/cx/actions/runs/48945807393) were separately signed at 6/6 plus merge. Neither sign-off authorizes the release. |

### Size Budget

`SIZE_BUDGET` was not raised in v0.5.116. At `28004fa07d84`, the measured Linux x86_64 Logic fixed-point ELF (`g2 == g3`) was **2,438,580 B** against the unchanged **2,438,608 B** limit, leaving **28 B**. Its SHA256 is `52dda7139dbb16f27f5de3d88c09984dd1721f950d61b06d66639d21f64d220b`. This is not the size of the combined `cx.com` or a platform release asset.

## Verification Matrix (Candidate Signed, Release Freeze Pending)
| Target | Candidate verification | Status |
|---|---|---|
| `linux-x86_64` | Native behavior, clause receipts, 66/66 CI gates | Signed |
| `linux-arm64` | Native behavior and clause receipts | Signed |
| `macos-x86_64` | Native behavior and clause receipts | Signed |
| `macos-arm64` | Native behavior and clause receipts | Signed |
| `windows-x86_64` | Native behavior and clause receipts | Signed |
| `windows-arm64` | Native behavior and clause receipts | Signed |
| `modsys-p0-bootstrap` | GCC and Clang fixed points and cross-seed equality | Signed |

Both real-corpus modes passed 28/28 against fresh archives of the exact lock. Candidate verification does not populate the platform asset slots or the release tag.

### Platform Asset Checksums (Pending)
| Platform slice | Bytes | SHA256 |
|---|---:|---|
| `lnx/x86_64` | Pending | Pending |
| `lnx/arm64` | Pending | Pending |
| `osx/x86_64` | Pending | Pending |
| `osx/arm64` | Pending | Pending |
| `win/x86_64` | Pending | Pending |
| `win/arm64` | Pending | Pending |

Populate these slots from the freeze artifacts and their recorded digests, not from local cross-emission. Verify the combined `cx.com` separately against the release checksum manifest.

## Known Limitations
- The expanded C99 corpus has no remaining refusals, but language, library, and environment/Annex F rows marked partial or refused in `facts/c99-features.tsv` remain outside that claim.
- The pointer matrix still records 22 native x86_64 refusals in `tests/pointer-matrix-refuse.tsv`. They are not counted as SAME.
- `CX-S-3` uses a POSIX process fixture and is `NOT_RUN` on the Windows targets. The `CX-S-6` shrink self-test is only collected on `lnx/x86_64`. `NOT_RUN` is not a passing receipt.
- The six candidate jobs passed and were signed. Final release qualification, tag, and platform artifact hashes remain pending.

### Known issues in earlier releases: Call result ABI

**Independent Linux x86_64 probes.** Pointer-returning builtins could lose the upper address bits (#691): with an address above 4 GiB, direct arithmetic on results such as `strchr` or `strrchr` could yield the wrong address. The independent five-function probe reproduced it in v0.5.99 through v0.5.115 (17/21); the other four releases had no hit on that probe. Narrow external integer results could retain unrelated upper register bits (#692), corrupting comparisons, widening arithmetic, or pointer subscripting. The independent controlled external-stub probe reproduced it in v0.5.91 and v0.5.96 through v0.5.115 (21/21). The fixes are in this candidate; these are cx caller defects, not glibc defects.

**Development observations.** Native [development CI](https://github.com/partnernetsoftware/cx/actions/runs/48906117277) found a truncated `strrchr` result on macOS x86_64 and a UCRT `int` result of -1 compared as a positive 64-bit value on both Windows architectures. Those observations are not historical release results.

**Native historical follow-up.** The 21 checksum-verified public assets in [run 48942434671](https://github.com/partnernetsoftware/cx/actions/runs/48942434671) reproduced the high-address builtin pointer failure on macOS x86_64 and Windows x86_64 in v0.5.99 through v0.5.115. Windows narrow integer failures were confirmed on x86_64 in v0.5.103 through v0.5.115 and on ARM64 in v0.5.100 through v0.5.115; a separate 32-bit `open` test confirmed the assigned-versus-direct comparison failure on those same versions. [Run 48945807393](https://github.com/partnernetsoftware/cx/actions/runs/48945807393) used an ABI-compliant macOS ARM64 reference and confirmed the controlled narrow-return failure in v0.5.100 through v0.5.115 (16/16, all six widened results retained the injected upper bits). On that target v0.5.91 and v0.5.96 through v0.5.99 remain NT for this probe: three candidates did not run and two probes did not compile. `No hit` means only that the specific probe passed; `NT` means no conclusive native result. The portable probes do not replace the independent Linux evidence, establish other version/target combinations, or show that ordinary C library calls are affected.
