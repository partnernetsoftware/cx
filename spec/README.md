# `spec/` — Formal `.cx` Language & Safety Specification

Holds the normative `.cx` language clauses (`CX-L`, `CX-G`, `CX-M`, `CX-U`, `CX-N`, `CX-I`, `CX-P`, `CX-Y`, `CX-A`, `CX-O`) exported at `v0.2.0`:

- **Surface rule (`CX-L-1`):** `.cx` is a checked modular dialect of POSIX C99—no new keywords, operators, or expression syntax.
- **Directives (`CX-G`):** `#pragma cx module NAME`, `#pragma cx use MOD[::sym [as alias]]`, and L0-only `#pragma cx dock`.
- **Safety progression (`CX-L-0` / `CX-O`):** Deterministic runtime handle generation and bounds checks in `v0.2.0`, advancing to `CXIF` interface effect contracts (`returns_owner`, `consumes`, `borrows_*`, `region`) in `v0.3.0+`.
