# Private runtime names: `__cxrt_` and `__cxstd_`

## Why

From v0.5.139 the whole `__cx_` prefix is reserved for user code (cc, option 3 on
company-dev-hub #9). Names that the compiler or the pinned library introduce behind the user's
back must therefore use prefixes no user program can collide with:

| Prefix | Owner | Examples |
|---|---|---|
| `__cxrt_` | cx (`src/`): virtual headers and runtime glue the compiler emits | `__cxrt_c11_*` and the `__cxrt_flag` member of `<stdatomic.h>`, signal/stdlib/time.h helpers, Darwin `__cxrt_jit_*` imports |
| `__cxstd_` | cx-pkgs `std/libc`: private names of the libc sources pinned into `cx.com` | the 19 names renamed in cx-pkgs #77 (merge `2a103a7c`, change `6702e2aa`) |

Public API, ABI and behaviour do not change; only identifier spellings do.

## Pairing with cx-pkgs #77

cx-pkgs #77 renames `std/libc` and states that cx must take its own rename in the same
`std.lock.tsv` bump (gen-libc-embed anchors, codegen name lookups, the x64 prelude, the Tape
front end). The `__cxstd_` side and the pin move belong to that std.lock lane. The `__cxrt_` side
(this design) needs no pin change and lands separately.

## Frozen legacy backends

`src/cx_codegen_x86_64.cx` and `src/cx_codegen_arm64.cx` recognise the `<stdatomic.h>` internals
by name (`__cxrt_c11_` prefix, `__cxrt_flag` member). They follow the rename under the
`CXRT-rename` row of `facts/legacy-exempt.tsv` (approver cc, expires v0.5.140); the Tape front
end uses the same prefixes. Keeping the old spellings in the frozen backends was rejected: two
spellings of one runtime name would coexist.

## Checks

`tools/check-rt-emit-allowlist.cx` and `facts/rt-primitives.tsv` list the emitted runtime
names; the oracle, Tape parity and atomic tests show unchanged output.
