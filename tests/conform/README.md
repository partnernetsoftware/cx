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

The suite uses `gcc_cx.com` and `clang_cx.com` independently. Each builds and runs the `HOST_RUN` and `HOST_MIXED` checks and verifies both `-iquote DIR` and implicit sibling headers. A newly added sibling must immediately shadow a previously used `-I` header. Each APE then builds its own native driver, which must compile the same probe without an explicit search path. A failed stage prints the driver, stage, and exit status.

The header probes also cover a macro that expands to a quoted header. A separate unit includes both a quoted sibling and an angle-bracket header: the angle-bracket include must use the explicit `-I` directory, not the implicit sibling search used by the quoted include.

`HOST_RUN` also covers a mixed `.cx` and `.c` invocation with `-save-temps=obj`: the program's exit code is preserved and its private run directory must be gone, including the compiler's side files.

It also runs two explicit `.cx` inputs together, runs and builds two plain `.c` inputs without a CX prelude, and checks argument forwarding in each run.

To test artifacts outside the checkout, pass both absolute paths after `--`. The existing checks remain available for running one case at a time.

## Linux ARM64 emulation check

From the CX checkout on Linux x86_64, install the ARM64 GNU cross compiler and sysroot, Clang, and QEMU user mode. Run:

```sh
CX_ROOT="$PWD" cx tests/conform/check-host-arm64.cx -- \
  "$PWD/gcc_cx.com" "$PWD/clang_cx.com" \
  "$(command -v qemu-aarch64-static)" /usr/aarch64-linux-gnu
```

Both APEs must emit ARM64 programs from plain C and a two-unit CX module plan. QEMU verifies exit `19` and exact stdout for each output. This exercises the generated programs under emulation, not the APE's own ARM64 slice.
