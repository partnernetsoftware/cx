# base/ — cx base surface contract

This directory documents the base-surface contract for `cx` (per `freeze-spec` layered sealing).
Its scope and inventory tables live under `facts/`:

- `facts/libc-scope.tsv`: authoritative allowlist of C99 prelude macros provided implicitly to
  `.cx` translation units, grouped by C99 standard header (`stdint.h`, `limits.h`, `float.h`,
  `stdbool.h`). Enforced by `tools/check-prelude-macros.cx`: any extra macro name in
  `src/cx_main.cx` (`pp_cx_prelude_lookup` / `pp_cx_prelude_fn_def`) outside this table fails
  the gate.
- `facts/base-surface.tsv`: generated inventory of all compiler-provided base-surface symbols,
  types, constants, and headers.
  The macros `__CX_LINUX_TAPE__` and `__CX_CONTEXT_TABLE__` have the visibility `internal`: they are
  names of the compiler's own runtime for `--via-tape` on Linux, may be renamed in any release, and
  are not recommended for programs. `-E` defines them as the compile with the same options does.
- `facts/base-escapes.tsv`: append-only ledger of consumer-driven base-surface changes
  (`kind=escape` vs `kind=mismatch-fix`).
