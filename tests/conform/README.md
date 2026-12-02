# `tests/conform/` — Public Conformance & 6-Target Smoke Suite

Fast (<30 s) public verification suite run by `cx test` on `partnernetsoftware/cx` releases:

1. **Module & Pragma Conformance:** `module` stem rule, `use` symbol filtering, `as` aliasing, cycle rejection, and `#include` / `dock` boundary enforcement.
2. **Core `std` Contract Smoke:** UTF-8 path handling, `-errno` negative return codes, `sy_poll` deadline bounds, and `mm_*` / `tx_*` bounds checks across `{lnx, osx, win} × {x86_64, arm64}`.
3. **CLI & Package Resolution Smoke:** `cx run` argument isolation, `cx build` native output across 6 targets, and `cx.lock` SHA-256 verification.

## Linux host-driver check

After building the two APEs, run this from the checkout root:

```sh
export CX_ROOT="$PWD"
tmp=$(mktemp -d)
for tool in gcc_cx clang_cx; do
    sh "./$tool.com" tests/conform/check-host-run.cx -o "$tmp/$tool-check" || exit
    "$tmp/$tool-check" "$CX_ROOT/$tool.com" || exit
    sh "./$tool.com" tests/conform/check-host-mixed.cx -o "$tmp/$tool-mixed" || exit
    "$tmp/$tool-mixed" "$CX_ROOT/$tool.com" || exit
done
```

`HOST_RUN pass=2` covers `-run` argument separation, child exit status, and removal of the private run directory. `HOST_MIXED pass=2` covers shared compile options on `.cx` and `.c` and rejects mixed `-c` without changing the existing output.
