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

## 1b. Logical argument, not only numbers (owner requirement)

Every claim of P7 must be derived, then measured. The spec gains `spec/safety-model.md`:

1. Property. Define memory safety on the IR (tape / L2): every load and store touches a live object
   within its bounds; every free targets a live owner exactly once; no read of an uninitialised byte;
   no two threads access the same location with at least one write and no ordering.
2. Core semantics. A small-step semantics for the safe core of the IR (allocation, region, handle,
   slice, move, borrow, call, return), with `trap` as an explicit, defined outcome.
3. Soundness theorem. For any program whose `safe` modules pass the checker: every execution step in
   a safe module either preserves the invariants of section 1 or reaches `trap` before any undefined
   behaviour. Proof by invariant preservation, one lemma per checker rule and per inserted runtime
   check. A rule without its lemma is not merged.
4. Gradual boundary theorem. Values crossing from checked/plain modules into safe modules pass
   boundary checks; any violation is attributed to the non-safe side (blame), so a safe module is
   never the cause of undefined behaviour.
5. Acceptance argument versus Rust. Let A_R be the programs Rust's checker accepts (translated to the
   cx core). The cx checker refuses only programs with a provable violation and guards the rest with
   checks, so its accepted set strictly contains A_R while giving the same guarantee under trap
   semantics. This is the precise meaning of "better design, not stricter".
6. Building-block lemmas. Generation handles: dereference compares the handle generation with the
   slot generation; free increments it; a 64-bit generation cannot wrap within the life of a process
   at one increment per free, so use-after-free always traps. Regions: freeing a region bumps its
   epoch, invalidating every handle into it at once. Slices: every index is compared with the stored
   length before access.
7. Validation of the proof. Each lemma maps to property tests and mutation targets: deleting a check
   that a lemma relies on must be caught by a test. A mechanised proof of the core (for example in a
   proof assistant run offline, not a product dependency) is a later goal.

Order of work for every safety rule: lemma in `spec/safety-model.md` -> red-first tests -> checker
implementation -> corpus false-refusal count -> mutation target. Numbers then confirm the argument.

## 2. Rust strengths and the cx answer

| Rust strength | cx mechanism | Beyond Rust |
|---|---|---|
| Ownership, move semantics | `#pragma cx safe` modules; std marker types `sf_own(T)`, `sf_ref(T)`, `sf_mut(T)` (cx-pkgs `safe.own`; typedef/macros, plain pointers for cc; see `plans/p7-borrow-design.md`); compiler tracks moves and refuses use-after-move | works on existing C code module by module, no rewrite |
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

## 9. Module boundaries are the foundation

C99's reputation suffers because nothing has a boundary:
- any file can `#include` anything;
- any line can call libc directly.

As a result, ownership, lifetime and bounds facts cannot be stated anywhere, let alone checked.
The boundary of cx is the file suffix (`plans/c-modules.md`): C99 with its headers, macros and raw calls stays in `.c`
modules, and `.cx` code reaches modules only through `#pragma cx use`. The compiler enforces it from v0.5.161. This turns safety into a property of module interfaces:

1. **Unsafe surface = `.c` modules.**
   - The code that touches raw C headers, raw pointers from the OS and libc belongs in `.c` modules. The author answers
     for it, and the checks stand at the border between `.c` and `.cx`.
   - A `.cx` module is safe. In the end no pragma says so: the suffix does.
   - Rust spreads `unsafe` blocks wherever authors choose. cx confines them to one audited list by
     construction.
   - Metric: unsafe surface = lines in `.c` modules and in `unsafe` blocks. It must only shrink or be justified, and is reported
     every release.
2. **Every module export carries its contract.**
   - The contract states the ownership transfer (owned, borrowed or moved), slice bounds,
     nullability, lifetime region and cleanup duty.
   - It is written once in the export table that `std/api.tsv` generates, and is checked at every
     `use` site by the compiler.
   - Callers need no annotations; that is where cx is simpler than Rust.
3. **Module-local reasoning.**
   - Lemmas S3-* are proved per module: a module is safe if its body respects its own exports'
     contracts and only calls contracted imports.
   - Whole-program safety follows by composition (Theorem 2). This is what C could never do, because
     headers leaked everything.
4. **Gates:**
   - an export without a contract row fails;
   - a `use` of a non-exported symbol fails;
   - a raw pointer crossing a module boundary without a contract fails;
   - L0 growth without a reason row fails.

## 10. Safe by default: the steps

`.cx` code is safe by default, as in Rust. Today it is the other way round: a file must ask with `#pragma cx safe`.

| Version | Step | Done when |
|---|---|---|
| v0.5.162 | The checker stops refusing correct programs (first `CXM-E293`); `--check` works on Windows too; checks stay on inside `unsafe { }`, which only allows the few operations it names | no library module of `std/` and `pkgs/` is refused with `CXM-E293`; each class of fault has a native case on each target |
| v0.5.163 | `cx check` checks every `.cx` file, also without a pragma, and warns about what is proved wrong; an ordinary build still checks only files with `#pragma cx safe`; the false refusals listed below are repaired; the listed low-level `.cx` files become `.c` modules | the exit gate of "Default warnings in v0.5.163" below holds, and no correct file of `std/` and `pkgs/` is refused with `#pragma cx safe` |
| v0.5.165 | An ordinary build warns about what is proved wrong, in two stages: the front end keeps a few bits for each local while it reads and only marks a function that may be wrong; the checker of `cx check` then looks at the marked functions, and only the checker prints. Sharing the tokens and names alone is not enough: about 50 of the 60 points would be left. `cx check` gets faster by other steps (`plans/fe-cache-design.md`, section 10) | every warning of a build is a warning of `cx check` too; where `cx check` warns, the function is marked, also for a release that is reached again through a loop or a backward `goto`; a program without a marked function costs at most 1 % more instructions, on x86_64 and arm64; the first stage is measured alone first, and if it does not hold the limit, builds stay silent |
| v0.5.166 | The number of `cx check` says what it counts. Today its line says "not proven to be initialized or alive", but a pointer that may be released in a way the checker does not follow is not counted (`spec/safety-model.md`, S3-INIT, last paragraph). With it a measurement: in how many places of `cx`, `cx-pkgs` and `moltbaby` is a pointer used after it, or a copy of it, went to a function that releases it, to `realloc`, or was released through a member | the line and the specification agree; the eight shapes of 2027-01-01 are cases with their result of today; the numbers of the three repositories stand here |
| v0.5.167 | A released pointer is followed further, in this order: `realloc` that succeeded; a function of the same program that releases its parameter on every path; a copy `q = p` or `q = p + n` in the same function. A member, an element and a file-scope variable are counted as not proven, not followed | each shape is refused in a file with `#pragma cx safe` and warned about by `cx check`, and its twin without the fault is accepted; no correct file of `std/` and `pkgs/` is refused; what stays unknown is in the number; the time of `cx check` grows by at most 5 % |
| later | `.cx` code is refused by default when it is proved wrong; the `safe` and `unsafe` pragmas have no effect | one full release passed with warnings only |

### Unfollowed release shapes across the three repositories (v0.5.166)

Measured on 2027-01-01 over git-tracked `.cx` files only (`git ls-files '*.cx'` / `git ls-tree`) using a pure `.cx` lexical scan (20-line same-function forward window, excluding nulling assignments `p = 0` / `NULL` and `if (!n) { free(p); ... }` error paths). Note: these counts are lexical suspect sites, not proven faults.

| Repo (commit) | `.cx` files | `free(x->f)` / `free(x.f)` (suspect reuse) | `free(a[i])` (suspect reuse) | `free(g_*)` (suspect reuse) | `realloc(p, ...)` (old `p` suspect reuse) | `*_free`/`*_destroy(p)` (suspect reuse) | alias `q = p` / `q = p + n` |
|---|---:|---:|---:|---:|---:|---:|---|
| `cx` (`02e4d0c4`) | 640 | 217 (51) | 47 (5) | 20 (9) | 156 (10) | 158 (60) | not measured (lexical scan cannot distinguish pointer aliases without types) |
| `cx-pkgs` (`46e44c03`) | 2054 | 877 (331) | 39 (8) | 2 (2) | 169 (5) | 4681 (1903) | not measured (same) |
| `moltbaby` (`a33f727e`) | 605 | 39 (5) | 1 (0) | 0 (0) | 18 (2) | 2859 (1191) | not measured (same) |

- `unsafe { }` is a way out during these steps. It covers a small block, never a file, and carries a reason.
- `.c` files are not affected by any step.
- A rule that refuses a correct program stays a warning until it is repaired.

### Default warnings in v0.5.163

Measured on 2026-12-31 with the linear checker, `#pragma cx safe` in all 2044 `.cx` files of `cx-pkgs` f43b0422 and 15
ownership lines added: 1811 files pass, 116 fail also without the check, 117 are refused at about 60 places. `CXM-W293`
("not statically proven") appears for 3760 reads in 900 files. Most ordinary code gives it: an array that a loop fills,
`memset`, `stat(path, &st)`. As a default warning it would hide the reports that matter.

| Report | Ordinary build, no pragma | `cx check`, no pragma | A file with `#pragma cx safe` |
|---|---|---|---|
| Proved wrong: `CXM-E292`, `CXM-E293`, use after free, double free | silent in v0.5.163; a warning from v0.5.165 on | warning with file and line; exit status unchanged | refused |
| Not proven: `CXM-W293` | silent | one line at the end with the number of reads; an option lists them | warning, and the variable is filled with zero |
| A function that returns an owned block and does not declare it; this proves no fault | silent | silent; the option lists it | refused |

- Without the pragma the output of the compiler is byte for byte that of a build without the check: nothing is filled. The
  text of `CXM-W293` says "filled with zero" only where that is done, and it names the line.
- "Checked by default" means: `cx check` looks for what can be proved wrong. The notes of the release say so, say that an
  ordinary build does not look, and give the number of
  reads that are not proven.
- Three shapes are repaired first, because each is sound and gives many reports: a function of the same program that always
  ends the program; the address of a variable given to a function that writes it; `memset` over the whole object and a loop
  with constant bounds over the whole array. A write by a function outside the program counts as assumed, not as proven.
- `CXM-W293` is not driven to zero. A run-time index and a partly filled buffer stay unknown.

Why not in an ordinary build: measured on 2026-12-31, the check adds 60 % (x86_64) and 66 % (arm64) to the instructions of the
self-compilation, of which about 43 points are the analysis of the paths. In `cx check` alone the ordinary build costs 0.0005 % more, and
`cx check` takes 1.24 times as long over 2044 files.

Exit gate: `cx`, `cx-pkgs` and `moltbaby` give no warning of the first row, and each false report of the measurement is a
regression case. The number of reads that are not proven is recorded for each repository, and a gate refuses a rise.

Before a later release refuses by default, the cost of the zero fill is measured on the five slowest files and on one hot
loop. Above 2 % the rule becomes "prove it or write a contract" and not a fill.

False refusals that are left. Measured on 2026-12-31 with `cx-pkgs` f43b0422: `#pragma cx safe` was added to one file at a time.
Of the library files 13 are refused, none of them with `CXM-E293`; v0.5.160 refuses the same 13.

| Files | Message | What is missing |
|---|---|---|
| `std/mem/heap.cx`, `std/mem/vec.cx`, `pkgs/json/jq.cx`, `pkgs/p2p/gsub.cx`, `pkgs/proof/kernel.cx`, `pkgs/proxy/chain.cx`, `pkgs/sshd/sftp.cx`, `pkgs/textx/build.cx`, `pkgs/vm/a64bt.cx`, `pkgs/vm/x86bt.cx` | asks for `#pragma unisa owns` | decide for each file: the contract is written, or the checker finds the owner itself |
| `pkgs/lean/kernel.cx` | use after free of `p` in `lk_grow` | the checker does not see that the pointer tested after the `free` is never null on that path |
| `pkgs/proxy/server.cx`, `pkgs/vm/win32.cx` | too large or unbalanced for the flow check | the flow check has a limit on size |

Of the test files 18 are refused with `CXM-E293`. They are not judged one by one yet. One shape is known to be a false
refusal: a call fills a variable under a condition, and the read is guarded by the result of that call.

## 11. What is open, and the version of each line

Set on 2027-01-01, after the owner asked for a version or a missing condition for every line that is not done. Measured with v0.5.164 on Linux x86_64.
The themes of `prd.md`, section 3, stay; each version takes the lines below beside its theme. A version after v0.5.167 is an aim until its scope page opens.

`cx run --check` today is an allocator with guard pages and a fault handler. It finds an access behind a heap block, a use after free and a double free, on
Linux, macOS and Windows. It looks at no single load or store, so it cannot find the lines of v0.5.168 and v0.5.169 below: they need one
new mechanism, a map of the memory and a check at each access, built once as a pass over Tape.

| Version | Line | Done when |
|---|---|---|
| v0.5.165 | An ordinary build warns about what is proved wrong in `.cx` code | section 10 |
| v0.5.166 | The number of `cx check` says what it counts; the eight silent shapes of a use after release are cases (section 10). `--check` stops no correct program on Linux and macOS: in v0.5.165 the 8193rd live block ends the run with `heap-check-resource-exhausted` | a program with 100,000 live blocks runs to its end |
| v0.5.167 | Static: a successful `realloc`, a function that releases its parameter on every path, a copy in the same function. The fact "releases its parameter" is one record for each function, in the form in which v0.5.170 puts it into the interface of a module. At a call, an array of known length that is shorter than `int a[static n]` asks for gets a warning. `--check` stops no correct program on Windows either, where `malloc` gives `NULL` once its table of 4096 places is full. `cx build --check` writes a program that carries the checks; today it is refused | section 10; an array that is longer gets no warning; 100,000 live blocks on Windows; the written program gives the same message and exit code 120 as `cx run --check` for each heap case, on six targets |
| v0.5.168 | The new mechanism of `--check`, heap first: a read of memory never written, an access before the block, an access in the rest of a block of 10 bytes. Static: a release through a member or an element with a constant index of a local object | each shape ends with exit code 120 and its twin runs; the tests of `std/` and `pkgs/` give no report; the slowdown is written down |
| v0.5.169 | The same for the stack and for file-scope arrays: an index through a plain pointer or a parameter, a local that was never written, the address of a local used after its function returned. Leaks at the end of the program and overflow of signed numbers, which section 2 promises | as above |
| v0.5.170 | Ownership in the interface of a module: a use after a call of another module that takes the pointer is refused in a `safe` file. Pointers in file-scope variables. A move on some paths only, a borrow of a part of an object, a borrow of a borrow (`plans/p7-borrow-design.md`, section 3, whose versions this line replaces) | no library file is newly refused |

Without a version, with the condition that is missing:

- **`.cx` code is refused by default when it is proved wrong.** One full release with the warnings of v0.5.165 has passed; the 13 library files and the 18 test files of
  section 10 are settled; the fill with zero costs at most 2 % on the five slowest files.
- **Data races.** Threads are accepted on all six targets first (`plans/threads-design.md`), and the allocator of `--check` gets a lock. Then `--check` looks for races with the
  mechanism of v0.5.168. Nothing is claimed about threads before.
- **The bounds of every plain pointer in an ordinary build.** Not planned: a pointer would have to carry its length, and then it is no C pointer any more. An ordinary build checks arrays
  whose length it knows, also arrays of variable length; `--check` is the tool for the rest, and a slice of `std/` carries its length.
- **`.c` files.** They get `--check` and the checks of array bounds; no static rule refuses them.
