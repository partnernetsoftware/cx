# `include/` — Implicit `cx.h` Prelude & Carried C99/POSIX Headers (`v0.2.0` Slot)

`cx.h` and its companion headers are available for the GCC and Clang host drivers. The flattened prelude (`cx-flat.h`) and remaining product headers arrive at the `cx.com` cutover:

- Trimmed built-in C99 and POSIX subset headers embedded into `cx.com` (`-ftrim-libc`).

Standard `.cx` library modules (`std/sys`, `std/mem`, `std/text`, `std/stream`, `std/core`) are maintained in `partnernetsoftware/cx-pkgs` (`std/`) and pinned at build time via [`../std.lock.tsv`](../std.lock.tsv).
