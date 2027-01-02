# P7 safety model (S0 draft)

## Properties and state

An L2 state consists of a control point, a stack of frames, an object table, a region table, a value table, and a partial order on events. Each object has an identity, a generation, a region, a byte length, an initialization bitmap, and a unique owner. A reference is `(object, generation, offset)`; a slice also carries a length. A raw address alone establishes none of these facts.

1. Every read or write targets a live object with a matching generation. The byte range is within that object. Check `off <= size` and `n <= size - off` rather than first computing `off + n`, which can wrap.
2. Each free consumes exactly one live owner. The same object identity and generation cannot be freed twice.
3. Every byte in a read range has been initialized.
4. Conflicting accesses from different threads, with at least one write, are ordered by happens-before. S0 makes no claim about threads.

## Core small-step semantics

A step is `state -> state` or `state -> trap(rule, location, blame)`. A trap is terminal and does not perform the failing memory operation.

| Instruction | Success transition | Failure transition |
|---|---|---|
| allocate | Create a fresh live object and its unique owner. Unwritten bytes remain uninitialized. | Return an allocation error or trap according to the interface. |
| slice / index | Check the slice range, element width, and `0 <= i < len`; form an element reference. | `trap(bounds)` |
| load / store | Check liveness, bounds, and permissions. Reads check initialization bits; writes set them. | `trap(live/bounds/permission/init)` |
| handle / region | Dereferencing checks the object generation and region epoch. Freeing invalidates references to the object or whole region. | `trap(stale)`. Retire a slot when its generation is exhausted. |
| move / borrow | A move transfers ownership and invalidates the old value. A borrow creates a time-limited reference with the appropriate permissions. | `trap(owner/alias)` |
| call / return | Check interface preconditions and postconditions. Popping a frame invalidates its objects. | `trap(boundary/lifetime)` |

## Proof obligations and lemma template

Soundness goal: given an initial state satisfying the invariants, a successful check, and satisfied boundary contracts, each step in a safe module preserves the invariants or traps before undefined behavior. Prove this instruction by instruction. An unimplemented rule is not a proved rule.

Gradual boundary goal: before a value from a checked or plain module enters a safe module, validate preconditions not proved statically; blame the supplying side on failure. Unvalidated FFI contracts are outside the theorem. Containment of Rust's accepted set is also an open obligation: give a translation and prove it preserves semantics, then exhibit a witness accepted only with a dynamic guard. Test counts do not prove containment.

For each rule, record its premises, state transition, preserved invariant, exclusions, red-first test, valid control, and mutation result. Report new false refusals and unverified cases separately for the corpus.

Follow the seven fields above with a separate dependency contract, shown
as `Dependencies:` below. An implementation must establish the listed
facts before applying the corresponding rule.

### S0-E290: Direct return of an object in the current frame

Dependencies: Core frame and return semantics; storage duration, frame identity, and direct return-expression provenance. No prior lemma.

Premise: a return expression directly produces the address of an automatic local object or the decayed pointer of an automatic local array. The name denotes storage in the current frame, not static storage, an external address carried by a parameter, or heap storage. A successful return would destroy the frame and invalidate the result. The compiler can therefore refuse with `CXM-E290`. `tools/check-safety.cx` checks direct returns of `&local` and a local array, with a returned parameter as a valid control. Alias forwarding, FFI, and whole-program escape analysis are outside this lemma.

### S0-OOB: Array indexing

Dependencies: Core index semantics; array identity, indexed dimension, exact index type, element width, and checked address arithmetic. No prior lemma.

Premise: the expression accesses an element rather than merely forming an address, and the compiler knows the array object and the length `N > 0` of the indexed dimension. When the index can be evaluated exactly at compile time, `i < 0 || i >= N` justifies a named refusal; otherwise emit a guard. If the index is correctly extended from its actual type to the address computation width, one unsigned comparison at that width, `i < N`, rejects both negative indices and indices at or above `N`. Failure must trap before scaling the index, forming the element address, or loading or storing the element. Success continues without evaluating the index a second time. Removing a guard requires proof of the full range at each access, not just a loop's initial value and upper bound. Unbounded raw pointers, address formation alone, explicit opt-outs from run-time checks, and multidimensional or member forms not yet covered on x86_64 are outside this S0 guarantee.

Validation: check the exit status and diagnostic of the same static refusal on all six targets; run the same dynamic access and its valid control on native hardware or under emulation. Replacing the guard with unconditional success must fail the dynamic rejection test. Emulation is not native acceptance evidence.

## Section 1b theorems: boundary blame and acceptance

These are proof sketches for the specified sequential core, conditional on
its lemmas, interface contracts, and correct lowering. They are not claims
that the current compiler implements the rules or that all of Rust or C is
covered.

### Gradual Boundary Blame Theorem

Statement: Starting from a state that satisfies the safe invariants, every
crossing from a checked or plain module to a safe module either installs
values and effects satisfying the receiving interface, or traps with blame
on the supplying side before the safe continuation can use them. Subject
to the boundary enforcement assumptions, no step of the safe module
causes undefined behavior. This includes arguments, returned values, and
callback results: the supplier is whoever introduces the value or effect
at that crossing, not necessarily the caller of the outermost function.

Proof sketch: At the boundary, validate any part of the contract not already
proved. Use trusted metadata to check object identity, liveness, generation,
region epoch, byte extent, initialization, permissions, owner or borrow
authority, and type-specific facts such as optional presence as required by
the interface. Validate metadata without dereferencing the unvalidated
value. Reserve any authority required by the continuation or retain a
checked capability whose obligations are revalidated at use. Validate the
effects of calls through mediated state transitions or rely on a separately
trusted effect contract; a checked function pointer alone is not such a
contract. Failure follows `trap(boundary, location, supplier)` without
committing the protected boundary transition; this does not roll back
earlier external effects. Success establishes the preconditions of the
safe entry. Induct on safe steps using their lemmas, and apply the boundary case
again at each reentry. Either a step preserves the invariants or it traps
before the operation that would violate them.

Trust boundary: This argument requires that neither the supplier nor an
unmediated alias can forge or invalidate metadata or bypass the authority
checks between validation and use. Arbitrary plain C or FFI that can corrupt
safe storage, execution that already encountered undefined behavior, and
concurrent invalidation are outside the theorem. A later violation of a safe
module's own contract is not blamed on a previous supplier.

### Rust Acceptance-Set Containment Theorem

Statement: Let `R` be the common sequential fragment with fixed-width
scalars, initialized arrays, single owners, shared and mutable references
without reborrowing, options and finite enum values, and structured
control flow with modeled cleanup. Restrict scalar operations to matching
semantics or encode their checks explicitly. Exclude unsafe Rust,
concurrency, unmodeled library abstractions, and unwinding visible to the
program. Let `A_R` be the Rust-accepted programs in `R`. Let `A_CX` be
admission by the specified cx static and runtime rules, not by the current
compiler. Under the modeled contracts, the structural translation `T`
preserves outcomes and observable effects for programs in `A_R`, and
`T(A_R)` is a strict subset of `A_CX` on the common core. Compare the same
operation graphs, not all programs that can be rewritten to compute the
same result.

Proof sketch: `T` retains control flow, evaluation order, and semantic
operations. Represent a Rust owner by a unique token for an L2 object,
array indexing by `S1-SLICE`, references by lifetime-bounded borrow tokens,
options by `cx_opt`, and enum domains by the corresponding closed sets.
Translate moves and owner drops into transfers and cleanup edges. Relate
Rust object values and live references to the L2 byte contents,
initialization bits, and borrow ledger, with an identity mapping for live
objects up to renaming. Induct over core evaluation: each Rust step is
matched by zero or more metadata steps and the corresponding L2 action.
Registration and guard checks add no externally visible effects. On a
successful Rust step, its witnessed liveness, permissions, initialization,
and bounds satisfy the cx checks; refusal cannot be justified by a
violation on that step. Where cx cannot recover a proof, this argument
requires a sound dynamic check for the operation rather than an
unverified refusal. For the fragment's terminal Rust bounds panic, the
matching cx trap preserves the preceding effects and performs no failing
access. Remaining translation cases and implementation adequacy are proof
obligations, not established by test counts.

Strictness witness: The following Rust source is in the common fragment
but is rejected by the Rust borrow checker. The first mutable reference
remains live when the second is taken, and Rust does not use the runtime
indices to prove the two accesses disjoint.

```rust
fn write_pair(mut xs: [i32; 2], i: usize, j: usize) -> (i32, i32) {
    let a = &mut xs[i];
    let b = &mut xs[j];
    *a = 11;
    *b = 22;
    (*a, *b)
}
```

The corresponding core program, shown in L2 notation, keeps both borrow
operations; it does not replace them with a trusted split helper:

```text
write_pair(xs: owned initialized i32[2], i, j):
    r1 = checked_index(xs, i)
    a = checked_borrow_mut(r1)
    r2 = checked_index(xs, j)
    b = checked_borrow_mut(r2)
    store(a, 11)
    store(b, 22)
    result = (load(a), load(b))
    end_borrow(b)
    end_borrow(a)
    return result
```

Indexing forms references without accessing the underlying bytes. With
`(i, j) = (0, 1)` or `(1, 0)`, both byte ranges are in bounds and disjoint;
the program returns `(11, 22)`. With `(0, 0)`, the second borrow traps
before either store. An out-of-range index traps before forming a reference
for that index. The overlap is possible but not inevitable, so the cx
rule admits the operation graph with a guard. Rust can express the
successful behavior by changing the program to split the array; that is a
different graph and does not admit this direct program.

## Implementation order

Implement `S1-SLICE`, `S1-HANDLE`, `S3-NULL`, and `S3-INIT` first ->
`S3-MOVE` and `S3-BORROW` together -> `S1-REGION` and `S3-CLEANUP` last.
The initial `S1-HANDLE` release contract is for objects without active
borrows; safe-mode integration must enforce the owner-operation check
from `S3-BORROW` before release. `S3-SWITCH` is independent of the owner
stages and can proceed once the control-flow and enum-domain facts exist.

## S1 building blocks and S2 checked execution

The following are candidate lemmas, not implementation or test results. For
each guard used in S2, the checker must consult metadata that describes the
actual execution state. Missing metadata cannot establish a check. A check
must precede the operation it guards, including any address arithmetic that
would itself be invalid. For S3, a provable violation is refused; lack of a
static proof requires a sound runtime guard where supported. A case with
neither proof nor an available guard is unverified and cannot enter the
verified safe subset. An unverified case is not evidence of a violation.

### S1-SLICE: Checked `cx_slice` indexing

Dependencies: S0-OOB range reasoning; object identity, generation, region liveness, byte extent, element width, and validated slice construction or import.

Premise: A slice denotes `(object, generation, offset, len, width)` in a live
region, with `width > 0`, `offset <= size`, and
`len <= (size - offset) / width`. Check these facts on construction or import,
and establish liveness and permission at access; a raw pointer and a caller's
length alone do not establish them.

State transition: Evaluate the index once in its actual type. Reject `i < 0`
or `i >= len` before narrowing, scaling or forming the element address.
On success, produce a reference at `offset + i * width` with the same object
identity and generation. A load or store through it must still satisfy the
applicable access checks.

Preserved invariant: `i < len` gives `(i + 1) * width <= size - offset` in
mathematical integers. Both the computed byte offset and the whole element
fit in the object without overflow in the address computation. A zero-length
slice can be valid but has no indexable element.

Exclusions: This does not authorize raw pointer arithmetic, establish
alignment without a typed storage contract, or prove initialization.

Red-first test: With runtime indices, require a bounds trap for `-1`, `len`,
and index zero on an empty slice. Require rejection of an imported length
whose scale would overflow or exceed the remaining object bytes.

Valid control: Index the last element of an initialized subslice with a
nonzero byte offset; check its value and that the index expression ran once.

Mutation result: Not run. Removing the upper-bound comparison must let the
one-past case pass the guard and fail the trap assertion. Omitting the
division-based extent check must fail the import rejection assertion.

### S1-HANDLE: Generation-checked handle lookup and release

Dependencies: Trusted slot registry, object generations, current region epochs, and unique release authority; no active borrows in the S1-only contract. Region invalidation is handled later by S1-REGION.

Premise: An issued handle carries the slot identity, captured generation, and
region identity and epoch. The registry is trusted metadata, and a handle
for lookup does not by itself confer the unique authority to release.

State transition: Resolve the slot safely in the registry; require it to be
live and require the captured generation and region identity and epoch to
match before exposing storage. Release additionally checks and consumes the
live owner, marks the slot dead, and advances the generation before it can
be reused. Retire the slot rather than wrapping its generation. Reject a
failed check before exposing storage or changing ownership.

Preserved invariant: A released incarnation has no live owner and cannot
be looked up or freed again. Reuse cannot make a stale handle valid because
the replacement has a different generation. A reference derived from
lookup is usable only while liveness remains established at access.

Exclusions: No guarantee for forged registry metadata, untracked derived
raw pointers, concurrent lookup and reclamation, or independent registries
whose identities are not distinguished.

Red-first test: Release an object, reuse its slot, and demand a stale trap
on lookup through the saved handle. Demand refusal before mutation for a
second release and for release using only a non-owning handle.

Valid control: Resolve the replacement through its new handle, check its
value, and release it once through its owner.

Mutation result: Not run. Ignoring the generation comparison must fail the
stale lookup assertion after reuse. Omitting the ownership check must fail
the non-owner release assertion.

### S1-REGION: Region epoch invalidation on bulk release

Dependencies: S1-HANDLE for member identity and release, S3-BORROW for absence of active member borrows, and an epoch registry with region ownership and live membership.

Premise: Each member and each externally retained handle into a region
incarnation is associated with its stable region identity and captured
epoch. Bulk release requires the live region owner and authority to
consume each remaining member owner; no active borrow may outlive release.

State transition: Validate the region owner and the release preconditions.
Consume the region owner and each remaining live member owner exactly once;
members already individually released do not participate. Invalidate the
incarnation before storage is reclaimed or reused. Any subsequent
incarnation has a fresh, non-wrapping epoch; retire the region identity if
the epoch is exhausted. Region invalidation is one abstract step; the
epoch does not replace any required per-member destruction.

Preserved invariant: All handles from the old epoch, including handles in
cycles, fail liveness or epoch validation without visiting the graph.
Recreating a region cannot resurrect them, even if an object slot and its
generation are reused in the new epoch. A reused registry slot does not
reuse an L2 object identity and generation pair: derived references must
continue to identify the original object. Other regions are unaffected.

Exclusions: No concurrent reclamation or untracked addresses. A cleanup
that can re-enter the invalidated region or fail partway through needs a
separate destruction protocol.

Red-first test: After bulk release, look up saved handles to two different
members, both before and after region reuse. Isolate the epoch comparison
with a live replacement at the same region identity and matching slot and
generation but a different epoch. Also demand refusal of a second release.

Valid control: Release one member individually before bulk release. Check
that bulk release consumes only the remaining owners and that a fresh
handle in the replacement region and an unrelated region handle still work.

Mutation result: Not run. Omitting the epoch comparison must fail the
stale lookup assertion in the matching-slot-and-generation case.

### S2-HEAP-GUARD: Guard-page heap overflow detection in `cx run --check`

Dependencies: The checked allocator that replaces `malloc`, `calloc`,
`realloc`, `free` and `strdup` under `cx run --check` on lnx/x86_64 and
lnx/arm64; out-of-band block metadata (mapping base and length, user base,
requested size, state, allocation id); the SIGSEGV/SIGBUS handler that
reads the fault address, entered through a C-ABI entry stub that the Tape
lowerer emits into the image text (`__cx_centry`), with a separate
`rt_sigreturn` restorer, so no page is written and then made executable at
run time; and the runtime page size, probed once at
initialisation (4, 16 or 64 KiB).

Premise: A live block of requested size `n` occupies its own mapping. With
`na = round_up(n, 16)` and page size `P`, the mapping is `dp + P` bytes where
`dp = round_up(na + 16, P)`; the user base is `ub = base + dp - na`, so it
stays 16-byte aligned and `[ub + na, ub + na + P)` is a `PROT_NONE` guard
page. The `na - n` tail slack bytes (0 to 15) and the 16 bytes before `ub`
hold an address-derived canary written at allocation. A failed guard
`mprotect` reports `heap-check-resource-exhausted` rather than returning an
unguarded block.

State transition: A load or store whose address falls in the guard page of
a live block faults; the handler names that block and exits 120 with
`cx-check: ERROR heap-buffer-overflow ... detected=guard-page` before the
access completes. `free` and `realloc` of a live block first compare both
canaries; a mismatch exits 120 with `heap-buffer-overflow` (tail) or
`heap-buffer-underflow` (front) and `detected=canary`. Faults in a
quarantined block keep their `heap-uaf` and `heap-uaf-after-realloc`
reports; double, interior and unknown frees keep theirs. Faults outside
every block restore the default action and re-raise the signal.

Preserved invariant: No access in `[ub + na, ub + na + P)` of a live block
completes. A write that changes a canary byte of a block that is later freed
or reallocated is reported before the block is released. Bytes
`[ub, ub + n)` are never read or changed by the checker, and `ub % 16 == 0`.

Exclusions: Intra-object overflow (one member into the next inside one
allocation); reads of tail slack or the front canary; a write that stores
the canary value already in place; slack or front-canary writes to a block
that is never freed or reallocated (no check at exit); accesses that skip
past the guard page into another mapping (an underflow beyond the 16-byte
front canary may land in the guard page of the adjacent block and is then
reported against that block); stack, static and other non-heap memory;
memory from allocators other than the checked one; and threads.

`cx build --check` writes a program that carries the same checked allocator
and gives the same reports and exit codes as `cx run --check`. On Windows the
pages come from `VirtualAlloc`, `VirtualProtect` and `VirtualFree`, and a fault
reaches a vectored exception handler; the tables of blocks grow there as on
Linux and macOS, so the number of live blocks has no fixed limit.

Red-first test: `tools/check-tape-heap-safety.cx` requires exit 120 and the
named kind for nine cases: `p[n]` with `n % 16 == 0`, a slack write freed,
a read one past the end, a write 4000 bytes past the end, `memcpy` of
`n + 1` bytes, a write past a `realloc`-grown block, slack corruption
detected by `realloc`, `calloc` overflow, and `p[-1]` detected at `free`.

Valid control: The same tool writes the last byte of 18 sizes from 1 to
65537, checks 16-byte alignment of every result (including `malloc(0)`,
`calloc` and `realloc`), allocates 3000001 bytes, holds 2000 live blocks,
and checks data kept by growing and shrinking `realloc`.
The native-entry check runs a `--check` program that compares its
anonymous executable mappings before and after the first allocation, and
requires the installed SIGSEGV handler to lie in the file-backed image text
with a restorer distinct from it; its control makes one page executable
between the two snapshots and must be seen.

Mutation result: All three killed by `tools/check-mutation.cx`
(`heap-check-no-guard-page`: the guard page left readable and writable;
`heap-check-free-skips-canary`: `free` skips the canary check;
`heap-check-restorer-is-handler`: the restorer points back at the handler). lnx/arm64
uses the same runtime source and handler; its native evidence comes from CI.

## S3 safe-module checker

### S3-BORROW: Lifetime-bounded shared and mutable access

Dependencies: Core object and owner identity, S1-SLICE range validation where indexing is used, S1-HANDLE incarnation validation where handles are used, and a trusted ledger of object generations, byte ranges, modes, and lifetime endpoints.

Premise: A borrow names a checked byte range in a live object and is
authorized by its unique owner. Its extent in execution is contained
within that owner's live lifetime. A ledger entry identifies the borrow,
the object incarnation, the range, and whether access is shared or mutable.
Copies of a shared reference retain the same authority and endpoint;
mutable authority cannot be duplicated. Transferring a reference is not
a move of the owner of the referenced storage.

State transition: Before registering a shared borrow, reject any active
mutable borrow overlapping its range. Before registering a mutable borrow,
reject any active shared or mutable borrow overlapping its range. For this
test, two ranges overlap only on the same object incarnation and when
their checked half-open byte intervals intersect. A successful step records
the authority and its endpoint. Each use requires live borrow authority and
the appropriate mode. Check that any return or stored reference cannot
survive that endpoint unless it is revoked before later use. The same
exclusion applies to owner accesses: a
shared lease excludes overlapping owner writes, and a mutable lease
excludes overlapping owner reads and writes. Ending a borrow revokes its
authority, including all aliases to it. An owner move or release, including
bulk release, is forbidden while any borrow of the owner is active,
regardless of range. Refuse a provable violation; otherwise guard before
registering the borrow or performing the conflicting operation.

Preserved invariant: Each range admits either shared readers or one
mutable authority, never both for overlapping bytes. A borrow never
survives the owner or object incarnation it was issued against. The
owner token remains in place while borrowed, and revocation prevents stale
aliases from extending its lifetime.

Exclusions: This rule does not define reborrowing, untracked raw aliases,
foreign code that bypasses metadata, or concurrent acquisition and
reclamation. Liveness and byte-range validity are separate from
initialization and type representation checks.

Red-first test: Reject an overlapping shared/mutable pair in both
acquisition orders and two overlapping mutable borrows. Exercise
runtime-dependent overlap and require a trap on the overlapping input
before granting the second authority. Refuse moving or releasing an owner
with a live borrow, and using a saved reference after the borrow ends.

Valid control: Allow two shared borrows of the same range and simultaneous
mutable borrows of disjoint ranges. Check the values read or written,
then end all borrows and move or release the owner exactly once.

Mutation result: Not run. Removing the shared/mutable overlap check,
omitting the live-borrow guard on an owner operation, or accepting a revoked
token must fail the corresponding rejection assertion.

### S3-MOVE: Single-owner transfer

Dependencies: S3-BORROW for the live-borrow guard, plus owner-place and alias tracking, unique token identity, and control-flow join facts. Implement MOVE and BORROW together.

Premise: At an L2 move between distinct owner places, the source holds the
live owner, the destination is vacant, and no outstanding borrow is
invalidated by the transfer. Owner places, including aliases to such
places, are tracked; plain copying cannot create a second owner.

State transition: Transfer the owner token to the destination and mark the
source moved in one step; the object and its generation are unchanged.
Any read, borrow, release, or move requiring the old token is forbidden:
refuse a provable use after move, or check the owner state before a use not
proved valid or invalid.

Preserved invariant: Each predecessor has at most one owner token for a
live object. Transfer preserves that count and the cleanup obligation.
At joins a place is definitely owned only if live on every incoming path;
the join cannot grant authority on a path that consumed it.

Exclusions: Does not establish borrow interference or lifetime rules.
Overwriting a live owner requires a separate release or replacement rule.
Untracked C copies and interprocedural ownership effects require boundary
contracts.

Red-first test: Move an owner, then attempt to release the source; require
refusal at the use. In a conditional-move case, a later guarded source use
must trap on the moved path and work on the path that retained the owner.

Valid control: Use the destination and release it exactly once; explicitly
reinitialize the moved-from place with a fresh owner before using it again.

Mutation result: Not run. Keeping the source owned after transfer must
fail the unconditional refusal test. Treating a join as definitely owned
when only one incoming edge owns it must fail the conditional test.

### S3-INIT: Definite initialization before a read

Dependencies: Core load/store semantics; verified object incarnation, byte ranges and initialization state, plus control-flow predecessors and entry facts. Use S1-SLICE or S1-HANDLE where the access is derived from either.

Premise: The L2 checker knows the byte range read, or can check that range
against runtime initialization metadata. The proof tracks only writes
known to cover the range for the same object incarnation. Entry facts come
from initialization or validated contracts, not from allocated storage.

State transition: Successful writes mark exactly the bytes written; fresh
storage starts uninitialized except for bytes actually initialized.
Intersect definitely initialized bytes at reachable joins and compute a
sound loop fixed point including the entry path. A read may proceed only
with a static proof or a successful runtime check for every byte read.
Refuse a provably uninitialized read; a failed guard traps before loading.

Compiler rule in a file with `#pragma cx safe`: a read of a
local is refused with `CXM-E293` when a path that the compiler follows reaches
it without a write, such as `if (c) x = 1; return x;`. Some writes are not
followed exactly, for example an element
with a run-time subscript, an out-parameter that the called function writes on
some of its paths, and a write by code that the compiler does not see, such as
`sscanf`. A `memset` or a copy over the whole object, a loop with a constant bound
over all elements of an array, and what a called function writes on every path
count as writes. A read whose only doubt is such a write gives
the warning `CXM-W293`, and the whole local is filled with zero at its
declaration, so the read never sees old stack contents. When that fill does not
cover every path to the read, because a `goto` or a `case` enters the scope
behind the declaration on one of them, the read is refused with `CXM-E293`. A
`goto` or a `case` behind which the local is not read any more changes nothing.
The zero makes the read defined, not right: treat the warning as a fault to look at.

A `.cx` file without the pragma is looked at by `cx check` alone; a compile and a
run do not check it and say nothing. Nothing is refused or filled in it. `cx check`
warns, with file and line, only of what it can prove: `CXM-E293` where no path to the read writes the local, or where
a path without the write needs no other choice than whether the write runs;
`CXM-E292`; and a use after free or a double free under the same rule. Everything else is not
proven either way and silent: no warning does not mean no fault. `cx check` ends
with the number of reads of locals that are not proven to have a value, in the files it was given, and
`cx check --unproven FILE` lists each with file and line. It also names each function
that returns an owned block without `#pragma cx owns`: that is no fault, so it is not
counted, and `cx check` alone does not say it. Modules below `CX_PKGS`,
or below `repos/cx-pkgs` in the home directory, are silent when a program uses them,
also through a link; they warn when `cx check` is given the file itself.

What is followed for a released pointer is the name of a local variable in the function that releases it: `free(p)`, then
a use of `p` or a second release, on every path and round a loop. Not followed, in no mode of the static check, are these
(measured on 2027-01-01): `p` is released by another function of the program; `p` was copied to `q`, or `q = p + 1`, and one of them is
released and the other used; the pointer stands in a member of a structure, in an element of an array, or in a file-scope variable;
`realloc(p, n)` succeeded and `p` is used. Such a program gets no message, also in a file with `#pragma cx safe`, and the
number that `cx check` prints does not count these places: it counts reads of locals whose first value is not proven. `cx run
--check` stops at each of these uses with `heap-uaf` or `heap-uaf-after-realloc` when the run reaches it.

Preserved invariant: A byte in the definite set has been initialized on
every represented path. For other bytes, a successful shadow check
establishes the same fact for the executing path and current incarnation.

Exclusions: Initialization alone does not establish a valid type
representation. Padding, union reinterpretation, and opaque writes are
not assumed to initialize an entire object.

Red-first test: Store to only one byte of a two-byte array, then read the
other; require refusal. Also test a conditional store followed by an
unconditional read, with the unstored path trapping before loading.

Valid control: Use a branch with a different initializing write on each
arm; both executions must return the value written by the chosen arm.

Mutation result: Not run. Treating a partial store as initializing the
whole object must fail the first refusal test; changing intersection to
union must fail the unstored-path trap assertion.

### S3-NULL: Non-null proof before dereference

Dependencies: Validated `cx_opt` representation, value identity, control-flow edge refinements, and clobber or alias facts. Liveness, range and permission are separate access obligations.

Premise: A `cx_opt` represents absence or a present, non-null reference.
A null or presence test refines only the tested value on the corresponding
control-flow edge. A reassignment or possible clobber kills facts about
the affected place unless the exact tested value is still available.

State transition: Refine on the non-null or present edge and unwrap the
same value. Dereference only with that proof, another valid non-null
contract, or a guard of the exact operand before address formation and
access. Refuse a provably null or absent dereference; trap if the runtime
guard fails. Do not evaluate the operand twice.

Preserved invariant: Every dereference admitted by this rule uses a
non-null reference. A dominating test establishes the fact only along
paths where it is true and still applies to the dereferenced value.

Exclusions: Non-null does not imply liveness, bounds, alignment,
initialization, or permission. Unvalidated FFI cannot supply a non-null
fact, and a `cx_opt` import must uphold its representation contract.

Red-first test: Prove an optional value present in a branch, assign absence
inside the branch, then dereference; require refusal. For an input whose
presence is unknown statically, require an absent-path trap before access.

Valid control: Unwrap and read on the present edge, return a sentinel on
the absent edge, and check both outcomes.

Mutation result: Not run. Preserving the presence fact across assignment
must fail the refusal test. Bypassing the runtime guard must fail the
absent-path trap assertion.

### S3-SWITCH: Exhaustive enum dispatch

Dependencies: Core dispatch and control-flow semantics; promoted controlling type, closed-domain proof or guard, and converted case values. No owner-stage lemma.

Premise: Analyze the domain of the promoted controlling value at the
dispatch. A finite closed domain must be proven or validated before it
can be used. A C enum type alone does not prove that a cast or import
produced a declared enumerator. Count aliases by value, not by spelling.

State transition: Evaluate the controlling expression once. Compare the
domain to the set of converted case values. Admit dispatch with a
`default`, or with every value of a proven or guarded closed domain
covered. Refuse a missing reachable value in a default-free switch; a
runtime domain guard must trap out-of-domain values before dispatch.

Preserved invariant: Every admitted dispatch selects a matching case or
the `default` edge. The checker does not silently treat an unmatched
value as completion of an exhaustive switch.

Exclusions: This is a dispatch property, not a prohibition on case
fallthrough or a proof of what case bodies do. It does not close the
domain of unrelated C integer switches.

Red-first test: Omit a distinct member of a closed domain without
`default`; require refusal. With all declared values covered, provide
an out-of-domain value through a guarded import and require a trap.

Valid control: Dispatch every distinct declared value, including one
with two names, through a default-free closed switch. Also accept an
open-domain value with `default` and check its result.

Mutation result: Not run. Treating a nonempty case set as exhaustive must
fail the missing-member refusal test. Trusting the enum tag instead of
the guarded domain must fail the out-of-domain test.

### S3-CLEANUP: Deterministic owner release on scope exit

Dependencies: S3-MOVE for transfer and moved-place facts, S3-BORROW for release authority, S1-HANDLE or S1-REGION for the corresponding release operation, and a complete scope-exit graph with validated cleanup effects.

Premise: An owner type bound to `#pragma cx cleanup(fn)` has a cleanup
contract: `fn` consumes one live owner, completes normally, and obeys its
declared effects. The L2 control-flow graph identifies every scope crossed
by an exit edge and tracks which owner places are live on that edge.

State transition: Evaluate a return expression and perform any ownership
transfer before cleanup. On each admitted scope-exit edge, consume the
remaining live local owners in reverse declaration order within each
scope, innermost scope first. Skip moved, released, and never-initialized
places. For path-dependent liveness, consult the actual owner state.
Transfer control only after the edge's cleanup actions have completed.

Preserved invariant: No normal scope exit loses a live owner or frees it
twice. At each cleanup step one live owner is consumed and associated
references are invalidated. The prescribed order is deterministic for a
given path and leaves owners in retained scopes and transferred results
untouched.

Exclusions: Terminal traps are not resumable scope exits and this rule
does not promise unwinding on them. Nonlocal transfers without modeled
edges, process termination, and cleanup callbacks that escape or fail
require separate contracts. Returning a borrow into a scope being cleaned
cannot be justified by cleanup ordering.

Red-first test: Record the release identities and order on a nested
early return, a `break`, a `continue`, an outward `goto`, and ordinary
fallthrough. Require every live exiting owner to appear exactly once in
the expected order on each edge. Exercise an error return and a
conditional move before a join.

Valid control: Return one local owner by transfer and check only the
other locals are cleaned. The caller must still use and release the
transferred owner exactly once. In the conditional case, check that the
move path skips the local cleanup and the retained path performs it.

Mutation result: Not run. Dropping cleanup on any tested edge, reversing
the prescribed order, or cleaning a moved owner must fail the trace or
ownership assertions.
