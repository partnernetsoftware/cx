# Dispatch and integration

[Repository rules](../../AGENTS.md) take precedence. Dispatch independent changes together; serialize only shared write domains and true dependencies.

## Brief

Send one brief with five fields. Decline a brief that lacks a field needed to identify the work or prove completion.

| Field | Required contents |
|---|---|
| Goal | User-visible contract; why it matters; input revision, pins and dependency handoffs. |
| Write paths | Exact paths or table keys, intended base and `.claude/worktrees/v{version}`. Call out exclusive shared files and their integration order. |
| Acceptance | Reproducer and expected red, exact gate command and expected counts, refusal and timeout outcomes, evidence destination. |
| Deadline | Return-by time; stop with partial proof if blocked. Name any external job and its deadline separately. |
| Forbidden actions | No writes outside the domain, no weakening tests/timeouts, no extra branches or git repos, no parallel writes to the same input. |

Check the worktree and the identity of the input before dispatch. A version has one worktree and one integrator. If a baseline projection is needed, extract a named `git archive` into a temporary directory. Use it for baseline evidence or a patch application rehearsal; do not create a repository in it. Library changes are proposed and verified in `~/repos/cx-pkgs` first; the cx unit changes its pin only after the package commit is available and verified. Do not edit a vendored copy as a shortcut.

## Delivery and landing

The worker returns the base revision, write paths, patch and SHA-256, raw red/green lines, relevant negative controls and limits, all known gaps, and any live process IDs. A patch is not ready just because it applies: verify it with the acceptance command in the actual intended tree. A tool change needs a consumer-facing check, not a grep for its implementation. Keep generated tables tied to the facts of that tree.

The integrator checks for concurrent changes and serializes staging and pushes. Reapply on the current base and regenerate affected derived data; use [`tools/prepush-gates.cx`](../../tools/prepush-gates.cx) with the intended inputs. Refuse conflicts with another work domain instead of guessing or silently widening your patch. A newer base invalidates execution proof for the old tree. Report the final revision and evidence; the independent verifier signs the resulting commit. Reserve destructive cleanup for owned, inactive artifacts whose retained proofs no longer depend on them.
