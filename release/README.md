# `release/` — Public Release Notes & Verification Receipts (`v0.2.0+`)

Each tagged release (`v0.2.0` onward) records:

1. `notes-v0.2.x.md` — user-visible changes, target qualification matrix, and breaking/additive API classifications.
2. `SHA256SUMS` — cryptographic digests for `cx.com` and platform slices.
3. `receipt-v0.2.x.tsv` — source snapshot commit, `std.lock.tsv` digest, and reproducible verification summary.

## Retroactive Known Issue (`v0.5.91` .. `v0.5.115`)
- **x86_64 16-bit & 32-bit pointer stride miscalculation**: All public releases from `v0.5.91` through `v0.5.115` (including `v0.5.91`..`v0.5.97` which predate per-release `notes-v0.5.x.md` files) are affected by `x86_64` codegen miscalculating element stride on 16-bit pointers (`short *`/`unsigned short *` `++`/`--`/`+=`, with `+=` fixed in `v0.5.115`) and statement-level prefix `++p`/`--p` on 32-bit pointers (`int *`/`unsigned int *`), which can cause out-of-bounds reads or writes. Minimal repro: `short b[4]={100,-300,500}; short *p=b; p++; printf("%d\n",(int)p[0]);` (expected `-300`, observed `0`) and `int b[4]={10,20,30}; int *p=b; ++p; printf("%d\n",*p);` (expected `20`, observed `335544320`). **Fixed in v0.5.116.**
- **x86_64 parenthesized dereference write width**: `*(p) = v` (e.g. via macro `#define SETP(p,v) (*(p)=(v))`) on 8/16/32-bit pointers writes 8 bytes, clobbering adjacent memory (all public releases `v0.5.91`..`v0.5.115`). Minimal repro: `static int *gi; int b[4]={0,77,0,0}; gi=b; (*(gi))=7; printf("%d %d\n",b[0],b[1]);` (expected `7 77`, observed `7 0`). **Fixed in v0.5.116.**
