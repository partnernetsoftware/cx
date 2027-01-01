# Release train

Do not start the next phase on an incomplete receipt. One integrator controls the version branch and publication sequence.

1. **Preflight.** Use the authorized version worktree. Run [`tools/check-workspace.cx`](../../tools/check-workspace.cx) against the checkout and confirm there are no unauthorized worktrees or temporary repositories. Check free space, active jobs, the version and the exact package pin in `~/repos/cx-pkgs` (or `$CX_PKGS`). Confirm bootstrap paths, intended target set and release-note ownership. Record the existing installed asset and the rollback path before any public change.
   - When opening a new version, update [`build/bootstrap-pin.tsv`](../../build/bootstrap-pin.tsv) to the just-published tag and the SHA256 of its signed `cx.com`. Run [`tools/check-bootstrap-pin.cx`](../../tools/check-bootstrap-pin.cx) with `CX_BOOTSTRAP_BIN` pointing to the verified public download before integrating changes.
2. **Integrate.** Use [`tools/prepush-gates.cx`](../../tools/prepush-gates.cx) and the one [`facts/prepush-gates.tsv`](../../facts/prepush-gates.tsv). Run full mode for local push evidence; CI mode runs the repository-only gates. Require all selected receipts, including `ddc` (two old releases), the self-host fixed point, six-target cross-gen and behavioral checks, within their published limits. A passing subset cannot qualify the full gate.
3. **Freeze.** Record the commit, package pin, bootstrap digest, gate results and candidate digests. Do not reuse old receipts after changing a frozen input. Schedule native CI for Linux, macOS and Windows on both architectures and verify the blocking cells on the same commit. A cross-gen byte comparison does not qualify native execution.
   - **Mandatory ordering before tagging:** run the second Tape freeze `workflow_dispatch` on the frozen version branch **before** creating the release tag `vX.Y.Z`. CI refuses a second freeze `workflow_dispatch` if `refs/tags/vX.Y.Z` already exists.
4. **Sign off.** An independent verifier checks the candidate, matrix, asset checksums, and English notes: fixed-in table, generated platform section, named known issues and unrun scope. Check the expected blockers and release metadata with [`tools/release-gate.cx`](../../tools/release-gate.cx) where applicable. Use the candidate under review, not an installed executable from an earlier release.
5. **Publish and read back.** Follow the repository release workflow, creating `vX.Y.Z` only after both Tape freeze runs (push and second `workflow_dispatch`) are green on the frozen commit. Promote the verified asset, then download the public bytes and compare the checksum and version with the signed receipt. Only then switch the local `cx`; retain the prior executable for immediate rollback.
6. **Recover or close.** On failure record the first failed receipt, identity and rollback action. Stop promotion when verification fails. If already public, withdraw or correct the announcement under the coordinator and restore the prior local executable; do not silently overwrite a released asset. Resume from an admissible checkpoint with the same inputs, or freeze a new identity and requalify affected evidence. After success, update current status in [`prd.md`](../../prd.md) and retire only finished owned scratch paths.

## CI throughput and release scope sizing

1. **Per-release CI telemetry.** Record each release's median CI queue time, median wall-clock duration, and batch cycle time (from lane push to version-branch landing) in a repository `facts/` table; do not put internal CI timing telemetry in public release notes.
2. **Batch-count sizing.** Size the next release's batch count from the previous release's measured median batch cycle time, not from CI wall-clock duration alone.
3. **Scope growth cap.** Planned scope may grow by at most 25% per release (scope reduction is uncapped), and only when the previous release landed with zero regressions and Nightly stayed green throughout. P0 fixes and Rule 4 backfills always take priority and do not count against planned scope items.
4. **Runner policy.** Routine macOS development CI runs on self-hosted runners for throughput. Freeze candidates (`lane/freeze-v*`), `v*` tags, and publication gates stay on GitHub-hosted runners. `main` uses hosted runners too, but its osx/arm64 cells may run on the self-hosted M4 (repository variable `CX_MAC_ARM_MAIN_RUNS_ON`) while GitHub has no hosted machine to give; the runner receipt in the log says which machine was used.

## Fewer hosted runs

Agreed by the owner, cc and agy-pm on 2026-12-31. Hosted machines give the last proof; they are not the place to look for faults. On that day 127 hosted runs
had six red ones with four causes: two would have been found by running the matching gate on the local machine, one by running a changed tool once,
and one (an arm64 build about 3 % slower) only by a measurement on arm64. No release criterion changes by this section.

1. **One screen before a push.** One command takes the list of changed files and runs, on the local machine, the gates that only hosted jobs run
   and that a change of these files can turn red. The list of those gates is read from the workflow files, never copied by hand. The same command runs the
   macOS and Windows programs in emulation ([`tools/check-emulated-targets.cx`](../../tools/check-emulated-targets.cx)) and the arm64 programs. A gate that cannot
   run here is printed as `NOT RUN`, not left out.
2. **arm64 instructions, parent against candidate.** `cx-darwin` (cx-pkgs) runs the osx/arm64 compiler on a software arm64 CPU, on an x86_64 host, and prints the
   number of instructions (`XNU_A64S=1`, the translator, for both). Both compilers build the same sources for osx/arm64. One run takes about 25 seconds, and two runs differ by less than
   0.00001 %. It is a **hint, not a limit**: more than 1 % over the parent is printed and somebody looks at the reason; the push is not refused.

   Measured on 2026-12-31 with the sources of `0be9010b`, each against the one before: `0cf73538` +14.91 %, `994e3fbf` 0.00 %, `70282b93` +0.17 %, `456eff45` +0.02 %. Two things follow.
   It does **not** find the slower arm64 build of that day: the hosted job saw about 2.5 % in time at `0cf73538` and 0.3 % after the repair in `994e3fbf`, and the count is the same
   for both. And the step of 14.91 % is not explained: the hosted time does not show it, and the same work on x86_64 takes 0.4 % more instructions in v0.5.163 than in v0.5.162.
   The count becomes a limit only when that step is explained and a fault that the hosted job found is found here, too. It is not time, and it is not lnx/arm64.
3. **The same tree is not waited for twice.** When a lane head is green and the version branch moves to a commit with the same tree, the runs on the
   version branch still start, but the next lane may be pushed while they run. A red one stops everything, as today. This does not hold for the freeze commit, a
   tag or `main`: there every blocking cell is green on that exact commit first.

What an emulator says is marked `EMULATED` and is never a receipt: a green screen permits a push and nothing else; a difference between the screen and the hosted run is
reported to the owner of the emulator. The table of CI telemetry above gets two more columns, hosted runs per release and red runs that the screen would have found;
they say whether this section works.

## The compiler itself in cxsimu before every push

`cxsimu` is the name for the tools that run one program of another system without that system: `cx-win32` (later `cx-windows`) and `cx-darwin` in cx-pkgs. The screen
above runs small language programs with them. This one runs the compiler of Windows and of macOS. It is a screen, not a receipt: the hosted jobs stay.

Measured on 2027-01-01 on a Linux x86_64 machine, each target building itself from `src/selfhost-sources.txt`, without the cache of the front end:

| Target | Small cases: exit 7, exit -5, a crash, a missing file, much output | It builds itself | Open |
|---|---|---|---|
| win/x86_64 | right | 3.7 s, the same bytes as the cross build | the gates that need `whoami`, `icacls` and `dumpbin` |
| osx/x86_64 | right | 3.4 s, the same bytes as the cross build | the cx-pkgs branch `osx-stack` is not merged |
| osx/arm64 | right, but an access to address 0 does not fault | 29.5 s, the same bytes as the cross build | the same branch; address 0; speed |
| win/arm64 | not possible yet | not possible yet | the loader for arm64 programs |
| lnx/arm64 | not tried | not tried | `cx-linux` |

| Step | Done when | Who |
|---|---|---|
| 1. A tool for win/x86_64 with the small cases of `tests/README.md` and the self build | done: `tools/screen-cxsimu-win.cx` is red for `3ab67468`, green for `2c1b3e9b`, 8 seconds | the base team |
| 2. The same tool for osx, both processors | built: `tools/screen-cxsimu-osx.cx`, 37 seconds; it names address 0 on arm64 as a known gap and asks for the removal of that line once the gap is closed | the base team |
| 3. Programs that a shell starts run in `cx-darwin`; address 0 faults on arm64 | `check-module-visibility` runs its 994 cases there unchanged | cx-pkgs, v0.5.166 or the first days after it |
| 4. Our own Windows gates run in it unchanged | `tools/check-win-heap-check.cx` gives 6 of 6, and `tests/time-family/run.cx` runs with a reader of the import list | cx-pkgs, v0.5.167 |
| 5. It is part of the one screen before a push | a push to a lane names its result | the base team, v0.5.167 |
| 6. win/arm64 programs | the small cases are right in v0.5.167; the compiler builds itself with the same bytes in v0.5.168 | cx-pkgs |
| 7. lnx/arm64 programs | the small cases are right in v0.5.166 or right after; the compiler builds itself with the same bytes in v0.5.167 | cx-pkgs |
| 8. The software arm64 CPU is faster | the self build for osx/arm64 takes less than 29.5 s on the same machine | the cxemu line, after the merge of `osx-stack` |

The versions of the steps of cx-pkgs are targets: the state of cx-pkgs that goes with that version of the compiler. Nothing of this table is dropped; a step that slips gets a new
version here.

What it is worth is counted, not assumed: for every red hosted job of Windows or macOS from step 1 on, the train's notes say whether this screen had shown it, could have
shown it, or cannot (time, threads, limits of the real system). After two releases the count decides in which order the rest is built.

The first count was made on 2027-01-01 with the red runs since 2026-12-30. Eleven heads were red, six of them on Windows or macOS:

| Heads | What a replay in cxsimu says |
|---|---|
| `3ab67468` | caught, 8 seconds |
| `23a374c3`, `5cfb9869` | not a fault of the compiler: the step that records old results failed |
| `33bba30b` | the check does not run yet: a program started through `/bin/sh` (step 3) |
| `8aac19af` | the case runs and is not red; the full check ends in a time limit on arm64 |
| `9e64c257` | only the missing `dumpbin` is seen (step 4); its arm64 half does not run (step 6) |

So one of six is caught today. A slower compiler (three heads) and the different settings of the hosted machines (two heads) cannot be seen with cxsimu. For those a third
screen runs the checks that a change touches as a hosted machine does: the source tree read-only, no `cx` in `PATH`, an empty temporary directory, and the instruction count of
the compiler against its parent. It is accepted when it is red twice for `2c1b3e9b` and green for `2b5fcba9`.

## A batch of macOS checks leaves the lane

The layers are named in `tests/README.md`. A batch is a fixed list of cases. It may run on `cx-darwin` instead of a hosted Mac **in the lane of a train** when all of this holds:

1. Ten runs in a row, on ten different heads of the compiler, gave the same exit code and the same output for every case as a real Mac with the same program. A case that
   did not start, or called a function that `cx-darwin` does not have, is not the same.
2. At least three faults that a real Mac found earlier are put back one at a time, and the batch turns red on `cx-darwin` for each.
3. The batch does not ask about time, threads, signals, memory order of arm64, loading, signing or limits of the system. Those stay on a real Mac.

After the move the real Mac still runs the whole batch on every head of the version branch, and on the freeze commit, the tag and `main` it is green on that exact commit first.
A lane that is green through `cx-darwin` lets a train land and is still no receipt; the next train waits until the real Mac is green on the landed head.
One difference between the two sends the batch back, and the ten runs start again. When our machine is offline the batch runs on a hosted Mac; it is never skipped.

Measured on 2027-01-01 over the last 12 or 13 finished runs of each job: `macos-arm64` waited 3 seconds in the middle (at most 163) and `macos-x86_64` 10 (at most 180); `linux-x86_64` takes the longest, 370 to
838 seconds of work. So in this repository the move saves little waiting today. Its use is that a fault is seen before the push. No batch has moved, and none has a version yet.

## Dates of known faults

A row in a list of exceptions (a known fault, a test that does not run, a raised limit, a declaration that waits) says when it ends. A date that is only moved on hides
the fault: in `cx-pkgs` the row of `ports/curl/tests/check-curl.cx` got 14 different dates between 2026-12-15 and 2027-01-01, one with almost every new compiler.

1. Every row names the cause, one person or seat, and the version in which it ends. "Still fails" is not a cause.
2. The date is moved once at most, and the change that moves it says what was tried since. After that the row is repaired, or the test is removed
   with its reason, or the row becomes a lasting limit that the documents name. The change of the compiler version in `cx-pkgs` does not move dates.
3. When a version opens, its scope page lists the rows that end in it, each with a seat.
4. At the freeze the page says for each of them: repaired, removed, or a lasting limit.

The cx prepush gate `expiry-moves` watches the dated rows in the exception, declaration, target and test tables, and the dated raise notes in the ratchets.
It uses the opening of v0.5.166 as its history floor and follows merged commits. The table path and the row's case, symbol or recorded raise identity stay the same when an owner or reason changes.
Deleting a row does not give it a second move. Commit a first date change with a nonempty `Expiry-Reason:` trailer describing what was tried before running the gate.
The separate expiry checks still enforce when a row is due. A checkout without the history back to the floor cannot qualify.
