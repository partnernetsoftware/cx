# P4 design: checkable specification and conformance map

North Star dimensions: D1/D2/D3 (C99 conformance, POSIX/libc conformance, correctness evidence).

Status: design by cc, 2026-12-11. Commit as `plans/p4-spec-design.md` with the first P4 slice.
Inputs: `docs/BLUEPRINT.md`, `spec/cx-language-spec.md` (14 clauses, 0 referenced by any test),
`p4-spec-clause-readiness.md`, owner direction: the test suite is the most important asset because
agy2 runs production on cx.

## 1. Problem

The spec is prose; nothing fails when a clause has no test, when a test covers nothing in the spec,
or when cx silently stops supporting a C99 construct. "cx compiles C99" is not measurable today:
there is no list of C99 features with a status per target.

## 2. Deliverables

1. Spec clauses are machine-addressable and each normative clause maps to gates and tests.
2. A C99 feature map: every C99 language subclause and library header has a status
   (supported / partial / refused) per target, backed by tests.
3. Tests declare what they cover; coverage tables are derived, not hand-maintained.
4. The std API spec lives in cx-pkgs and is checked there.
5. Release notes carry a generated coverage line.

## 3. Formats

Spec headings (source of truth stays the markdown): `### CX-L-1 Source language`. Clause ids are
stable; removed clauses become `### CX-L-1 (withdrawn)`.

Test tag, first comment line of any test file (oracle, matrix generator family, conform, tcc import):
```
/* covers: C99-6.5.2.5 C99-6.7.8 CX-S-2 */
```
The syntax-matrix generator emits the tag per family.

`facts/c99-features.tsv` (hand-written rows, statuses checked by tools):
```
id	title	status	targets	note
C99-6.4.4.2	floating constants (incl. hex float)	supported	all
C99-6.5.2.5	compound literals	partial	all	nested aggregate in expression context refused (#tbd)
C99-6.7.2.1	bit-fields	partial	arm64	see syntax-refuse-baseline
C99-7.19	stdio.h	partial	all	list of functions in facts/c99-lib-stdio.tsv
C99-6.10.3	macro replacement	supported	all
```
Granularity: C99 clause 6 subclauses (6.2 to 6.10) at the level of numbered sections such as 6.5.2.5,
and clause 7 per header (7.1 to 7.26), with a per-function sub-table for headers marked partial.

`facts/spec-coverage.tsv` is generated (`tools/gen-spec-coverage.cx --write|--check`) from spec
headings, `facts/c99-features.tsv`, test tags, refuse baselines and the gate table:
```
id	kind	normative	tests	refuse_tests	gates	targets_proven
```

## 4. Rules enforced by `tools/check-spec.cx` (new gate in `facts/prepush-gates.tsv`)

- R1 Every normative CX clause and every C99 row with status supported or partial has at least one
  test tagged with it that runs on all six targets (native CI evidence for `targets_proven`).
- R2 Every row with status refused or partial has at least one test asserting the refusal
  (diagnostic text) and a matching row in a refuse baseline.
- R3 No test tag names an id that does not exist; no clause or row is left without a status.
- R4 A status may move refused -> partial -> supported freely; any move the other way requires a
  `regression:` line in the commit message and fails the release gate until reverted or justified
  in the notes as a Known issue.
- R5 The generated `facts/spec-coverage.tsv` equals a fresh regeneration (`--check`).
- R6 Release notes contain the generated line:
  `C99 language: S supported, P partial, R refused of N subclauses; library: ...; CX clauses: all mapped`.

## 5. std API spec (in cx-pkgs, per AGENTS.md section 2)

- `std/api.tsv` in cx-pkgs: `module symbol signature error_model platforms test`. `error_model`
  states the contract explicitly, e.g. `-1+errno`, `NULL+errno`, `returns-negative-errno` (the last
  is forbidden for new APIs).
- Generated from `#pragma cx export` lines plus a one-line doc comment above each export;
  `tools/gen-std-api.cx --check` in cx-pkgs fails on any export without a row, row without export,
  or row without a test.
- cx consumes it only through the pin; `CX-S-4` maps to the cx-pkgs gate run at the pinned commit.

## 6. Spec text fixes in this phase

- `CX-M-2` documents `P` rows (`CX_PKGS`) as well as `R` rows, and refers forward to P3 `cx.toml`.
- `CX-L-3` states the data model: LP64 on all six targets, Windows included.
- `CX-S-2` states the error model used by std (`-1` plus `errno`).

## 7. Slices

| Slice | Content | Version |
|---|---|---|
| S1 | heading format, CX-M-2/L-3/S-2 text fixes, `gen-spec-coverage.cx` for CX clauses, `check-spec.cx` R1/R3/R5 for CX clauses | v0.5.104 |
| S2 | `facts/c99-features.tsv` first full pass of clause 6 (language) with honest statuses; tag existing oracle/matrix/tcc tests | v0.5.104 to v0.5.105 |
| S3 | clause 7 (library) per header and per-function tables for partial headers | v0.5.105 |
| S4 | R2, R4, R6 enforced; coverage line in release notes | v0.5.105 |
| S5 | `std/api.tsv` and its check in cx-pkgs (parallel, cx-pkgs side) | parallel |

## 8. How this feeds the test suite

Every `partial` row is a work list: the next fix adds a tagged test and moves the status. The
unisacc imports and the moltbaby/agy2 corpus get tags as they land. Coverage stops being a count of
files and becomes "which parts of C99 are proven on which targets".

## 9. Risks

- Tagging 400+ existing tests is mechanical work: do it with one `.cx` tool that proposes tags from
  the construct families already known to the matrix generator, then review.
- Honest statuses will show many `partial` rows at first. That is the point; do not mark supported
  without tests.
