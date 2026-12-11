# `release/` — Public Release Notes & Verification Receipts (`v0.2.0+`)

Each tagged release (`v0.2.0` onward) records:

1. `notes-v0.2.x.md` — user-visible changes, target qualification matrix, and breaking/additive API classifications.
2. `SHA256SUMS` — cryptographic digests for `cx.com` and platform slices.
3. `receipt-v0.2.x.tsv` — source snapshot commit, `std.lock.tsv` digest, and reproducible verification summary.

## Retroactive Known Issue (`v0.5.91` .. `v0.5.115`)
- **x86_64 16-bit element pointer `++`/`--`/`+=` stride miscalculation**: All public releases from `v0.5.91` through `v0.5.115` (including `v0.5.91`..`v0.5.97` which predate per-release `notes-v0.5.x.md` files) are affected by a stride miscalculation on `x86_64` for 16-bit element pointers (`short *` / `unsigned short *` / `uint16_t *` `++`, `--`, `+=`), which can cause out-of-bounds reads or writes (`v0.5.115` fixed `+=` on 16-bit pointers, while `++`/`--` remained affected). Fixed in `v0.5.116`.
