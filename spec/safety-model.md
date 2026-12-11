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
