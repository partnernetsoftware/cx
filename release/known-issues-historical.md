# Known Issues in Older Releases

This file records issues of older releases that were found after those releases were published and
that a later release had already fixed.

## 1. `calloc` returns too little memory on Linux arm64 when the size overflows (silent wrong value)

- **Affected:** default back end for `lnx/arm64`, all 34 releases from v0.5.100 to v0.5.134
  (v0.5.117 has no asset); `--via-tape` for `lnx/arm64`, all 9 releases from v0.5.100 to
  v0.5.108. Measured under QEMU on every one of these releases.
- **Fixed in:** v0.5.135; with `--via-tape`, v0.5.116. In v0.5.109 to v0.5.115 `--via-tape` refuses the
  program (`cannot open facts/tape-opset1.tsv`).
- **What happens:** `calloc(n, size)` allocates `n * size` modulo 2^64 and returns a pointer that
  is not null. The product is not checked, so the block is smaller than `n` elements, and a
  program that writes `n` elements writes past its end. C99 7.20.3 requires a null pointer when
  the space cannot be allocated.

  | Call | `n * size` modulo 2^64 | Affected releases | Expected |
  |---|---|---|---|
  | `calloc((size_t)1 << 33, (size_t)1 << 33)` | 0 | not null | null |
  | `calloc(((size_t)1 << 60) + 1, 16)` | 16 | not null | null |
  | `calloc(((size_t)1 << 32) + 1, (size_t)1 << 32)` | 2^32 | not null | null |

  Calls whose product fits in `size_t` get the whole size, except sizes near `SIZE_MAX`: see
  KI-155-28b in [known-issues-v0.5.154.md](known-issues-v0.5.154.md).
- **Not affected:** Linux x86_64 returns null for the three calls in every release from v0.5.100
  to v0.5.154, with the default back end and with `--via-tape` where it compiles the program.
- **Not measured:** `osx/arm64`, and v0.5.99 and earlier on `lnx/arm64`. For the default back end
  for `win/arm64` see the `calloc` row in [notes-v0.5.154.md](notes-v0.5.154.md) (v0.5.42 to v0.5.153).
- **What to do:** upgrade to v0.5.135 or later and rebuild the program, or check the product before
  the call:

  ```c
  if (size != 0 && n > (size_t)-1 / size) return NULL;
  return calloc(n, size);
  ```

  Measured with the three calls above on v0.5.100, v0.5.120 and v0.5.134 (default) and on v0.5.104,
  v0.5.105 and v0.5.108 (`--via-tape`). `(size_t)-1` is `SIZE_MAX`, which `<stdint.h>` of v0.5.100
  does not define.
