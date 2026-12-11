# `release/` — Public Release Notes & Verification Receipts (`v0.2.0+`)

Each tagged release (`v0.2.0` onward) records:

1. `notes-v0.2.x.md` — user-visible changes, target qualification matrix, and breaking/additive API classifications.
2. `SHA256SUMS` — cryptographic digests for `cx.com` and platform slices.
3. `receipt-v0.2.x.tsv` — source snapshot commit, `std.lock.tsv` digest, and reproducible verification summary.

## Retroactive Known Issue (`v0.5.91` .. `v0.5.115`)
- **x86_64 16-bit/32-bit pointer stride and parenthesized 32-bit dereference write**: All public releases from `v0.5.91` through `v0.5.115` (including `v0.5.91`..`v0.5.97` which predate per-release `notes-v0.5.x.md` files) are affected by (a) `x86_64` 16-bit element pointer `++`/`--`/`+=` (`short *` / `unsigned short *` / `uint16_t *`) and 32-bit element pointer prefix `++p`/`--p` (`int *` / `uint32_t *`) stride miscalculation (`v0.5.115` fixed 16-bit `+=` while 16-bit `++`/`--` and 32-bit prefix `++p`/`--p` remained affected), and (b) `x86_64` parenthesized dereference write `*(p) = v` on a 32-bit pointer clobbering adjacent 4 bytes. Both issues can cause out-of-bounds reads or writes and are fixed in `v0.5.116`.
