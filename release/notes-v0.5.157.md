# cx v0.5.157 Release Notes

- **Version**: `v0.5.157`
- **Pinned `cx-pkgs` commit**: `af455e8838e8da67d7f70b3d3fb77cfb982cee05`
- Release tag: `v0.5.157` -> `bab06388917d66c375a3c30977e78b35556c7739`
- Release assets (six targets): `cx.com` (6639872 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-26T13:44:45.5790000Z; run 51955385231, attempt 1
- Final SHA-256 checksums: `cx.com` `5e759ae1c6708f47a0a5d658a7e9147e81aff2fc9d54b8b4a3b4f3e3d4fce713`; `SHA256SUMS.txt` `81a50ffffe5520846f48c09ffce7799850e53bae02b5b3dd8f0dd92fe2d19b5b`; `cx.com.prov.tsv` `b4fbfbea644842a228f99b54459b0b148bd8eeef045de0a28b7ad8229c747345`

## Who needs to recompile

Upgrading `cx` alone does not repair binaries already built by earlier
releases. Recompile and redeploy default x86_64 programs built with v0.5.156 or
earlier if they use any of the three patterns fixed below:

- Direct dereference, subscript, or `sizeof *` of `c ? p : (void *)0`
  (including a custom `NULL` macro expanding to `((void *)0)`).
- Direct indexing or pointer stepping of `environ` (`environ[i]`,
  `*(environ + i)`, `environ++`, `environ += i`, `p - environ`).
- Integer constant expressions combining `&&`, `||`, `&`, `^`, or `|` with
  comparisons (`==`, `!=`, `<`, `>`, `<=`, `>=`) in static initializers,
  `enum` values, array bounds, bit-field widths, `case` labels, or
  `_Static_assert`.

## Fixed in v0.5.157

| ID | Summary | Affected targets |
| --- | --- | --- |
| KI-155-04a | Direct dereference/subscript of `c ? p : (void *)0` reading/writing 1 byte and wrong `sizeof *` | Default x86_64 |
| KI-156-E1 | Direct indexing/stepping of `environ` treating it as a pointer to bytes | Default Linux x86_64 |
| KI-156-C1 | Integer constant-expression precedence for `&&`/`\|\|`/`&`/`^`/`\|` next to comparisons | Default x86_64 |

### Compiler

- **Default x86_64 direct dereference of `c ? p : (void *)0` (`KI-155-04a`):**
  Fixes silent 1-byte loads/stores and wrong `sizeof *` (`1`) when `(void *)0`
  (including a custom `NULL` macro expanding to `((void *)0)`) is the third
  operand of a conditional expression used directly with `*`, `[]`, or
  `sizeof *`.
- **Default Linux x86_64 direct indexing or stepping of `environ` (`KI-156-E1`):**
  Fixes `environ[i]`, `*(environ + i)`, `environ++`, `environ += i`,
  `p - environ`, `sizeof **environ`, `_Generic(environ, char **: 1, default: 0)`,
  and `environ[i][j]` so `environ` is treated as `char **` rather than a
  pointer to bytes.
- **Default x86_64 integer constant-expression precedence (`KI-156-C1`):**
  Fixes operator precedence in integer constant expressions so `==`, `!=`, `<`,
  `>`, `<=`, `>=` bind tighter than `&`, `^`, `|`, `&&`, and `||` in static
  initializers, `enum` constants, array sizes, bit-field widths, `case` labels,
  and `_Static_assert`.

## Known issues

- KI-162-01: under `#pragma cx safe`, a `case` or `default` label inside a loop of its `switch` can hide a read of a local variable that was not written: there is no `CXM-E293`. A use after move or release (`CXM-E294`, `CXM-E296`) on such a path is missed too, so freed memory can be read. Give the variable a value at its declaration, and keep `case` and `default` labels out of loops. Details: `release/known-issues-v0.5.157.md`.
- KI-162-02: a `.cx` file can reach a function that a `.cx` module does not export by declaring it by hand, and a declaration with the wrong type gives a wrong result without a message. Export the function and use `#pragma cx use`; do not declare it by hand. Details: `release/known-issues-v0.5.157.md`.

See [known-issues-v0.5.157.md](known-issues-v0.5.157.md) for the complete
table. High-impact items remaining open in v0.5.157 (planned for v0.5.158)
include:

1. **Default x86_64 `sizeof *w` of a pointer to a 2D array is too small (`KI-155-04d`, corrected; representative 5-output probe confirmed still wrong on public v0.5.157 `lnx/x86_64` default `4 4 4 8 12` vs `48 16 48 48 16`, `--via-tape` passed on `lnx/x86_64`; planned for v0.5.158):**
   Measured in v0.5.156 for a local `int (*w)[3][4]` (refused `v0.5.100-v0.5.102`,
   wrong `v0.5.103-v0.5.156`) and a struct member `int (*m)[3][4]` (wrong
   `v0.5.100-v0.5.156`; `v0.5.117` not measured): `sizeof *w` gives `4` (should
   be `48`), `w++`/`w += 1` moves `4` bytes (should be `48`), and `sizeof *q.m`
   / `sizeof q.m[0]` gives `8` (should be `48`). **Allocating with
   `malloc(n * sizeof *w)` allocates too little memory and can cause
   out-of-bounds writes.** Workaround: use `sizeof(int[3][4])` (measured
   `v0.5.108-v0.5.156` on `lnx/x86_64`), `sizeof w[0]` for a local variable
   only (`v0.5.103-v0.5.156`), `w = w + 1` (`v0.5.104-v0.5.156`) or
   `w = &w[1]` (`v0.5.103-v0.5.156`), or `--via-tape` (measured in v0.5.156).
2. **Default Linux x86_64 `*(i + p)` on a file-scope pointer to `double`, `float`, or `_Bool` (`KI-157-P1`; measured `v0.5.118-v0.5.155`, `v0.5.117` not measured, and v0.5.156 frozen source; representative `lnx/x86_64` probe confirmed still wrong on public v0.5.157 default and passed with `--via-tape`; planned for v0.5.158):**
   Reading or writing `*(i + p)` (and `*(0, p)`, `*(i ? p : 0)` for `double`
   and `float`) on a file-scope pointer treats `p` as a pointer to an integer
   (or fails to normalize `_Bool` to 0/1) without warning. Default Linux ARM64
   (QEMU) gave right results for the three tested programs on the v0.5.156
   frozen source; macOS/Windows x86_64 unverified. Workaround: copy `p` to a
   local variable and subscript (`double *q = p; q[i]`, measured
   `v0.5.118-v0.5.155`), or build with `--via-tape` (the three version-sweep
   probes `gpa`, `gpb`, and `gpc` passed on `lnx/x86_64` across
   `v0.5.116-v0.5.155`, `v0.5.117` not measured).
3. **Default Linux x86_64 negative-constant `enum` becomes unsigned through a `typedef` or in a `typedef struct` (`KI-157-E1`; measured `v0.5.100-v0.5.156` / `v0.5.150-v0.5.156`, `v0.5.117` not measured; representative `lnx/x86_64` probe confirmed still wrong on public v0.5.157 default and passed with `--via-tape`; planned for v0.5.158):**
   A file-scope `enum` with a negative enumerator accessed through a later
   `typedef enum TAG NAME;` (`v0.5.150-v0.5.156`) or as a member of a
   `typedef struct` (`v0.5.100-v0.5.156`) is treated as `unsigned int`, so
   `s < 0` is always `0`. On default Linux ARM64 (QEMU), a separate form
   following `int (*handler)(enum status);` is wrong in `v0.5.155-v0.5.156`.
   macOS/Windows unverified. Workaround: define the enum in the `typedef`
   itself (`typedef enum status { OK, FAIL = -1 } Status;`),
   or build with `--via-tape` (the
   three Linux x86_64 sweep probes -- later enum typedef, `typedef struct`, and
   enum defined in the `typedef` -- passed across `v0.5.116-v0.5.156`,
   `v0.5.117` not measured).
4. **Default x86_64 anonymous `typedef struct` holding a struct with a separate `typedef` is too small (`KI-157-N1`; measured on `lnx/x86_64` `v0.5.100-v0.5.156`, `v0.5.117` not measured; `sizeof(Node)` probe confirmed `16` vs `24` on public v0.5.157 `lnx/x86_64` default and `24` with `--via-tape`, member overwrite/refusal not re-run on v0.5.157; planned for v0.5.158):**
   With `struct Point { long long x, y; };` followed either by
   `typedef struct Point Point;` with member `Point at;` or `struct Point at;`,
   or by `typedef struct Point *PointRef;` with member `struct Point at;`, in
   an anonymous `typedef struct { ...; int id; } Node;`, measured results show
   `sizeof(Node)` is `16` instead of `24` without warning and members overlap
   (clearing `n[0].at` zeroes `n[0].id`; `n[0].at.x` is refused). Inferred from
   the 16-byte vs 24-byte size (not run): code expecting the 24-byte layout
   (such as code from another compiler) can read/write past the 16-byte block
   (`osx/x86_64` and `win/x86_64` not run; default `lnx/arm64` QEMU right in
   `v0.5.155-v0.5.156`). Workaround: combine the inner struct and its `typedef`
   (`typedef struct Point { ... } Point;`), or define the outer struct with a
   tag first (`struct Node { ... }; typedef struct Node Node;`) (each measured
   right in all 56 releases on `lnx/x86_64`), or build with `--via-tape`
   (measured right on `lnx/x86_64` in `v0.5.155-v0.5.156`).
5. **Default x86_64 standalone `tmpfile()` call fails with unresolved symbols (`KI-157-T1`; measured refused on default x86_64 across Linux, macOS, and Windows in public v0.5.155, v0.5.156, and v0.5.157; planned for v0.5.158):**
   On the default x86_64 backend (Linux, macOS, and Windows targets), a
   standalone `tmpfile()` call is refused at compile/link time (`v0.5.155` and
   `v0.5.156`: unresolved `snprintf`/`fdopen`; public `v0.5.157` receipt:
   `compile_rc=1` with `unresolved symbol: snprintf`, without asserting whether
   `fdopen` is still absent). Suggested workaround: build with `--via-tape`
   (measured on public v0.5.155, public v0.5.156, and public v0.5.157:
   compiled and ran with exit status 0 on Linux x86_64, compiled only on macOS
   and Windows x86_64).
6. **`install.ps1` cannot install on Windows (`KI-157-W1`; v0.5.115-v0.5.157; planned for v0.5.158):**
   After its checks the script runs `cx.com --install`, an option that only the
   Unix start script has, and stops with an error; no `cx.exe` is installed.
   Workaround: download `cx.com` and `SHA256SUMS.txt` from the release, compare
   the SHA-256 of `cx.com` with its row, rename the file to `cx.exe` and use it.
   Found by reading the script and by running the option parser on Linux; not
   run on Windows.
7. **Carried-over v0.5.156 known issues:**
   Windows `stdio` remaining `cx` defects (`KI-155-WS3`, `KI-155-WS4`,
   `KI-155-WS5`), macOS `libSystem` `FILE *` with `fprintf`/`vfprintf`
   (`KI-155-N04`), `--via-tape` compile-time limitations (`KI-155-TL1`,
   `KI-155-TL2`), default ARM64 `(*f)(...)` returning a pointer (`KI-155-13`),
   function-pointer `_Generic` selection (`KI-155-17`), and large disjoint
   block-scoped local arrays (`KI-156-S1`).

## Platform status (auto-generated from run 51928136493)

| Job | Status | Conclusion | Failed Step / Note |
|---|---|---|---|
| plan-matrix | completed | PASS | - |
| mac-m4pro (darwin-arm64) | completed | PASS | - |
| macos-26-x86_64 kit | completed | PASS | - |
| macos-x86_64 | completed | PASS | - |
| linux-x86_64 | completed | PASS | - |
| linux-arm64 | completed | PASS | - |
| windows-arm64 | completed | PASS | - |
| macos-arm64 | completed | PASS | - |
| windows-x86_64 | completed | PASS | - |
| macos-26-x86_64 | completed | PASS | - |
