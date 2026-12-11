# Pipeline lessons

Turn an incident into a reproducible cause, the earliest reliable guard, and a measured change. Use evidence from the current cx pipeline; historical durations or result counts are not current baselines.

| Symptom | First question | Smallest useful change |
|---|---|---|
| Late deterministic refusal | Which precondition could be checked before construction? | Add a named fail-closed preflight where the missing fact is first known. Verify both good and bad inputs. |
| More checks selected than the write domain needs | Which selector or shared input caused the expansion? | Report selected/eligible/executed counts and attribute fan-out; separate inexpensive preparation from native behavior without shrinking either contract. |
| Warm builds repeat expensive work | Are the exact inputs and applicable target unchanged? | Reuse content-addressed preparation artifacts with verified identities. Never cache a gate verdict as a substitute for execution. |
| Parallel gates interfere | Which resource is mutable or saturated? | Separate output/log/temp roots and gate reads from writes. Share the frozen bootstrap and material, then run independent checks in parallel. Preserve the command budget. |
| Passing check misses a broken producer | Is the real producer exercised or only a handwritten receipt? | Run it under its real identity and inspect the produced artifact. Add a negative control that fails for the missing contract, not a substitute detection path. |
| Silent count discontinuity or unexplained skip | Did the tool run the whole catalog and parse its output? | Assert directory/table parity, put each allowed refusal or skip in the matching ratchet, refuse empty/unparseable output and report missing cases. |

Record wall time by phase and distinguish cold construction, material verification, loading, execution and output validation. Compare runs on the same input, target and relevant host conditions; report unmeasured phases as such. A high-load timeout is not permission to extend deadlines. Look in [`facts/prepush-gates.tsv`](../../facts/prepush-gates.tsv) before proposing a second list; fix the shared gate or scheduler when the defect affects local and CI execution alike. Publish the first failure and owner before optimizing throughput. Escalate when known limits require a change in design rather than a larger window.

A good incident report contains the candidate and package identities, the raw red line, a baseline or counterexample that rules out the wrong diagnosis, the chosen guard with a receipt, and the rollback path. Update the current status in [`prd.md`](../../prd.md); preserve full evidence where the reviewer can check it but keep it out of the repository's current-state summary.
