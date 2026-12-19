# `#pragma cx use` inside `#if` (`plans/pragma-use-in-if.md`)

- **Design**: v0.5.139 (agy0)
- **Implementation**: v0.5.140
- **Status**: Draft ready for v0.5.139

## 1. Problem

Today `src/cxmod.c:1739` unconditionally refuses every `#pragma cx` inside any `#if`/`#ifdef`/`#ifndef` (`unisa pragma inside conditional`). Cross-platform modules (e.g. `sysx.process_group` vs `sysx.process_group_osx`, or Windows/Darwin/Linux backends) cannot conditionally `#pragma cx use` a target-specific helper module without splitting into separate entry files or dummy stubs.

## 2. Scope and Restrictions

1. **Only `#pragma cx use`** is permitted inside conditionals. All other module pragmas (`module`, `export`, `owns`, `safe`, `unsafe`, `dock`) remain unconditionally refused when `*cond > 0`.
2. **Only target/feature predefined macros** may appear in a conditional chain (`#if`/`#ifdef`/`#ifndef`/`#elif`) that encloses `#pragma cx use`:
   - OS: `__linux__`, `__APPLE__`, `_WIN32`
   - Arch: `__x86_64__`, `__aarch64__`
   - Mode/feature: `__CX__`, `__CX_TAPE__`, `__CX_CHECK__`
   - Grammar: `defined(M)`, `defined M`, `!`, `&&`, `||`, `(`, `)`, integer literals `0`/`1`.
   - Any other identifier (user `#define`, CLI `-D`, unknown macro) in a conditional enclosing `#pragma cx use` is refused with `CXM-use-cond-non-target`.
   - Conditionals that do **not** contain `#pragma cx use` are unaffected (evaluated as today by the normal preprocessor).
3. **Ordering**: `#pragma cx use` inside `#if` must still appear before the first declaration (`seen == 0`).

## 3. Single Evaluator for All Four Consumers

`cxm_directive` (`src/cxmod.c:1706`) replaces the scalar `*cond` depth counter with a small fixed stack `cxm_cstk[CXM_COND_MAX]` recording per-level `{ active, matched, target_only }`, evaluated by one pure helper `cxm_eval_target_cond(s, b, e, &cxm_target_ctx)`:

| Consumer | How it stays identical |
|---|---|
| **Module discovery (`cxm_scan` / `cxm_plan`)** | Runs `cxm_directive` with `(os, arch, via_tape, heap_check)`. Inactive branches skip `cxm_adduse` (module is not loaded or linked). Active branches require `target_only == 1` across all enclosing levels, else `CXM-use-cond-non-target`. |
| **`cx run --check`** | Passes `heap_check = 1` in `cxm_target_ctx` before module discovery; same evaluator activates `__CX_CHECK__` branches. |
| **Module / interface cache** | Cache key already hashes `(target, via_tape, heap_check)` plus the resolved active `use` list; no stale cross-target hits. |
| **`tools/check-cx-modules.cx`** | Verifies 6-target active/inactive `use` resolution (inactive target module may even be absent or target-specific), `CXM-use-cond-non-target` refusal on user `#define` / `-D`, and continued refusal of `module`/`export` inside `#if`. |

## 4. Verification Plan (v0.5.140)

- T1 red first on v0.5.139: `#ifdef __linux__` wrapping `#pragma cx use` fails with `unisa pragma inside conditional`.
- T2 matrix: 6 targets x `{default, --via-tape}` x `{#ifdef, #ifndef, #if defined(...) && !defined(...), #elif, #else}` + negative controls (`-DFOO`, `#define BAR 1`, `#pragma cx export` inside `#ifdef __linux__`).
- T5 mutant: disabling `target_only` check (allowing `-DFOO` to guard `use`) killed by `tools/check-cx-modules.cx`.
