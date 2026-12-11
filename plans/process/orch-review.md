# Review and disposition

## Intake

Record the proposed patch digest, parent, source/package/bootstrap identities, commands, exit codes, PASS set, and raw logs. Preserve the unfixed failure before examining the green result. A reported red is evidence; only rerun when attribution is missing, a different input changes its meaning, or a new fixture needs proof. Check that the sealed patch contains every promised path, especially generated files and test registration. Unverified material may be used to explore a problem; it is not intake evidence for landing.

## Challenge the proof

- Compare the changed behavior, including stdout, stderr, return status and side effects as applicable. For a compiler change compare defined behavior with host `cc`. Use independent fixture values, not assertions that only echo the implementation or test for its source text.
- Verify that the test reaches the intended path. Remove or mutate the relevant behavior in an isolated projection; the specific assertion must fail. A command that does not run, a compiler crash or a malformed receipt is not a killed mutant. Keep the survivor list and explain genuine equivalences.
- For subprocess or lifecycle changes, inject stale identity, reused identity, unavailable data and deadline cases as appropriate. Distinguish normal failure from refusal, timeout and unconfirmed cleanup. A different exit status with the same text is still a difference.
- Check named refusals and skips one-to-one, and verify actual counts against catalog counts. Never convert an unexpected difference into an unqualified skip. For a silent wrong value or crash, also check public versions, real consumers, the construct family, and all applicable targets.
- Confirm a known baseline on the same inputs if an infrastructure failure is under adjudication. Inspect the emitting branch before blaming host load. Compare qualified candidate evidence on the exact revision; cross-compilation is not native behavior.

## Decide

Use `LAND` only when admissible evidence covers the contract. `LAND WITH FIXES` specifies exact narrow changes and their rerun requirements before landing. `BLOCK` lists each broken contract with command, input and raw failure. Keep non-blocking work out of the landing list. After two rounds with an unresolved blocker, split a self-contained green subset or return a smaller contract; do not remove assertions, widen refusals or extend deadlines to break the tie. The integrator reruns the shared gates on the exact integrated tree; the independent verifier checks the resulting identity.
