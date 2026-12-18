# P7 design: S3-MOVE and S3-BORROW, first increment

Status: first increment implemented in `src/cx_main.cx` (`b3_*`), tested by
`tests/check-s3-borrow.cx` (gate `s3-borrow`). Lemmas: `spec/safety-model.md`
S3-MOVE and S3-BORROW. Parent design: `plans/p7-safety-design.md` section 2.

## 1. Recognizing owner, shared and mutable values with no new syntax

The safe checker (`s3_check`) runs on the preprocessed unit. Function-like
macros are expanded before it runs, so a marker written only as a macro
(`#define sf_own(T) T *`) leaves no trace. Typedef names do survive
preprocessing and are already resolved by the checker's name table
(`S3_TYPE`). The markers are therefore typedef names with a fixed prefix:

| Marker | Typedef shape (plain pointer for cc) | Meaning in a safe unit |
|---|---|---|
| `sf_own_<T>` | `typedef T *sf_own_<T>;` | unique owner of one object |
| `sf_ref_<T>` | `typedef const T *sf_ref_<T>;` | shared borrow; `const` makes cc and cx refuse writes through it |
| `sf_mut_<T>` | `typedef T *sf_mut_<T>;` | mutable borrow |

The spelled form from the parent design stays available as a token-pasting
macro, `#define sf_own(T) sf_own_##T` (likewise `sf_ref`, `sf_mut`), which
expands to the typedef name and so keeps the trace. `T` must then be one
identifier; record types get a typedef first (`typedef struct node node;`).
A std helper declares the three typedefs for a type:
`#define SF_OWNER_TYPES(T) typedef T *sf_own_##T; typedef const T *sf_ref_##T; typedef T *sf_mut_##T`

The markers, macros and the scalar and `void` typedefs live in the cx-pkgs
module `safe.own` (`std/safe/own.cx`), under the `sf_` prefix that the other
`std/safe` modules already use. Earlier drafts spelled them `cx_own(T)`;
that prefix is not used because cx reserves `cx_` (with `_cx_` and `__u_`)
for the prelude and refuses a module that exports such a name
(`cxm_reserved` in `src/cxmod.c`). Exempting the marker prefixes from that
rule would weaken the reservation for one module; renaming costs nothing.

The checker treats a name as a marker only when it resolves to a typedef of
exactly one pointer level whose spelling starts with `sf_own_`, `sf_ref_`
or `sf_mut_`. This is a naming convention over existing C99 typedefs: no new
pragma, builtin, keyword or preprocessor hook. It needs no cc agreement under
the base-seal paradigm. (A variant that would keep `sf_own(T)` with arbitrary
`T` would need the preprocessor to record marker macro invocations for the
checker, a new base mechanism; it is not used.)

Tracked places: automatic variables and parameters declared directly with a
marker type (`sf_own_int p`, not `sf_own_int *pp` or arrays). Globals,
struct fields and statics are not tracked in this increment. Plain C units
and unmarked values are never affected: the rules run only under
`#pragma cx safe` and only on marked places.

## 2. Rules and codes

| Code | Rule | Refused when |
|---|---|---|
| `CXM-E294` | S3-MOVE use after move | an owner that is moved or released on every incoming path is read, borrowed, moved or released |
| `CXM-E295` | S3-BORROW overlap | a borrow is used after an overlapping conflicting borrow (mut/mut, shared then mut, mut then shared) or a conflicting owner access was made; also two borrows of one owner in one call where one is mutable |
| `CXM-E296` | S3-BORROW owner op while borrowed | a borrow is used after its owner was moved, released or overwritten |
| `CXM-E297` | S3-BORROW use after end | a reference is used after its owner's scope ended, or is returned past the end of its borrow |

Operations: `q = p` and `sf_own_T q = p` move between owners; passing an
owner to `free` or to a `sf_own_*` parameter moves it; `return p` moves it.
`r = p` with `r` a `sf_ref_*`/`sf_mut_*` place creates a whole-object
borrow; passing an owner to a `sf_ref_*`/`sf_mut_*` parameter creates a
borrow for that call. A copy `r2 = r` aliases the same borrow. Assigning
anything else to an owner reinitializes it. `&p` makes the owner state
unknown (it may be reinitialized or released through the address) and revokes
its live borrows.

Borrow extent: a borrow stays live up to its last use, as in Rust's
non-lexical lifetimes. A conflicting event (other borrow, owner access,
owner move or release, owner scope end) revokes live conflicting borrows; a
later use of a revoked borrow is the provable violation and is refused.
Sequential mutable borrows and a move after the last use of a borrow are
accepted.

Control flow: structured walk with joins (if/else, `?:`, `&&`/`||`, loops,
switch). Owner state at a join is moved only if moved on every live incoming
edge; a borrow is revoked at a join only if revoked identically on every edge.
Loops iterate the head state to a fixed point (up to 4 rounds, nesting up to
4) without diagnostics, then check once from the fixed point; if no fixed
point is reached, facts are dropped. A label drops all facts; `goto` ends the
path.

## 3. Not done in this increment

S3-BORROW is partial: intra-procedural, whole-object, and without a runtime
guard for moves on some paths only. Until each row below lands, the site table
and release notes call the row partial. Each item has a target version.

| Item | Current state | Target |
|---|---|---|
| `safe.own` std module in cx-pkgs, then the `std.lock.tsv` pin move so tests use it instead of local typedefs | done: cx-pkgs PR #36 (b572aed) is pinned in `std.lock.tsv`; `cxroot.tsv` maps `P safe std/safe`; the `own_*` cases of `tests/check-s3-borrow.cx` import `safe.own` (refusals, plain builds and runs on the shipped markers); the original cases keep their local typedefs | v0.5.138 (pinned) |
| Runtime owner guard for a use moved on some paths only, including loop-carried moves (`while (n--) drop(p);`) | accepted with no guard: a hole, not a proof | v0.5.139 |
| Sub-object and indexed borrows, with the runtime overlap guard for run-time overlap (lemma witness `write_pair`) | only whole-object borrows | v0.5.140 |
| Reborrowing, borrows stored in fields or globals, interprocedural effects beyond parameter marker types (S4 interface summaries), untracked raw aliases (`int *x = p`) | not tracked | v0.5.141 |

Writes through a shared borrow are refused by `const` in `sf_ref_*`, by cc and
cx alike; no separate rule is needed.
