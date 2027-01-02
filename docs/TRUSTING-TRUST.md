# Trusting trust: how cx guards its own bootstrap

cx is self-hosting: `cx.com` compiles the cx compiler source into the next `cx.com`.
In "Reflections on Trusting Trust" (1984) Ken Thompson showed the risk this creates. A compiler
binary can carry a change that is not in any source file and re-insert it every time it compiles
itself, so reading the source proves nothing about the binary. cx answers this with three checks.

## 1. A pinned seed

The compiler that starts CI builds is fixed in `build/bootstrap-pin.tsv`: a published release tag,
the asset name and its SHA-256. CI downloads that exact file and refuses it if the digest differs;
local `prepush-gates` runs take the `BOOT` compiler path passed by the caller.

## 2. A self-hosting fixed point

From the seed, the gates build g1, then g2 with g1, then g3 with g2. Local pre-push runs require
g2 and g3 to be byte-identical; CI allows one extra generation when g2 and g3 differ and then
requires g3 and g4 to be byte-identical. Differences between those consecutive generations fail
the push.

## 3. One anchor made with foreign compilers

Up to v0.5.164 every push also built cx with the C compiler of the machine. Since v0.5.165 cx is
built with cx only. Before that change the sources of commit `68cf82fc` were built three
generations deep from four different starts: gcc 11.4.0, clang 15.0.7, cx v0.5.158 and cx v0.5.163.
All four third generations are the same file:

`daadf3bef383d48460c43a91999b968f0096759bda9f411fdd6b14c088b5f299`

`facts/bootstrap-anchor.tsv` holds these four rows. The source list and compiler options are in
`facts/seed-build.tsv` of `68cf82fc`. Two further rows record the hand-off on the frozen v0.5.165
source `11ec9c41`: v0.5.158 and v0.5.163 reached the same third generation there too.

## 4. Two independently pinned releases

David A. Wheeler's diverse double-compiling builds the same source with two compilers and compares
the results. Here they are v0.5.163 (`facts/self-release.tsv`), confirmed by both anchors, and the
pinned seed. Both use Tape. Each builds the sources of
the commit under test three generations deep. The two third generations and the self-hosted g3 have
to be byte-identical.

Gate: `ddc` in `facts/prepush-gates.tsv`. Its comparator (`tools/check-ddc.cx`) is compiled and run by
the old release, never by the `g3` under test. Three negative controls run each time: one changed
byte in the first generation of either side, and one changed source line on one side. Each must fail.

## What this does not cover

These checks show that the Linux x86_64 compiler (`g3`) built in that run is the same file from both
starts (they do not cover multi-slice APE packaging or external signing). They do not show that the
source is free of mistakes; that is the job of the other gates.

The two releases are relatives: they come from earlier days of the same source. This is weaker than
building every commit with an unrelated compiler. A change hidden in both releases would pass check 4;
the anchor speaks against that, because gcc and clang, which hold no cx code, led to the same file as
both releases on `68cf82fc`. A binary that behaves differently only on later sources is not excluded.
The hardware, and the gcc and clang of the anchor run, are still trusted.
