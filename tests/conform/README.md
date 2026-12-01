# `tests/conform/` — Public Conformance & 6-Target Smoke Suite

Fast (<30 s) public verification suite run by `cx test` on `partnernetsoftware/cx` releases:

1. **Module & Pragma Conformance:** `module` stem rule, `use` symbol filtering, `as` aliasing, cycle rejection, and `#include` / `dock` boundary enforcement.
2. **Core `std` Contract Smoke:** UTF-8 path handling, `-errno` negative return codes, `sy_poll` deadline bounds, and `mm_*` / `tx_*` bounds checks across `{lnx, osx, win} × {x86_64, arm64}`.
3. **CLI & Package Resolution Smoke:** `cx run` argument isolation, `cx build` native output across 6 targets, and `cx.lock` SHA-256 verification.
