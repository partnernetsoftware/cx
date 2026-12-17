# Runtime single source across backends (cc + Fable review, 2026-12-17)

## Verified facts (worktree v0.5.135)
- Shared-source mechanism exists: tools/gen-libc-embed.cx:723-724,847 packs src/cx_native_x64_preludes.src, src/cx_native_a64_preludes.src, src/cx_tape_runtime.src into src/cx_libc_gen.cx; backends compile them as C (cx_codegen_x86_64.cx:17192, cx_codegen_arm64.cx:7493). arm64 already reuses x64 fragments (cx_codegen_arm64.cx:58-59,94,7543,7548).
- Five allocators: lnx/x86_64 arena in C (cx_native_x64_preludes.src:307-320, only os_kind==0, cx_codegen_x86_64.cx:17185-17192); osx/x86_64 inline mmap bytes (cx_codegen_x86_64.cx:7399-7484); arm64 lnx/osx hand-encoded mmap per call (cx_codegen_arm64.cx:3512-3558); win/arm64 inline Heap* (cx_codegen_arm64.cx:3940-3942); Tape mmap-per-malloc (cx_tape_runtime.src:52-60) plus a string-literal heap-check allocator (cx_tape_front.cx:4687-4833); Darwin Tape drops FPX_ALLOC (cx_tape_front.cx:4837-4840).
- Bounds: x64 checks local index only (cx_codegen_x86_64.cx:1719-1722); arm64 any known-dimension array (cx_codegen_arm64.cx:1166-1176,2404); Tape: no runtime bounds trap found.
- Arg limits are scattered literals (x64 4780-4781,7297,16062; arm64 A64_MAX_ARGS 434, nargs>=8 2472; Tape FE_MAX_ARGS 104); facts/backend-limits.tsv documents divergence with a reason column.
- Good precedent: cx_pe64_import_ret one table used by both backends, missing row = hard fail (cx_pe64.cx:656, x64 18047, arm64 7944); cx_abi_return.cx shared.
- tools/check-runtime-symbol-parity.cx proves existence only (dead-branch probe), not behaviour.
- facts/base-surface.tsv and any base-complete reference are ABSENT in v0.5.135 and main.

## Target architecture
1. src/rt/*.src written once in C (rt_alloc, rt_alloc_checked, rt_stdio, rt_env...), compiled by all three generators; replaces Tape runtime part 12 and the string-literal allocator.
2. L0 shim = only per-target code, enumerated in facts/rt-primitives.tsv (__cx_pg_alloc/__cx_pg_free, __cx_sys*, __cx_trap, exit, TLS/heap root, Windows import thunks); columns: 6 targets x 3 generators. Darwin Tape system heap = explicit row, not a silent mask.
3. src/cx_safety.cx shared policy (P7): safety_array_check(kind, extent, is_member, is_trailing, in_unsafe) -> none / static error / runtime trap; backends only encode compare+trap. Trailing [] [0] [1] decided once (strict-flex-arrays=1).
4. src/cx_limits.cx generated from facts/backend-limits.tsv; target >=127; a lower value needs a documented refusal code.
5. src/cx_abi_*.cx: extend the return-kind table pattern to call return value retrieval (integer width and floating-point registers, driven by the same table across both backends) and va_list layout (Plan B).

## Migration order
1. Allocator first: lnx/arm64 -> osx/x86_64 -> osx/arm64 -> Tape; Windows keeps Heap* as its L0 page primitive under the same arena. Keep the old inline path behind a switch for one release (compiler itself calls malloc; protects self-hosting).
2. Limits table (mechanical).
3. cx_safety.cx together with the differential gate (behaviour change).
4. Variadic Plan B behind cx_abi_* (highest ABI risk).

## Gates (each with a negative control)
- rt-behaviour-diff: one probe corpus run on all targets x generators (200k small mallocs + realloc growth + reuse, member OOB, trailing [1], 25/33-arg calls, negative 32-bit import return, va_arg mix); compare stdout, exit code, syscall-count bucket. Neg: mmap-per-malloc fragment turns syscall bucket red.
- rt-emit-allowlist: static scan; any builtin-name branch (strcmp(name,"...")/a64_eq(name,"...")) not in facts/rt-primitives.tsv is red; seeded with today's set, may only shrink.
- rt-single-source: each runtime symbol defined in exactly one fragment (no duplicates in Tape source or string literals).
- limits-literal: no numeric argument-count comparisons outside cx_limits.
- runtime-symbol-parity upgraded from compile-only to execute.

## Do not
- No big-bang rewrite of builtins; shrink the allowlist a few names per release.
- Do not grow the reason column in backend-limits.tsv.
- Shared allocator must not call libc-level builtins (bootstrap cycle; seed compiler must build it).
- Do not merge checked/unchecked allocators; share only the page layer.
- Do not change bounds semantics without the differential gate in the same release.
- Keep small programs from unpacking the whole runtime (tools/gen-libc-embed.cx:104-112).
