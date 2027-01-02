# The test suite, layer by layer

Every gate belongs to one of ten layers. `facts/gate-layers.tsv` gives the layer of each gate of
`facts/prepush-gates.tsv`. A new test goes into the layer whose question it answers.

| Layer | Question it answers | Where the cases are |
|---|---|---|
| `lang` | Does C99 code give the same result as with gcc? | `oracle/`, `oracle-x64/`, `oracle-arm64/`, `x86_64/`, `c99-conform/`, `pp-oracle/`, `tcc-oracle/`, `spec/`, `pp-backends/`, `tests2/` (read by one TCC case), `unisacc-b2/`, `unisacc-c/` |
| `cx` | Do modules, exports, aliases and C modules hold their borders? | `modules/`, `conform/`; many cases are inside `tools/check-cx-modules.cx` |
| `lib` | Does the C library behave as on the system? | `oracle-libc-fp/`, `oracle-p9/`, `snprintf-fnptr/`, `time-family/`, `signal/`, `tape-host-threads/` |
| `safe` | Is a memory fault refused or reported, and a correct program left alone? | `check-s3-*.cx`, inside `tools/check-safety.cx`, `tools/check-tape-safety.cx` and `tools/check-tape-heap-safety.cx` |
| `back` | Are Tape, the lowerers and the images right? | `tape/`, `tape-*/`, `arm64-darwin-tables/`, `base-complete/` |
| `native` | Does it run on the real system, on six targets? | `native-probe-smoke/`, `old-windows/`, `oracle-win-expected/`, `darwin-posix/`, `win-own-names/` |
| `self` | Does the compiler build itself, byte for byte? | no cases: it builds `src/` |
| `speed` | Is it as fast as the last release? | `bench/`, fact tables |
| `real` | Do real programs still build and run? | cx-pkgs, moltbaby, the SQLite source |
| `tool` | Do the command line, the gates and the release rules work? | `cli/`, `release-literals/` |

## Rules

1. **One question, one layer.** A test that fits two layers goes to the one whose fault it would find first.
2. **A settled rule has a test on the day it is settled**, red until the compiler holds it. A rule in `prd.md`
   without a gate is an open item of the next scope page.
3. **Pairs.** A refusal test has a twin: the nearest correct program, which must build and run.
4. **Red first.** The new case fails with the last release. A mutant that only this suite kills shows that it can fail.
5. **Both ways of running:** `-run` and a built file. For the `cx`, `lib` and `safe` layers: on all six targets.
6. **Cases are files** in the folder of their layer, not text inside a tool, when they can stand alone.
7. **Emulation finds faults early; it does not replace a native run** before a release.

## Where a program of another system runs

One set of words for `cx` and `cx-pkgs` (the owner, 2027-01-01):

1. **The program alone, without an installed system.** `cx-darwin` runs macOS programs and `cx-win32` runs Windows programs on our own Linux machines. `cx-darwin`
   is our own implementation of the macOS system interface; it is not a virtual machine of macOS and holds no file of it. This comes first, every day.
2. **A whole machine.** `cxemu` with our own small Linux and Windows images: started once, kept as a snapshot, forked for a test and thrown away.
3. **The real system.** Hosted runners and the M4. It is the only one that gives a receipt (`AGENTS.md`).

Two names that belong together (the owner, 2027-01-01): **`cxsimu`** is the first kind, programs in user mode, and **`cxemu`** is the second,
whole machines. Under `cxsimu` no other system is started: our own code answers the system calls of the program, as Wine does. In `cxemu`
the guest has its own kernel and we play the hardware. Whether the program runs natively or on a software CPU is a separate question and can
be so in both. `cx-darwin` and `cx-windows` (until now `cx-win32`) are parts of `cxsimu`; `cx-linux`, for Linux arm64 programs on our x86_64 machines, is planned as the
third. `cxemu` is for our own development and research, in parallel to hosted runners; it is not a mature product and others are advised not
to use it in products or commercially. The whole picture stands in the PRD of cxemu in `cx-pkgs` (`apps/cxemu/prd/`).

When a batch of checks may move from the third to the first: `plans/process/orch-release-train.md`, "A batch of macOS checks leaves the lane".

## Order of a change

`lang` and the layer of the change first, on the local machine. Then the emulated targets. Then the lane with
the native targets. `self`, `speed` and `real` before a landing. The whole table before a release.

**The compiler itself as a Windows program, before a push.** A change of the code that starts a program, passes on its exit status, or works with files and temporary
directories (`src/cx_host_v2_*.cx` first of all) is tried in `cx-win32` on the local machine: build the compiler for win/x86_64, then let that `cx.exe` run small
programs. At least: a normal exit, a negative exit status, a crash, a program that does not exist, an argument with spaces, much output. `cx-win32` passes on the low 8 bits
of the status, so -5 is 251 there and the crash code 0xc0000005 is 5. Status 125 means that `cx-win32` lacks something: it is printed as `NOT RUN`, never as a pass.

On 2027-01-01 a version of the compiler gave 127 for both, and only the hosted Windows jobs saw it. In `cx-win32` the same two programs show it in less than 0.2 seconds
each. This screen finds faults early; the receipt still comes from the real system.

## Known gaps

- The `cx` layer is thin for its weight: 14 of 367 gates. C modules, whole-module aliases and the refusal of `#include`
  have no gate yet; they come with v0.5.161.
- The `safe` layer has 11 gates and none for `--check` on Windows; it grows in v0.5.162.
- Many module and safety cases are text inside one tool, so that a reader cannot see what is covered.
- `oracle-baseline-logs/` has no layer yet: find who reads it, then sort or archive it.
- `tests/` has more than a hundred loose files at its top level. Each moves to the folder of its layer when it is next touched.
