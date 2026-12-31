# No gcc, no clang

Owner, 2026-12-31, said twice: cx does not use gcc or clang any more; it grows by its own means. This page says what that covers, what takes the place of each use, and
when. It is about our own work: building, testing and measuring `cx`. That users can compile C with cx is not affected.

## Where they are used today

Counted at `be9a4d65` (the first v0.5.164 train), by name in the files:

| Use | Size | What takes its place | Version |
|---|---|---|---|
| A. The host compiler builds our own checks (`@host` in `facts/prepush-gates.tsv`) | 20 gates; 39 files contain `__cx__` | cx builds them. A file has one form, for cx; rule A6d of `plans/c-modules.md` ends | v0.5.165 |
| B. A first compiler is built from the sources by gcc and by clang (`seed-build`, `ddc`, `modsys-p0-bootstrap.yml`) | 2 gates, 1 workflow | The signed release before this one is the seed, as it is in `build/bootstrap-pin.tsv` already. Instead of gcc against clang: two older releases of our own that are far apart each build the same sources, and the third generation has to be the same bytes | v0.5.165 |
| C. gcc says what the right result of a test is (`tape-e2e`, `check-diff-oracle`, `check-c99-conform`, `check-gen-cprog` and others) | among the 37 tools and 78 files of `tests/` that name one of them | The result is written down in the repository. For the cases of today it is recorded once, with the versions of both compilers and only where they agree. A new case states its result and the paragraph of C99 it comes from, or checks itself | v0.5.166 |
| D. Speed is given against `gcc -O2` (`prd.md`, sections 1 and 3) | a few numbers | The published numbers stay as history. From now on speed is compared with our own last release and with the reference release | v0.5.165 |

### Use B: two old releases instead of two foreign compilers

Tried on 2026-12-31 on Linux x86_64 with the sources of `68cf82fc`: v0.5.158, which still has the old back ends, and v0.5.163, which
has Tape only, each built the sources three times over. The third generation is the same file, sha256 `daadf3be...`.

What this shows is less than gcc against clang showed. The two releases come from the same sources of earlier days and were
built by one another, so a change that hides in a compiler and copies itself could be in both. Three things close the gap:

1. **One last anchor.** Before use B ends, the gcc chain and the clang chain are run once more on `68cf82fc`, and the third
   generation of each has to be that same file. The four hashes are written here. From then on the chain rests on a compiler
   that two foreign compilers confirmed.
2. **Each release rests on the one before.** The pair of a version is v0.5.158 and the last signed release. When v0.5.158 can no
   longer build the sources, the next older release that has its own confirmed hash here takes its place, never one without.
3. **The gate can go red.** One changed byte in the first generation of either side, and one changed source line on one side only,
   each make it fail.

## Rules

1. From v0.5.164 on, no new use. A table names every file that starts gcc, clang or `cc`, with the use (A to D) and the version in which it ends. It only gets shorter; a gate
   compares it with the tree.
2. A use ends only when its replacement has run beside it once and found the same: the same verdict for every case, the same red for every mutant. No case is dropped because
   gcc was needed for it.
3. At the end of v0.5.166 the table is empty and the gate refuses any start of a foreign compiler, on hosted machines too: the jobs run with a `PATH` without one.
4. The release criterion does not change.
5. It holds from today for work by hand, too: spot checks, trials, reviews and measurements are made with cx, its earlier releases, Tape and the emulators of `cx-pkgs`. The only
   runs of gcc or clang that are left are those of the table, until each one ends, and the one run that records the results of use C.

## What we lose, and what stands in for it

gcc and clang are a second opinion that does not share our mistakes. Two generations of cx can agree on a wrong result; two compilers from different people seldom do. After use C has
ended, nothing outside our own house tells us that a **new** test expects the wrong value. In its place:

- the recorded results, which are independent of us for everything that exists today;
- the text of the standard, named in each new case;
- a second way to run a program inside the house: the checked Tape contract of v0.5.167 allows an interpreter for Tape, which shares the front end but not the machine code;
- real programs with results of their own: SQLite and its tests, the shell compared on thousands of scripts, the Lean checker.

An error of the front end that all of these miss is possible. If a wrong value is found by a user that gcc would have shown, it is written here.

## Not covered yet

`cx-pkgs` names gcc or clang in 25 files (its fuzzer compares against gcc in `ports-native.yml`). That repository is led by the cx project, which decides the order there.
