# No gcc, no clang

Owner, 2026-12-31, said twice: cx does not use gcc or clang any more; it grows by its own means. On 2027-01-01 the owner added: nothing but `cx-gcc.com` and
`cx-clang.com` may still use them. This page says what that covers, what takes the place of each use, and when. It is about our own work: building, testing and
measuring `cx`. That users can compile C with cx is not affected.

**The one exception** is the product itself: `cx-gcc.com` and `cx-clang.com` hand `.cx` sources to the gcc or clang of the user (`docs/HOST-DRIVERS.md`). Their
sources (`tools/cxcc.cx`, `tools/gcc_cx.cx`, `tools/clang_cx.cx`, `tools/build-cxcc-host.cx`, `tools/build-cxcc-ape.cx`), their tests
(`tests/conform/check-host-drivers.cx`, `tests/conform/check-host-arm64.cx`) and the rows of `tools/check-run-cache.cx` that run them may start gcc and clang. They run in jobs of
their own. No other gate waits for them or takes a result from them.

## Where they are used today

Counted at `be9a4d65` (the first v0.5.164 train), by name in the files:

| Use | Size | What takes its place | Version |
|---|---|---|---|
| A. The host compiler builds our own checks (`@host` in `facts/prepush-gates.tsv`) | 20 gates; 39 files contain `__cx__` | cx builds them. A file has one form, for cx; rule A6d of `plans/c-modules.md` ends | v0.5.165 |
| B. A first compiler is built from the sources by gcc and by clang (`c-bootstrap`, `ddc`, `seed-build`, `seed-ifaces`, `modsys-p0-bootstrap.yml`; `tools/build-win-host.cx` with zig) | 4 gates, 1 workflow, 1 tool | The signed release before this one is the seed, as it is in `build/bootstrap-pin.tsv` already. Instead of gcc against clang: two older releases of our own that are far apart each build the same sources, and the third generation has to be the same bytes | v0.5.165 |
| C. gcc says what the right result of a test is (`tape-e2e`, `check-diff-oracle`, `check-c99-conform`, `check-gen-cprog` and others) | 28 tools and tests | The result is written down in the repository, see "Use C" below. A new case states its result and the paragraph of C99 it comes from, or checks itself | v0.5.165 |
| D. Speed is given against `gcc -O2` (`prd.md`, sections 1 and 3) | a few numbers | The published numbers stay as history. From now on speed is compared with our own last release and with the reference release | v0.5.165 |

### Programs of another system or processor: cxsimu and cxemu, not Wine, QEMU or UTM

Owner, 2027-01-02: we do not use Wine, QEMU or UTM; tests across systems and processors run on our own `cxsimu` (programs) and `cxemu` (whole machines). This holds for
CI and for local runs.

| Was | What takes its place | Version |
|---|---|---|
| Wine, one step of the linux-x86_64 cell of `cx-behav-gate.yml` (73 SQLite checks as a win/x86_64 program) | `cx-windows`: the same 73 checks pass on 2027-01-02, 0.03 s. The two native Windows cells run them too, and a failure there stops the run | v0.5.167 |
| QEMU for lnx/arm64, CI: the linux-x86_64 cell and the full run | the native linux-arm64 cell, and an arm64 machine for the arm64 part of the full run; no case is dropped | v0.5.167 |
| QEMU for lnx/arm64, local runs | `cx-linux` on the software CPU `vm.a64`. Until it runs: arm64 code is tried as an osx/arm64 program with `cx-darwin`, which uses that CPU today | with the first `cx-linux`, v0.5.167 at the latest |

- Exit code 125 of a `cxsimu` tool (a function that is not written yet) is a failure of the step, never a pass.
- A pass on `cxsimu` is quick evidence. The native cell stays the last word, and a release needs it.
- `tools/check-no-foreign-cc.cx` refuses a workflow or a tool that installs or starts Wine, and QEMU as soon as its last use is gone, both in v0.5.167.
- QEMU is gone when no file in `.github/`, `tools/`, `tests/` and no gate row can start it: the argument `--qemu`, the variable `QEMU_AARCH64`, the placeholder `@qemu` and every default runner
  of that name go as well. Notes of old releases and recorded results keep the word.

### cxsimu in our own CI

Owner, 2027-01-02: `cxsimu` is to help our own CI soon; what it lacks is repaired. The compiler of the target and the checking program both run inside `cxsimu`. They take the
machine for that system, and read the results that were recorded on the real one; no check is rewritten.

Measured on 2027-01-02, on Linux x86_64 with the head of v0.5.167 (emulation, not native evidence):

- `tools/check-diff-oracle.cx` as an osx/x86_64 program in `cx-darwin`: 7.5 seconds. 773 programs agree with the record; 8 differ in the same way on the real machine; 10 differ only here.
- The same check as a win/x86_64 program in `cx-windows` stops at its private directory: `whoami.exe` and `icacls.exe` are missing. 67 of 169 gates stop at this one place.

Order:

1. A gate on Linux x86_64 runs `check-diff-oracle` for osx/x86_64 in `cx-darwin`. A table names the programs that differ only there, each with its cause; a new difference is red, and a row whose
   program agrees again is red too. Target: v0.5.167.
2. The same for win/x86_64 in `cx-windows` as soon as the two programs exist there, and for osx/arm64 on the arm64 machine of GitHub.
3. A lane asks these gates first. The six native cells run for a train, a freeze and a release; their number of cases does not go down.
4. In `cx-behav-gate.yml`, for `lane/**` only, one Linux job comes before the six native cells: the start layer in `cx-darwin`, the arm64 mutation rows and the arm64 oracle in `cx-linux`. When it is
   red, the native cells do not start; when it is green, all of them run. Version branches, `main` and a release do not wait for it. The same screen runs here before the push. Target: v0.5.168.
5. `cx-windows` joins that job when its stack is like the one of Windows: reserved, committed page by page, with a guard page. Today it does not see a function that skips the guard page.

Where the time of CI goes, measured on `8bc312d1` (Behavioural 53270600482, full run 53270600512):

| Part | Time | What changes it |
|---|---|---|
| Behavioural, `linux-x86_64` | 571 s, the longest cell; 427 s of it are the prepush shards in one job | Two jobs share the shards. The check of exact coverage counts both |
| Behavioural, `windows-arm64`, `macos-x86_64`, `windows-x86_64` | 449, 401 and 343 s; 161, 151 and 103 s of them are the lock, parity and conform checks | They stay native. `cx-windows` and `cx-darwin` run the same checks before a push |
| Full run, mutation rows on arm64 | 51 jobs, 1715 s of machine time. 42 rows need an arm64 machine; a job spends about 13 of its 34 s on the gate | The rows that arm64 has to judge go into three jobs |
| Full run, mutation rows on x86_64 | 51 jobs, 3937 s; a job takes 78 s on average | About 17 jobs. Each group of rows keeps its own limit of 86 s, and `mutation-union` checks that no row is lost. Target: v0.5.168 |

How long jobs wait for a machine, measured on 2027-01-02: a job of a push waits 5 to 18 s in the median. The full run 53266437990 met other full runs: 160 jobs, and the median wait was 630 s on x86_64
and 1750 s on arm64. With the arm64 mutation rows in three jobs the plan has 109 jobs. The first train of v0.5.168 needed seven pushes to its lane; the seventh was all green.

What `cxsimu` lacks for the checks before a push:

| Checks | Runs in | Lacks |
|---|---|---|
| The macOS x86_64 oracle | `cx-darwin` | nothing: in CI and before a push since v0.5.167 |
| The Linux arm64 oracle | `cx-linux` | nothing: the same |
| The mutation rows and the `nn` checks that need arm64 | `cx-linux` | `faccessat` and `fchmodat`; the cx project writes them first. Then a run shows what is next |
| The gates as win/x86_64 programs | `cx-windows` | `whoami.exe` and `icacls.exe`; 67 of 169 gates stop there |

The 56 red arm64 cells of 2027-01-02 had two causes, and both were a program built for the wrong processor: a run in `cx-linux` before the push shows that kind. A signal number that differs on the real machine is not proved by it.

### The goal: no third-party product in our own work

Owner, 2027-01-02: the cx universe grows by itself; the goal is to use no third-party product. Each outside tool that our own work still starts has a row here, with what
takes its place and the version in which it goes. "Not possible yet" is a row with a plan, not an end.

| Tool | Where | What takes its place | Version |
|---|---|---|---|
| rsync | the full run, `tools/corpus_stage.cx` | a copy written in cx | v0.5.168 |
| bubblewrap | the full run: a read-only tree, no network, no home | `cx-ctr` of cx-pkgs, which has the same namespaces; the cases "writes outside", "reaches the network" and "reads the home directory" have to fail under it first | v0.5.168 |
| Valgrind | instruction counts: `compile-ir.yml` and the Ir tools | the software CPU `vm.x86`, which counts each instruction, with a lnx/x86_64 program under `cx-linux`. Both count side by side for one version; the limits are then set by measurement and get no looser | side by side in v0.5.169, Valgrind goes in v0.5.170 |

Not meant: the operating systems and machines on which cx has to run (the native cells, the old Windows images), because they are what is tested; GitHub and the signing
service, which are services; the C library and the DLLs of a system, which a program of that system needs.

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

### Use C: the results are recorded without another run of gcc

A gate of use C is green only when cx and gcc gave the same result for every case. So on a commit where these gates are green, the output of cx **is** the output that gcc
gave, and cx can write it down. No new run of gcc is needed.

1. **Record.** On one commit with all lanes green, cx writes the exit code and the output of each case, for each target on its own machine. The file names the commit and
   the numbers of the runs that compared it with gcc or clang. Such a result is as good as the comparison was.
2. **What gcc did not confirm is not recorded as confirmed.** Cases that are skipped, refused or listed as a known difference keep their mark. Cases of a tool that no gate runs, or
   that runs its self-test only, have no comparison behind them: such a case gets its result from the text of C99, or it is left out by name with a reason.
3. **Values that change are not frozen.** Addresses, times, process numbers and values of the system's headers are checked by a rule of the test, not by recorded text.
4. **Generated programs.** The seeds of today are recorded. A new seed is compared between v0.5.158, which has other back ends, and the compiler under test, and on the
   emulated targets.
5. **The gate can go red.** One changed byte in a recorded result makes the gate fail.

**A library that another compiler built.** Six tests load a library that Apple clang or Microsoft's compiler built, and call it from a program that cx built: the pointer calls on macOS
(`x86_64` and `arm64`), and on Windows the edge cases, the callback filter and the two sets of records. An output on record is no substitute there, because the test is the call
itself. So the library is kept in the repository as test data, taken from the last run of the present steps, with its SHA-256, the number of that run, the command and the source.
Each run builds the side of cx anew, compares the SHA-256, loads the library, calls it and compares the output. A missing file or another SHA-256 is red. For each place a mutant
that breaks the calling convention of cx has to be red in the old step and in the new one. When cx can build such a library itself, that one is compared with it and takes its place.

**The seven gates on Linux.** They ask `target_ref_select` for a compiler. They are of two kinds:

- *The other compiler only says what to print* (`tape-cond-branch`, `tape-mov-fold`, `tape-ext32`, and the reference programs of `linux-sysv-boundary` and `o1-abi-host`): the output is
  recorded, as for the other tests of use C.
- *The other compiler builds a library that cx calls, or that calls cx* (`linux-sysv-boundary`, `o1-abi-host`, `tape-host-library`, `tape-host-threads`): the library is kept as test data, for
  `x86_64` and for `arm64`, by the rule above.

`tape-foreign-stack` was counted with them, but it starts only cx. The mutants of a gate move with it, in the same push.
The records of macOS and Windows are the same ones the emulated screen compares with.

## Rules

1. From v0.5.164 on, no new use. A table names every file that starts gcc, clang or `cc`, with the use (A to D) and the version in which it ends. It only gets shorter; a gate
   compares it with the tree.
2. A use ends only when its replacement has run beside it once and found the same: the same verdict for every case, the same red for every mutant. No case is dropped because
   gcc was needed for it.
3. From v0.5.165 on, the exception is all that is left. The gate refuses any other start of a foreign compiler, on hosted machines too: all other jobs run with a `PATH` without one.
4. The release criterion does not change.
5. It holds from today for work by hand, too: spot checks, trials, reviews and measurements are made with cx, its earlier releases, Tape and the emulators of `cx-pkgs`. The only
   runs of gcc or clang that are left are those of the table, until each one ends.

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

## When v0.5.158 stops building our sources

Settled on 2027-01-01. v0.5.158 knows no C modules, so 49 functions declared by hand stay in `src/` as long as it has to build them
(`facts/declared-by-hand.tsv`, rows that end before v0.5.167). Three uses hold it there: the pair of releases in `tools/check-ddc.cx`, the
speed of the self build in `tools/check-tape-d6.cx`, and the instruction count in `tools/check-tape-self-ir.cx`. They end in the first days of v0.5.166, in this order:

One row was added on 2027-01-01 (`cxm_released`, for the warnings of a build), although the list only shrinks: the function is in `src/cxmod.c` like 38 others, and there
was no other way while v0.5.158 builds these sources. It ends on the same day. It is the only one: a new function of `src/cxmod.c` after v0.5.165 waits for the C module.

1. **v0.5.163 takes the place**, for all three. It has its row in `facts/bootstrap-anchor.tsv`, so gcc, clang and v0.5.158 came to the same file as it did.
2. **One last run side by side**, on the frozen commit of v0.5.165: v0.5.158 and v0.5.163 each build it, and the third generation is the
   same file. Its hash is written into the anchor table. After that v0.5.158 builds no newer source.
3. **The limits move by measurement and get no looser.** Both releases are measured on that commit, on one machine, on one day. New limit = old limit x (ratio
   with v0.5.163 / ratio with v0.5.158), rounded down. A compiler that the old limit refuses on that commit is refused by the new one as well.
4. **Each of the three shows once that it still goes red** with the new reference.
5. Only then the 38 functions of `src/cxmod.c` and the 10 of Windows leave the list.

`facts/old-release.tsv` is not changed for everybody: what v0.5.158 does without building our sources (small programs, timing, the trading corpus) stays.
