# P7 design: Rust-grade safety for cx, and where cx goes further

Status: owner direction 2026-12-11 ("learn every strength of Rust, and be stronger"), design by cc.
Commit as `plans/p7-safety-design.md`; add row P7 to `prd.md` section 6 in the same commit.

## 1. Constraint that shapes everything

CX-L-1: `.cx` is C99 with no new keywords, operators or expression syntax. This is an asset: every
`.cx` program still compiles with cc, so differential testing against cc (the core of our test suite)
keeps working. Rust-style guarantees therefore come from *annotations and checked subsets*
expressed in C99-compatible form (`#pragma cx ...`, marker typedefs and macros from std that expand to
plain C for cc), never from new syntax.

## 1a. Design principles: better than Rust, not stricter than Rust (owner clarification)

The goal is a better design, not more restrictions. Rust's known design costs and the cx answer:

| Rust design cost | cx principle |
|---|---|
| Conservative checker rejects valid programs (graphs, doubly linked lists, self-referential data need Rc/RefCell or unsafe) | P1 "Unproven is checked, not refused": when static analysis cannot decide, the compiler inserts a runtime check (and reports it) instead of rejecting a valid program. Refuse only what is provably wrong. |
| Lifetime annotations and fighting the borrow checker | P2 Inference first: whole-program analysis infers ownership and regions; annotations only at published module interfaces. |
| References and lifetimes as the main ownership model make cyclic data hard | P3 Regions and generation handles as first-class std building blocks: arenas own graphs, handles are checked by generation, cycles are normal. |
| Safety is all or nothing per block (`unsafe`), and unsafe code is unverified | P4 Gradual levels per module: plain C -> checked (runtime) -> safe (static); unsafe code still runs under check mode, so it is verified dynamically. |
| Two-language problem with C (FFI, bindgen) | P5 cx is C: zero-cost interop, existing C code adopts safety module by module. |
| Slow compiles, large binaries, complex cross compilation | P6 Fast single-pass compile, one APE for six targets, no monomorphisation explosion. |
| Diagnostics written for humans, costly for AI agents | P7 Every diagnostic has a stable code, a machine-readable fix suggestion and a test; `cx check --fix` applies safe fixes. |
| Large transitive dependency trees | P8 Curated cx-pkgs, byte-hash locks, builds never touch the network. |

Measure "better" with numbers, not claims: false-refusal rate on real corpora (target 0), annotation
count per thousand lines, compile time, and how many bug classes are caught statically versus by check
mode, reported each release.

## 2. Rust strengths and the cx answer

| Rust strength | cx mechanism | Beyond Rust |
|---|---|---|
| Ownership, move semantics | `#pragma cx safe` modules; std marker types `cx_own(T)`, `cx_ref(T)`, `cx_mut(T)` (typedef/macros, plain pointers for cc); compiler tracks moves and refuses use-after-move | works on existing C code module by module, no rewrite |
| Borrow checker (no aliasing mutable refs) | intra-procedural borrow rules on the L2 IR; inter-procedural via interface summaries (CXIF effects: `returns_owner`, `consumes`, `borrows_shared`, `borrows_mut`, `region`) inferred, then checked | whole-program summaries across modules (single toolchain) instead of per-function lifetimes only; fewer annotations to write |
| Lifetimes | regions inferred from the IR; explicit `region` only at module interfaces | inference first, annotation only where inference cannot decide |
| No null | `cx_opt(T)` marker; dereference of a possibly-null value refused in safe modules | |
| No uninitialised reads | definite-initialisation analysis on L2 in safe modules; runtime shadow check in check mode everywhere | check mode covers unsafe code too |
| Bounds checks | `cx_slice(T)` (pointer + length) in std; indexing checked; raw pointer arithmetic refused in safe modules | |
| Integer overflow checks | trap on signed overflow and unchecked narrowing in check mode; explicit wrapping helpers in std | |
| RAII / Drop | `#pragma cx cleanup(fn)` on owner types; compiler inserts release on every exit path; refuses leaks of owners in safe modules | |
| Result / must-use errors | `#pragma cx must_use` on functions; ignoring the result refused; std error model `-1` + `errno` | |
| Exhaustive match | `switch` on an enum in safe modules must cover all values or have `default` | |
| Send / Sync, no data races | module-level thread attribute; shared mutable globals refused across thread boundaries; cx is single-threaded today, so this lands with the first threads API | |
| `unsafe` is visible and auditable | ordinary (non-`safe`) modules are the unsafe part; `tools/safety-report.cx` lists every unsafe module, every escape, per package | report is a fact table checked in CI and printed in release notes |
| Miri for unsafe code | `cx run --check`: instrumentation in tape lowering with shadow memory (heap/stack bounds, use-after-free, double free, uninit, leaks) | covers all code including unsafe and plain C, by default in development |
| Cargo, crates | P3 `cx.toml` / `cx.lock`, cx-pkgs | lock is byte-hash exact; builds never touch the network |
| Great diagnostics | every refusal has a stable code (CXM-E...), a fix hint and a test | diagnostics are checked byte-for-byte by tests |
| Strong testing culture | test strategy (TDD T1-T5), differential vs cc, generated programs, mutation gate | differential testing against an independent compiler on six native targets |

## 3. Measurable goals

- G1 In `safe` modules: no use-after-free, double free, out-of-bounds, null dereference, uninitialised
  read or data race can compile. Each class has a family of refusal tests (red first) and the
  checker is mutation-tested.
- G2 In check mode: the same classes are detected at run time in any code, with a test per class
  and per target.
- G3 cx-pkgs std and all new pkgs are `safe` except a listed, shrinking set of unsafe modules
  (e.g. syscall wrappers), reported every release.
- G4 agy2 code migrates module by module to `safe`; production switches only after byte-identical
  shadow runs.

## 4. Phases (after P5 provides tape and L2)

| Phase | Content | Depends on |
|---|---|---|
| S0 | same safety checks on all six targets (arm64 bounds); safety rows in the P4 feature map | now |
| S1 | std marker types and safe building blocks in cx-pkgs: `cx_slice`, checked vec, generation handles, `cx_opt`, must_use, cleanup | now (cx-pkgs) |
| S2 | `cx run --check` shadow-memory mode in tape lowering | P5 T1 |
| S3 | `#pragma cx safe` with intra-procedural checks: moves, borrows, init, null, bounds, exhaustive switch, cleanup paths | P5 T5 (L2) |
| S4 | inter-procedural interface summaries (CXIF effects) inferred and checked across modules | S3 |
| S5 | threads API with Send/Sync rules | S3 |
| S6 | migrate cx-pkgs std, then agy2, module by module | S3/S4 |

## 5. Risks

- Too many false refusals make `safe` unusable: every rule ships with a corpus run over cx-pkgs and
  agy2 and a false-refusal count; rules with false refusals stay warnings until fixed.
- Annotation burden: inference first, annotations only at module interfaces.
- Performance of check mode: it is a development mode; release builds keep static guarantees only.
