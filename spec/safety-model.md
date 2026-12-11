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

### S0-E290: Direct return of an object in the current frame

Premise: a return expression directly produces the address of an automatic local object or the decayed pointer of an automatic local array. The name denotes storage in the current frame, not static storage, an external address carried by a parameter, or heap storage. A successful return would destroy the frame and invalidate the result. The compiler can therefore refuse with `CXM-E290`. `tools/check-safety.cx` checks direct returns of `&local` and a local array, with a returned parameter as a valid control. Alias forwarding, FFI, and whole-program escape analysis are outside this lemma.

### S0-OOB: Array indexing

Premise: the expression accesses an element rather than merely forming an address, and the compiler knows the array object and the length `N > 0` of the indexed dimension. When the index can be evaluated exactly at compile time, `i < 0 || i >= N` justifies a named refusal; otherwise emit a guard. If the index is correctly extended from its actual type to the address computation width, one unsigned comparison at that width, `i < N`, rejects both negative indices and indices at or above `N`. Failure must trap before scaling the index, forming the element address, or loading or storing the element. Success continues without evaluating the index a second time. Removing a guard requires proof of the full range at each access, not just a loop's initial value and upper bound. Unbounded raw pointers, address formation alone, explicit opt-outs from run-time checks, and multidimensional or member forms not yet covered on x86_64 are outside this S0 guarantee.

Validation: check the exit status and diagnostic of the same static refusal on all six targets; run the same dynamic access and its valid control on native hardware or under emulation. Replacing the guard with unconditional success must fail the dynamic rejection test. Emulation is not native acceptance evidence.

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

## S3 safe-module checker

### S3-MOVE: Single-owner transfer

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
