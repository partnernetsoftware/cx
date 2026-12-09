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

Some sub-checks `cd` into a temporary directory. When `CX_ROOT` is unset or empty, the suite exports the checkout root as `CX_ROOT` so those child processes can still find `include/cx.h`; setting `CX_ROOT="$PWD"` explicitly also works.

The suite uses `cx-gcc.com` and `cx-clang.com` independently. Each builds and runs the `HOST_RUN` and `HOST_MIXED` checks and verifies both `-iquote DIR` and implicit sibling headers. A newly added sibling must immediately shadow a previously used `-I` header. Each APE then builds its own native driver, which must compile the same probe without an explicit search path. A failed stage prints the driver, stage, and exit status.

The header probes also cover a macro that expands to a quoted header. A separate unit includes both a quoted sibling and an angle-bracket header: the angle-bracket include must use the explicit `-I` directory, not the implicit sibling search used by the quoted include.

`HOST_RUN` also covers a mixed `.cx` and `.c` invocation with `-save-temps=obj`: the program's exit code is preserved and its private run directory must be gone, including the compiler's side files.

It also runs two explicit `.cx` inputs together, runs and builds two plain `.c` inputs without a CX prelude, and checks argument forwarding in each run.

To test artifacts outside the checkout, pass both absolute paths after `--`. The existing checks remain available for running one case at a time.

## Linux ARM64 emulation check

From the CX checkout on Linux x86_64, install the ARM64 GNU cross compiler and sysroot, Clang, and QEMU user mode. Run:

```sh
CX_ROOT="$PWD" cx tests/conform/check-host-arm64.cx -- \
  "$PWD/cx-gcc.com" "$PWD/cx-clang.com" \
  "$(command -v qemu-aarch64-static)" /usr/aarch64-linux-gnu
```

Both APEs must emit ARM64 programs from plain C and a two-unit CX module plan. QEMU verifies exit `19` and exact stdout for each output. This exercises the generated programs under emulation, not the APE's own ARM64 slice.

## Windows ARM64 cross-build check

From the CX checkout on Linux, put LLVM-MinGW UCRT's `aarch64-w64-mingw32-clang` and `llvm-readobj`, and a matching-major `llvm-link-<major>`, on `PATH`. Pass a new output directory:

```sh
CX_ROOT="$PWD" cx tests/conform/check-host-win-arm64.cx -- \
  "$PWD/cx-clang.com" "$TMPDIR/cx-win-arm64-candidate"
```

The check combines two CX units with same-named private functions into one ARM64 COFF object, checks that a duplicate public definition is rejected without altering the object, and relinks that object with an ordinary C entry point. It verifies the resulting ARM64 PE32+ and its UCRT stdio import. On success the output directory contains only `app.exe` and `SHA256SUMS`; on failure no candidate is retained. It will not overwrite an existing output directory.
The fixture disables the PE link timestamp so the same driver and toolchain can reconstruct the same bytes independently of build time.

This is a build check, not native execution. On native Windows ARM64, verify `app.exe` against `SHA256SUMS` before running it. Both `a` and `wrong` must print `WIN_ARM64:26` followed by a newline and exit `19` and `7`, respectively. Do not rebuild the program on the Windows runner.

