# Anti-regression ratchets in this checkout

The cx compiler is developed alongside unisacc.  The ratchets that keep the
layering rules honest (no direct libc/POSIX calls above the bottom layer, no
`#include` in `.cx` modules, no platform `#if` or raw syscalls in upper-layer
code, no unbounded string calls) live in the unisacc checkout.  This repo calls
them in place instead of copying them.

Run from this repo root:

    cx tests/check-ratchets.cx -- --check

`UNISACC_ROOT` selects the unisacc checkout; it defaults to
`$HOME/repos/unisacc`.  The entry exports it to each tool it runs.

The entry runs each supported tool with this repo as the working tree, so the
tool's `git ls-files` scan and its `tests/*.tsv` configuration resolve here.
Each tool is bounded at 90 s; the entry returns nonzero if any tool is nonzero.
Only `--check` is run: it is read-only and never rewrites a baseline.  Every
tool also has a `--write` mode, but it is a manual, deliberate ratchet-down
step (each refuses to raise or add a row), so it is not part of this entry.

## Configuration in this repo

| file | role |
| --- | --- |
| `tests/cxraw-layers.tsv` | bottom-layer prefixes exempt from the libc/POSIX call and platform counts: `tools/`, `tools/cxcc-hostinc/`, `tests/`, `include/`; this file is the exemption boundary itself, not a debt list to burn down |
| `tests/cxinclude-boundary.tsv` | `#include` boundary: `include/`, `tools/cxcc-hostinc/`, plus the exact entry for `tests/conform/check-host-drivers.cx` |
| `tests/cxraw-anchors.tsv` | the one `unit-suffix` fact the cxraw scanner needs |
| `tests/cxraw.tsv`, `tests/cxinclude.tsv`, `tests/cxplatform.tsv` | baselines; all empty (0 debt) today and only allowed to go down |
| `tests/cxapis.tsv` | baseline; empty today and only allowed to go down |

## Supported

All four return rc 0 from this repo root today:

- `cxraw` -- direct libc/POSIX calls in upper-layer units
- `cxinclude` -- `#include` in `.cx` modules
- `cxplatform` -- platform conditionals and raw syscalls
- `cxapis` -- calls of `strcpy`, `strcat`, `sprintf` and `gets` per tracked
  `.cx` file, outside comments and literals

The only upper-layer unit scanned is `examples/hello.cx`; `tools/` and `tests/`
are host-only scripts and are exempt, `include/` and `tools/cxcc-hostinc/`
carry the shipped C headers.

## Host bootstrap layer

`tools/`, `tests/`, `include/` and `tools/cxcc-hostinc/` form the host
bootstrap layer: code that runs on the developer's machine to bootstrap and
test the compiler, not product `.cx` that must cross the six targets.  The
exemption is deliberate design, and its boundary is exactly the prefixes in
`tests/cxraw-layers.tsv`; a path outside those prefixes is upper layer and is
counted even if it happens to be tooling.

`tools/cxcc.cx` is the clearest case: it is a pure C host driver whose job is
process, temporary-file and compilation orchestration for `cx-gcc.com` and
`cx-clang.com`.  It is not a product-layer `.cx` module and is not expected to
route through `sy_*`, `mm_*` or `tx_*`.  Treating it as exempt is a design
decision, not a ratchet leak.

The driver's four unsafe calls (`strcpy`, `strcat`, `sprintf`, `gets`) are
tracked as an information baseline, not a hard ratchet: the current count in
`tools/cxcc.cx` is 0, checked with

    grep -E 'strcpy|strcat|sprintf|gets\(' tools/cxcc.cx

That count is reported, not enforced by a separate gate.

`cxapis` checks its own scanner source (`tests/cxapis.cx` in the unisacc
checkout) and requires that count to stay 0; that is why the entry exports
`UNISACC_ROOT` to it.

## Not enabled

- `cxlibc` -- it runs `./tools/bound`, `sh ./unisacc.com tools/symindex.cx` and
  reads `include/cx-flat.h` from the working tree; none of these exist in this
  checkout.  That is a cross-repo dependency, not debt of this repo.  The
  minimal way to enable it is to make those three inputs resolve relative to
  `UNISACC_ROOT` the way the other four tools already do; until then its value
  here is zero, so it stays deferred.

## R4 false positive suppression

unisacc's `tools/cx-lint.cx` used to report two `R4-source-anchor` findings on
`tests/conform/check-host-run.cx:113`.  That line matches the text of a
subprocess diagnostic file (`cx_read("diagnostic", ..)` then `strstr`), not a
source byte anchor, so the report is a false positive for this test.

unisacc can now allow R4 with a reason (R2 still cannot be allowed), so the
line carries:

    /* lint:allow R4-source-anchor the subject is subprocess diagnostic text, not a source byte anchor */

Both findings are gone under `--strict`.  The ratchet entry above does not run
`cx-lint`; this suppression only keeps a direct lint run clean.
