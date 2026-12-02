# `tests/conform/` — Public Conformance & 6-Target Smoke Suite

Fast (<30 s) public verification suite run by `cx test` on `partnernetsoftware/cx` releases:

1. **Module & Pragma Conformance:** `module` stem rule, `use` symbol filtering, `as` aliasing, cycle rejection, and `#include` / `dock` boundary enforcement.
2. **Core `std` Contract Smoke:** UTF-8 path handling, `-errno` negative return codes, `sy_poll` deadline bounds, and `mm_*` / `tx_*` bounds checks across `{lnx, osx, win} × {x86_64, arm64}`.
3. **CLI & Package Resolution Smoke:** `cx run` argument isolation, `cx build` native output across 6 targets, and `cx.lock` SHA-256 verification.

## Linux host-driver suite

Run from the CX checkout root after building both APEs:

```sh
cx tests/conform/check-host-drivers.cx --
```

The suite uses `gcc_cx.com` and `clang_cx.com` independently. Each builds and runs the `HOST_RUN` and `HOST_MIXED` checks, finds a quoted header passed through `-iquote DIR`, then builds its own native driver in one invocation and uses it to compile the same probe. The probe must exit with status 23. Both drivers must pass; a failed stage prints the driver, stage, and exit status.

To test artifacts outside the checkout, pass both absolute paths after `--`. The existing checks remain available for running one case at a time.
