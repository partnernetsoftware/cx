# P9: libc bridge — forwarding taxonomy and ABI hygiene

## Status

| Field | Value |
|---|---|
| Scope | `facts/libc-bridge.tsv`, ELF/Mach-O/PE import emitters, portable C shims |
| Target version | Active architecture (`v0.5.137`; Linux dynamic mode gated at `v0.5.143` S3 review) |

## 1. Three-class forwarding taxonomy (primary rule)

1. **Stateful symbols** (heap, stdio/`FILE`, locale, env, `errno`, signals, threads, descriptors):
   target policy is to forward to the system library on macOS (`libSystem`) and Windows
   (`ucrt`/`kernel32`). Rows currently marked `-` in `facts/libc-bridge.tsv` are not yet migrated.
2. **Text and formatting symbols** (`printf`, `snprintf`, `sscanf`, `strtod`, etc.):
   implemented in cx's own portable C so formatting and parsing semantics stay identical across all
   six targets.
3. **Pure functions** (string, memory, math, character helpers):
   governed by differential/reference tests; may be forwarded or implemented in portable C as long
   as reference parity holds.

## 2. Non-negotiable invariants

- **Single owner per state domain:** Within one process, each state domain has exactly one owner.
  Mixing owners across the bridge is forbidden (for example, allocating with cx's `malloc` and
  freeing with the system `free`, or vice versa).
- **ABI-clean forwarding rows only:** Only rows with target-clean signatures may be forwarded
  directly. Signatures containing `long`, `wchar_t`, or by-value layout-dependent structs must not
  be forwarded directly; they go through an explicit shim or portable implementation.
- **Linux static default:** Linux output remains static by default. Dynamic Linux libc is a planned
  output mode tracked for `v0.5.143` subject to PRD S3 gating/review rather than a guaranteed
  delivery commitment.

## 3. Table-driven implementation

- `facts/libc-bridge.tsv` is the single source of truth for bridged symbols, per-target system
  names, calling-convention classes, and variadic flags.
- `abi_sig` return-type tags follow `src/cx_builtin_abi.cx` (`c` = `char *`, `p` = `void *`,
  `i` = `int`).
- Object-format import machinery lives exclusively in the ELF, Mach-O, and PE emitters
  (`DT_NEEDED`/GOT, `LC_LOAD_DYLIB`/`__got`, PE IAT). No hand-written per-function assembly stubs.
- Embedded / bare-metal targets (future `--libc=cx-mini`) reuse the same table with per-row
  implementations in `cx-pkgs` over a minimal board L0.
