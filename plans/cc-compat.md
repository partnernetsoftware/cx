# `cx` in the place of `cc` for C files

Status: planned; part 1 for v0.5.168, part 2 for v0.5.169 (owner, 2027-01-02: the usual functions of `cc` have to work)

## Today

Tried on 2027-01-02 with v0.5.165 on Linux x86_64. Several `.c` files in one command become a right program, and `-I`, `-D`, `-O0` to `-O3`,
`-g`, `-W...`, `-std=c99` and `-E` are accepted. Refused as unknown: `-c`, `-S`, `-lm`, `-L`, `-pthread`, `-static`, `-fPIC`, `-shared`,
`-fno-strict-aliasing`, `-std=c11`, `-std=gnu99`, `-MMD` and `-` for the standard input. A `.a` file is not read. So a usual `Makefile`
with `CC=cx` stops at its first command.

## Part 1: options (v0.5.168)

- **O1. Accepted, because they ask for what is already so:** `-lm`, `-lc`, `-lpthread`, `-ldl`, `-pthread`, `-fno-strict-aliasing`, and `-L DIR` as long as
  no other library is named. Each name is added only after a program that needs it has been built and run.
- **O2. Accepted with their meaning:** `-std=c11`, `-std=c17` and the `gnu` spellings. The language does not change: a construct that is missing is refused
  where it stands, as today, and `__STDC_VERSION__` keeps telling the truth.
- **O3. Built:** `-MMD`, `-MD`, `-MF`, `-MT`, `-MP` (the headers that were read, as a rule for `make`), and `-` for the standard input.
- **O4. Refused with the reason and a way out:** `-l` with another name (take the library as a C module; from part 2 also an `.a` file that `cx` made), `-shared`, `-S`. An option is never passed over without a
  message when it would change the result.

## Part 2: `-c` and archives (v0.5.169)

Until 2027-01-02 `prd.md` had the rule that there is no `-c`, because `cx` looks at the whole program: borders of modules, checks across files, the same bytes at
each build. Most Makefiles need `-c`, so part 1 alone does not make them run.

The way: `cx -c f.c -o f.o` checks the file and writes its Tape, with the names it defines and needs, in a file with a mark of its own. `cx a.o b.o -o prog` reads
them, runs the checks across files, and lowers the whole program. The rules of the modules stay, and the bytes stay the same at each build. An `.a` file is
read when its members are such files. Objects of other compilers are refused by name, and other linkers cannot read ours.

- It needs the checker for Tape of v0.5.167, because a file from outside is read.
- It uses the same reader as "`cx.com` runs a delivered `.tape` file" (v0.6), so it can be a first step of it.
- `-shared` has no version. It needs position-independent code and a table of exported names on three systems; it is taken up when a program is wanted that cannot do without it.

## The five projects, and what they need beside the options

Tried on 2027-01-02 with v0.5.165 on Linux x86_64 (`v0.5.168-cc-compat-survey-ompcdx3`). Each has its own `Makefile`, unchanged; a setting that the project offers
to its users may be given on the command line of `make`, and the table of results names it.

| Project | Built and tested | What is missing beside `-c` and the options |
|---|---|---|
| jsmn 1.1.0 | `test` | nothing, it passes |
| Lua 5.4.8 | `posix`, then its tests | the names of `setjmp` and of stdio that come with v0.5.168. `linux` loads modules at run time and is not asked for |
| LZ4 1.10.0 | the static library and the program `lz4`, then `tests/decompress-partial.c` | the header `<utime.h>`; `#include "stdio.h"` with quotes (`KI-165-06`); `fileno`; `sysconf` with `_SC_NPROCESSORS_ONLN` |
| xxHash 0.8.3 | the program `xxhsum`, then `test_sanity` | `__asm__("" : "+r" (x))`, an empty template that only keeps the compiler from moving a value; `-dumpmachine` has to answer truly, and then `<emmintrin.h>` is asked for, or the build is started without the dispatcher |
| LibTomMath 1.3.0 | the static library and `test`, then `./test` | more than 64 source files in one command; an integer type of 128 bits with `mode(TI)`, or the setting `MP_32BIT` of the project; a call in a branch that is never taken to a function that does not exist |

- **Shared libraries are not part of the measure.** The default targets of LZ4 and xxHash also make one. `-shared` has no version, so their targets without it are
  measured, and the table of results says so.
- **An empty template is accepted** (v0.5.168, item 14 of its scope page): `__asm__("" : "+r" (x))` and `__asm__ __volatile__("" : : : "memory")`, with `__asm__` or `asm`
  and with or without `volatile`. It makes no instruction. The compiler takes it as the fence `__atomic_signal_fence(__ATOMIC_SEQ_CST)`, and as a read and a write of each `+r`
  operand: no value that it knew before may be used after it. Every other constraint and every template with text stays refused (`plans/asm-and-builtins.md`).
- **A branch that is never taken may name a function that does not exist** (v0.5.168, item 15). `if (0) f();`, `0 ? f() : 0` and `if (e && 0) f();` build with every
  other compiler, also without optimization, and LibTomMath chooses its source of random numbers in this way. C99 6.9p5 does not promise it. It holds where the condition
  is a constant expression, or `&&` or `||` with one such side that settles it, and where no label inside the branch is the target of a jump from outside. The branch is still
  checked as C. A call that can be reached is refused as today.

**What was tried on 2027-01-02.** The packages of v0.5.168 joined (`9a5b197b`, `2012b6cc` and the earlier ones), all sources in one command, on Linux x86_64. What is missing
in the table was put in by hand.

| Project | Result |
|---|---|
| LZ4 | `lz4` packs and unpacks 346 KB without a difference at levels 1, 9 and 12; `decompress-partial` passes |
| xxHash | `xxhsum -H1` gives `44bc2cf5ad770999` for `abc`; `test_sanity` was not run |
| LibTomMath, `MP_32BIT` | its tests: 41 pass, 0 fail |

## Done when

| What | Measure |
|---|---|
| Real programs | Five C projects by other people, chosen before the work starts, each with its own `Makefile` and its own tests. The targets stand in the table above. The result says for each whether `make CC=cx` and its tests pass. Part 1 states the number before and after; part 2 is done at five of five |
| No silent change | Every option of this page is a case of one check: accepted and run, or refused with its text |
| Results | A program built with `-c` and then joined has the same output as the one built in one command, on all six targets |
| `make` | After a header changes, exactly the files that read it are built again |
