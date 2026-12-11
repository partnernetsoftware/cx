# Next quality dimensions for cx.com (cc, 2026-12-11 22:40)

Evidence base: origin/v0.5.115 and release/scoreboard-v0.5.114.md.

## Q1. Backends must never reject what the frontend accepted
- **Evidence:**
  - `src/cx_codegen_x86_64.cx` has 415 bare `g->err = 1` sites; `src/cx_codegen_arm64.cx` has 234.
  - Today's CI reds were all of one kind: arm64 accepting less than x86_64 (struct flock, timespec,
    enum cap, vfprintf).
- **Rule:** acceptance is decided once, in the front end and type checker. A backend reject is an
  internal compiler error (ICE), never a user-facing "refuse".
- **Gate:**
  - count backend reject sites per target, ratchet down only;
  - for any program accepted on one target, all six must accept;
  - a 6-way cross-compile of the whole corpus (tests, cx-pkgs, agy2 sources) must show identical
    accept/reject sets.
- **Path:** P5 tape is the structural fix (one frontend, thin lowerings). Until then, make every
  backend reject path name its feature and add it to a parity table.

## Q2. Diagnostics people can act on
- **Evidence:** errors like `arm64 reject at merged:4262 near '...'`. The line number is in the
  merged translation unit, not the user's `file:line:col`, there is no stable code, and the message
  differs per target.
- **Target:**
  - `file:line:col: error[CXM-Exxx]: message`, with the source line and a caret;
  - the same text on all six targets;
  - several errors reported per run;
  - `cx explain CXM-Exxx`.
- **Gate:**
  - every diagnostic path carries a code and an original-source location; a check fails on any
    `merged:` location reaching the user;
  - a golden-file test for 30 representative errors.

## Q3. Debuggability
- **Evidence:** no DWARF or line info in `src/`.
- **Target:**
  - `-g` emits line tables (DWARF on ELF and Mach-O; PDB-lite or COFF line info later);
  - crashes under `-run` print a backtrace with `file:line`;
  - gdb and lldb can break on `file:line`.
- **Gate:** a test that runs gdb in batch mode, breaks on a line and prints a local, on linux-x86_64
  and linux-arm64 (native CI).

## Q4. Scoreboard covers all north-star dimensions
- **Evidence:** the scoreboard reports only D4, D5, D6 and D12. D1–D3 and D7–D11 (conformance
  breadth, POSIX coverage, diagnostics, safety, determinism, cross-target parity, ...) are missing.
- **Target:** every dimension has a measured row each release, or is marked UNMEASURED with an
  owner and a version.

## Q5. Differential fuzzing at scale
- **Evidence:** gen-cprog runs 25 programs per cell in CI.
- **Target:**
  - a nightly job runs 10k generated programs per target against gcc/clang;
  - a cx-written reducer (delta debugging, in `.cx`) minimises each mismatch into a `tests/oracle`
    case automatically;
  - mismatches open as red-first cases.
- **Gate:** the nightly result is reported in the hourly summary; any new silent mismatch is a P0.

## Q6. Ship user programs as single files
- **Product feature:** `cx build --ape app.c` (and later `--cxc`, see P8) lets users produce their own
  one-file, six-platform programs.
- This turns the container work into a user-facing advantage no other C compiler offers out of the
  box.

## Q7. Compile-once module cache
- **Target:** with real modules (no `#include`), each module's compiled form can be cached by
  content hash. `-run` and `cx build` then recompile only changed modules.
- **Measure:** time for an edit to the first line of output on a 50-module program.

## Order
1. Q1 and Q2 first: they hit every user and every CI red.
2. Then Q4: cheap, and it keeps the north star honest.
3. Q5 continuously.
4. Q3, Q7 and Q6 after P5 T3, since the tape lowering is where line info and module caching are
   cheapest to add.
