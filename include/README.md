# `include/` — Implicit `cx.h` Prelude & Carried C99/POSIX Headers (`v0.2.0` Slot)

Populated at `v0.2.0` cutover with:

- Implicit `.cx` unit prelude (`cx.h` / `cx-flat.h`).
- Trimmed built-in C99 and POSIX subset headers embedded into `cx.com` (`-ftrim-libc`).

Standard `.cx` library modules (`std/sys`, `std/mem`, `std/text`, `std/stream`, `std/core`) are maintained in `partnernetsoftware/cx-pkgs` (`std/`) and pinned at build time via [`../std.lock.tsv`](../std.lock.tsv).
