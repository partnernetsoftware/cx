# Trusting trust: how cx guards its own bootstrap

cx is self-hosting: `cx.com` compiles the cx compiler source into the next `cx.com`.
In "Reflections on Trusting Trust" (1984) Ken Thompson showed the risk this creates. A compiler
binary can carry a change that is not in any source file and re-insert it every time it compiles
itself, so reading the source proves nothing about the binary. cx answers this with four checks.

## 1. A pinned seed

The compiler that starts CI builds is fixed in `build/bootstrap-pin.tsv`: a published release tag,
the asset name and its SHA-256. CI downloads that exact file and refuses it if the digest differs;
local `prepush-gates` runs take the `BOOT` compiler path passed by the caller.

## 2. A self-hosting fixed point

From the seed, the gates build g1, then g2 with g1, then g3 with g2. Local pre-push runs require
g2 and g3 to be byte-identical; CI allows one extra generation when g2 and g3 differ and then
requires g3 and g4 to be byte-identical. Differences between those consecutive generations fail
the push.

## 3. A second path through a different compiler

The same source is also built by the host C compiler (`cc`), with no cx binary involved
(`c-bootstrap` in `facts/prepush-gates.tsv`). Because cx is written in C, an independent compiler
can build it.

## 4. Diverse double-compiling

David A. Wheeler's diverse double-compiling closes the loop. The compiler built by the host C
compiler (step 3) compiles the cx source once more, and its output must be byte-identical to the
self-hosted g3. A change hidden in the cx binary but absent from the source would have to be
hidden in the independent host compiler in exactly the same way to pass.

Gate: `ddc` in `facts/prepush-gates.tsv`, whose comparator (`tools/check-ddc.cx`) is built and
run by the independent host C compiler (`@host`, never by the self-hosted `g3` under test), with
a negative control that plants one changed byte in a copy of `g3` and must fail.

## What this does not cover

These checks show that the Linux x86_64 self-hosted compiler (`g3`) built in that run is
byte-identical to the output built through the independent host C compiler path (they do not cover
multi-slice APE packaging or external signing). They do not show that the source is free of
mistakes; that is the job of the other gates (differential oracles, conformance, native runs on six
targets). The host C compiler and the hardware are still trusted; using two unrelated host
compilers reduces that trust further.
