# P5 design: one IR for both arms, built on tape

> Note: Superseded for default-backend scheduling and D1–D9 decisions by the merged plan `company-dev-hub/docs/products/cx-tape-default-backend-plan.md` (company-dev-hub PR #4).

North Star dimensions: D4/D5/D6/D8 (`-run` speed, compile speed, generated code speed, portability).

Status: design by cc, 2026-12-11. Commit as `plans/p5-tape-ir-design.md`; update `prd.md` roadmap
rows P5 and P6 in the same commit. Ordering constraint from the owner: logic-arm stability first
(agy2 runs production on cx); every P5 step must keep DIFF_ORACLE, SYNTAX_MATRIX, TCC, REAL_CORPUS,
conform and the C99 feature map (P4) unchanged or better on all six targets.

## 1. Problem

The logic arm has no IR. `src/cx_codegen_x86_64.cx` (15k lines) does lexing, parsing, typing and
x86_64 emission in one pass; `src/cx_codegen_arm64.cx` re-implements much of the same semantics.
Consequences seen this week: the same bug class fixed twice (static locals, printf varargs, compound
literals, float ++/--), no place for optimisation, failures localised only by bisecting commits.

The nn arm (unisacc) already has a proven target-neutral IR, tape: a linear record format with a
frozen 71-opcode set (opset 1), 8 virtual registers, text and binary (tapebin) forms that round-trip
byte for byte, content hash, source-location frames, strict rejection, lowered to six targets.

## 2. Decision

Tape becomes the contract between front end and back ends for both arms.

```
C / .cx source
  -> front end (preprocess, parse, type check)          logic arm: new module; nn arm: e2/e1/e3
  -> tape (text and tapebin)                            shared contract, checked format
  -> lower per target (ABI, registers, relocations)     logic arm: table-driven; nn arm: lower nets
  -> image (ELF / Mach-O / PE)
```

Later, a typed structured mid-level IR (L2) sits above tape for optimisation and semantic checks.

## 3. Phases

| Phase | Content | Exit criterion | Earliest |
|---|---|---|---|
| T0 spec | Migrate tape spec into cx: `spec/tape-v1.md` (English), opcode/shape table `facts/tape-opset1.tsv`, record table `facts/tape-records.tsv`, from unisacc `docs/tapebin-v1*.md` and shape/record TSVs. Reader/writer/validator `tools/tape.cx` (text <-> tapebin, round trip, reject rules) with `check-tape.cx` using unisacc example tapes as fixtures. | round-trip and rejection checks green; no product change | v0.5.104 (docs and tools only, no risk) |
| T1 logic back end on tape | New `src/cx_lower_*.cx`: tape -> x86_64 and arm64 images, driven by tables (ABI, register map, relocations). Fed by tapes produced by the nn arm (from `nn/` regeneration) as an oracle input. | for every tape fixture, the logic lower output runs identically to the nn lower output on six targets | after P3/P4 S1-S2 land |
| T2 logic front end emits tape | Split parse/type from `cx_codegen_x86_64.cx` into `src/cx_front*.cx` emitting tape; behind a flag `--via-tape`; default path unchanged. | with `--via-tape`, all suites and the C99 map equal to the default path on six targets; REAL_CORPUS byte-identical outputs | after T1 |
| T3 switch default | Per platform (Rule Y, AGENTS.md section 6): `--via-tape` becomes a platform's default once the full backend-split matrix has zero default-only std modules for it, with the old path kept as `--legacy-codegen` for one release; until then the legacy backend stays that platform's main backend. Then the old emitters are deleted. | one release in production (agy2) with zero regressions, then removal | after T2 |
| T4 opset 2 | Append-only: unbounded virtual registers (SSA form) and operand widths (8/16/32/64); lower gains register allocation. Opset 1 tapes keep working. | measurable speed gain on `bench/` with all suites unchanged | after T3 |
| T5 L2 | Typed structured IR above tape for constant propagation, CSE, loop work and semantic checks. | speed and code size gains, suites unchanged | after T4 |

## 4. Two-arm cross-check (why this also brings the nn arm back)

- Same C input: logic front end tape vs nn e3 tape (canonical text) must match, or differences are
  classified in a table like the oracle baselines.
- Same tape: logic lower vs nn lower must produce images that behave identically.
- Each layer is printable and diffable, so a failure names the layer instead of a commit range.

## 5. Rules

- No change to the default compile path before T3; T0-T2 are additive.
- Each platform has one main backend. A platform's default switches to Tape only when it has zero
  default-only std modules in the full backend-split matrix (`tools/check-backend-split.cx`,
  `facts/backend-split.tsv`); until then the legacy backend stays the main backend there.
- Tape format changes only by appending in a new opset; frozen fields never move.
- Platform differences live in lower tables, not in code branches.
- Every phase lands with red-first tests and keeps all gates at least as good.
- REAL_CORPUS (agy2) must be byte-identical between paths before any default switch.

## 6. Risks

- Front-end extraction from a 15k-line file is the largest change in cx so far: do it by moving
  code, not rewriting, and compare tape output against the nn arm continuously.
- Tape opset 1 is 64-bit and 8-register: T1-T3 may be slower than today's direct emission; accept
  that until T4, but measure on `bench/` every phase and report.
- The nn lower nets depend on unisacc artefacts: T1 uses them only as an oracle through the `nn/`
  regeneration; cx never depends on unisacc code.
