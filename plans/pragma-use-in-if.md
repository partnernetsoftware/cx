# `#pragma cx use` inside `#if` (`plans/pragma-use-in-if.md`)

A module that exists for one system only (`sysx.process_group_osx`, for example) is taken where the target has it:

```c
#ifdef __APPLE__
#pragma cx use sysx.process_group_osx
#else
#pragma cx use sysx.process_group
#endif
```

## Rules

1. `use` counts when every `#if` level around it holds for the target of the build (`-b`), not for the host. In any
   other branch the module is not looked for, not loaded and not linked; it may be missing. The spelling of the line is
   checked all the same.
2. The conditions around `use` ask only about the target: `0`, `1`, `!`, `&&`, `||`, `(`, `)`, `defined(M)` and
   `defined M`, and `#ifdef M` / `#ifndef M`, where M is one of `__linux__`, `__APPLE__`, `_WIN32`, `__x86_64__`,
   `__aarch64__`, `__cx__`.
   - Anything else is refused with `CXM-use-cond-non-target`, which names the line of the condition and the token:
     another macro, a macro of `-D`, a macro without `defined`, another number, a comparison.
   - A macro of the list is refused too when `-D` or `-U` names it. A file that defines or undefines one of them has
     no target macro in the conditions after that line.
   - The whole chain counts: `#else` of `#ifdef MINE` stands under MINE. The refusal is the same for every target and
     does not depend on which branch holds.
   - Conditions with no `use` under them are not concerned.
3. At most 64 levels stand around a `use`.
4. `use` still comes before the first declaration of the file, in whatever branch that stands.
5. `module`, `export`, `owns`, `safe`, `unsafe` and `dock` stay refused inside `#if`.

The rules are the same in the main file, in a `.cx` module and in a C module.

## How it works

- The scan of a file for its modules (`cxm_scan` mode 0, `src/cxmod.c`) runs before the preprocessor. `cxm_cond` keeps
  what each level answered; `cxm_cond_use` reads it at a `use`.
- The answer for a macro comes from the preprocessor's own table: `cxm_target_macro` is set by `src/cx_main.cx` and calls
  `pp_builtin`. There is no second list of values, and no macro whose value the scan would have to guess.
- `cx-gcc.com` and `cx-clang.com` do not set `cxm_target_macro`; there only `0` and `1` are answered and a condition on
  a target macro is refused.
- The caches need nothing new: the target is in the key of a direct run, and an interface is stored under its content.

## Check

`tools/check-cx-modules.cx --use-in-if`: every form on the six targets; conditions made of the whole grammar, where the
module taken is compared with the branch that the preprocessor keeps; the refusals. Mutants: `use-*` in
`tools/check-mutation.cx`.
