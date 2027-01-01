# v0.5.165: a front-end cache for library modules, shared by `cx check` and `cx build`

Status: approved design, revision 2. The rulings are in section 11. No source is changed yet.
Base of all numbers: `4f34730f` (`v0.5.163` branch), cx-pkgs pin `f43b0422`.
Source of the item: `prd.md`, table row v0.5.165 and section "Later", first item.

## 1. Decision summary

- Cache three results for each program: the planner's record of a module (M), the preprocessed text of a module (U), and the
  state of the Tape front end after the last library module (P).
- P alone cannot reach the goal. Only about 110 of the 906 ms are the front end proper; about 165 ms are the planner and the
  preprocessor on library files, before the front end starts.
- Two steps without a cache come first: S0, one read and one scan of each file, and W, one shared pass over the joined text. Then
  everything is measured again, and only then cc decides on M, U and P (section 10). The numbers for them below are estimates.
- With all steps the estimate is about 632 ms. The limit is a ratio of 0.70 on one host, not a number of ms.
- Entries are named by content. Files are read and hashed on every run; time stamps decide nothing.
- A bad, old or missing entry is a miss, never an error. The compiler writes an entry only when that stage gave no message.
  What `cx check` counts without a message is stored in the entry (section 4.4).
- The run cache stays as it is. This cache works only when the run cache misses, and for `check` and `build`, which have none.

## 2. Measurements

Host: 16 logical cores, Intel Xeon (Skylake), x86_64 Linux, shared with other work (load 11 to 24). Compiler: the base above, built by
itself. Program: `apps/cxsh/cxsh.cx` (31 units, 1.32 MB of source, 1.06 MB after preprocessing). "Libraries only" is a file with the
19 `use` lines of `shell.cx` and an empty `main`. Values are the minimum of 15 runs, in ms, target `lnx/x86_64`. The stage split
comes from a scratch build with timers; it is not in the repository.

| Stage | cxsh | Libraries only | What the cache can take away |
|---|---:|---:|---|
| Module planner (`cxm_plan`) | 173 | 119 | about 110 (M) |
| Preprocess and join the units (`merge_planned_units`) | 82 | 51 | about 45 (U) |
| `isolate_c_modules` | 57 | 25 | part of 30 (W) |
| `own_reserved_functions`, word scans, declaration check | 39 | 19 | part of 30 (W) |
| Tape front end (`tape_compile_with_runtime`) | 305 | 138 | about 110 (P); the rest is start and end code |
| Lower | 242 | 116 | nothing: not a front-end result |
| Link and write | 4 | 3 | nothing |
| Total | 925 | 480 | |

Stage minima need not add up to the total. `prd.md` gives 906 ms for the same edit with v0.5.162, as a median on a quieter host.

Other facts used below:

- `cx check cxsh.cx` takes 670 ms, the libraries alone 358 ms, a file that uses only `sys.proc` 198 ms. The base and v0.5.162 are
  equal here within the noise.
- The planner reads each `.cx` file three times and scans it at least twice: `cxu_visit`, then scan and project, then
  `cxm_checkcalls`. For the libraries alone these three take 31, 50 and 34 ms.
- After the last library unit the front end has written 2.0 MB of Tape text and holds 737 functions, 105 globals, 45 typedefs,
  61 records and 229 strings.
- SHA-256 inside cx runs at about 195 MB/s on this host (464 KB of `shell.cx` in 2.4 ms).

## 3. Expected result

Estimates, starting from the 906 ms of `prd.md`. Only the stage times above are measured.

| Step | Change | Total after it |
|---|---:|---:|
| P: front-end state after the libraries | -110 | 796 |
| M: planner records | -110 | 686 |
| U: preprocessed units | -45 | 641 |
| Cost of keys, reading, verifying and restoring | +35 | 676 |
| W: whole-text passes use a summary for each library unit | -30 | 646 |
| S0: what it still saves on the edited file when M covers the libraries | -14 | 632 |

The +35 is: hash 1.3 MB of source (7), hash the joined library text (3), verify about 3.5 MB of entries (18), restore (7).

The table shows the end of all steps, not the order of work. S0 and W land first and take a part of what M and U would save:

- S0 alone removes two of three reads and at least one of two scans for every file. For `cxsh` one round of reads takes about 10 ms and one round of
  scans about 15 ms, so S0 alone gives about 35 ms, and M is then worth less than 110 ms.
- W has two parts. Without a cache, the passes after the join share one scan of the text instead of one each. The -30 also needs the summaries that U
  stores. How much the first part gives alone is not known.
- The default safety check (next section) adds work in `pp_unit`. That raises the total and the value of U.

So the values of M, U and P in this table are not a basis for a decision. The measurement after S0 and W is.

For `cx check` the same steps give about 670 -> 396 ms for `cxsh`. A later goal in `prd.md`, 595 files in less than 1 s, is **not** reached by this
design: it also needs one process for many files.

### 3.1 The default safety check changes the numbers

The fifth train of v0.5.163 will check every `.cx` file by default (`plans/p7-safety-design.md`, "Default warnings in v0.5.163"). In the base only files
with `#pragma cx safe` are checked (`s3_check`, called at the end of `pp_unit`). On 2026-12-31 the train had not landed, so this revision has
**no** number for it. When it lands, before any other work:

- measure `cx check` and `cx build` of `cxsh`, of the libraries alone, and of a file that uses only `sys.proc`, as in section 2, with the commit
  before the train and the train in turn;
- put both columns into section 2 and correct the estimates of section 3.

## 4. What is stored

One directory, `<run cache root>/fe/`, with three kinds of entry. "Library module" means a unit that the planner resolved from `std/`,
`pkgs/` or a locked package: a file in `std/` or `pkgs/` below the root of the packages (`cx_from_library`). A file named on the command line is
never one, and neither is an application module in `apps/` such as
`cxsh.shell`.

### 4.1 M: planner record of one module

Contents: the `use` lines with their aliases, the exports and types that `cxm_scan` and `cxm_project` find, both interface texts
(`cxm_text`, full and types only), and the calls that `cxm_checkcalls` has to judge, each with its line.

Still done on every run, never taken from the cache: resolving each `use` to a file, the lock file and package rules, cycles,
`cxm_usechk`, `cxm_collisions`, and the judgment of the recorded calls. These depend on the whole program.

A module has no record when the planner says anything about it, when it may take an item from a macro of another file (its text has the name of
such a macro), or when `cx check` would refuse an `#include` in it. When a recorded call is refused, the file is read as usual, so the
messages name each place.

The package root and the lock row are not in the key: resolving is never taken from the cache, and the record depends on the path and the bytes that
it gives. `cxpack.tsv` is in it, because the planner compares the export list with it.

### 4.2 U: preprocessed text of one unit

Contents: the text that `pp_unit` makes of a `.cx` library file before the safety check, its segment marks (offset, line), the macros that it
leaves in the table, and two flags: `#pragma cx safe`, and a name of more than 63 characters.

The safety check runs on this text every time, on a hit too. So `check` and `build` share one entry, and the messages and the count of
section 4.4 do not come from the cache. What the checker finds in the library is a step of its own.

The declarations that the first `.cx` unit gets from the standard headers stand before the stored text and are made on each run.

Only `.cx` units. A C module may include any file, so it is preprocessed as before; the two in `cxsh` take 1 ms together.

A unit is not stored when it

- has an `#include` or an embedded file, or asks `__has_include`;
- was refused, or gave a warning;
- leaves `#pragma pack` on;
- has a `use a as q`, or sees a macro whose body says `q::name`: such a name means a module by its place in the program.

`__COUNTER__` and `__LINE__` begin again in each unit, so they do not matter.

### 4.3 P: front-end state at the end of the library prefix

The units are sorted by the number of their dependencies, so libraries normally stand before the program. The library prefix is the longest run
of library modules, and of C modules they use, at the start of that order. One entry holds the state of `fe_c_to_asm` where the next unit begins:

- the Tape text written so far,
- the tables: functions, globals, typedefs, records, enumerations, signatures, strings, stores, traps, labels and counters,
- the runtime parts that the libraries asked for.

Rules for the format:

- Each field is written by name. No memory image, no pointer, no structure copied as bytes. A place in the source is an offset into
  the joined text, which is the same text on a hit.
- Hash tables are not stored; they are built again.
- Every member of `Fe`, and every file-level variable that `fe_c_to_asm` changes, has a row in a new table
  `facts/fe-cache-state.tsv`: `saved`, `rebuilt`, `in-key` or `empty-here`. A gate reads the sources and refuses a member without a
  row. Without this gate, a member added later would be lost silently and give wrong code.
- `empty-here` is checked when an entry is made: if the value is not empty, nothing is stored.

When the last program unit makes the front end start again with other options (`FE_THREADS`, `FE_LIBRARY_ERRNO`, `FE_APART`,
a larger alignment), each pass looks up its own entry, because the options are in the key.

If the whole prefix misses, the longest stored shorter prefix is used. Probing goes from long to short and opens only a file that exists.

### 4.4 Messages, warnings and the count of reads that are not proven

U stores the text before the checker, which runs each time, so of these rules U needs only the first. The others are for an entry with what the
checker finds in a library, the step after U.

From the fifth train on, `cx check` ends with one line that gives the number of reads it could not prove, and an option lists them. In a file without a
pragma these reads give no message where they stand. An entry that leaves them out would make the number too small, and nobody would see it.

- **Refusal or warning in a unit:** the unit is not stored. The stage runs again each time and prints the message itself, in the usual
  order.
- **Read that is not proven, without a message:** the entry stores each one with file, line and name, in the order of the checker. On a hit
  they are added to the list of the program. The last line and the option read this one list; they never ask whether a unit
  came from the cache.
- **Entry written by `cx build`:** it holds the same list, although `build` does not print it. If `build` does not count, it stores the
  mark "not counted". `check` takes such an entry as a miss and writes the complete one.
- **Zero fill:** in a file with `#pragma cx safe` the checker changes the text. The changed text is what the entry stores. Such a read gives a warning, so the
  unit is not stored anyway.
- **What the checker knows about other files:** a function that always ends the program, or that writes through its parameter, changes the
  result in the files that call it. This can change when only a body changes. So its key contains, next to the interface texts, a digest
  of what the checker used about functions of other units.
- **Warnings of the front end inside the prefix:** P is not stored.

## 5. Keys

A key is SHA-256 over a tagged stream. Each field has a length in front, as `dep_key` does now. The kind of the entry and a format
number come first.

| Input | M | U | P |
|---|:-:|:-:|:-:|
| Format number of the entry kind | x | x | x |
| Compiler: version text and identity of the running image (device, inode, size, mtime, ctime) | x | x | x |
| Target, and hosted build or not | x | x | x |
| Path of the unit as the compiler spells it | x | x | x |
| Module name | x | not needed: the text does not have it | x |
| The `cxpack.tsv` beside the file, or that there is none | x | | |
| SHA-256 of the source bytes | x | x | through the text |
| The macros the unit sees, in order: name, parameters, body, and whether their module keeps them to itself | | x | through the text |
| Macros: `-D`, `-U` in order, and the built-in ones | x | x | through the text |
| Which standard headers and prelude texts came before | | through their macros | through the text |
| What the safety checker used about functions of other units (section 4.4) | | not needed: it runs each time | through the text |
| Options of the safety checker, and the version of its rules | | not needed | through the text |
| The joined text of the prefix, after `isolate_c_modules`, `own_reserved_functions` and all later edits | | | x |
| Modes of the front end: options, quantum, bounds, `--check`, host calls (`sysv_host`, `maps_code`), context kind, `regions`, names set apart, late static names | | | x |
| Answers about module visibility (section 5.2) | | | x |

### 5.1 Why P is keyed by the final text

A program can change the text of a library that it uses. If it defines `close` itself, `own_reserved_functions` renames that name in other
files too. Keying P by the text after all such edits covers this and every similar case, without a list of cases.
The cost is that these passes must run first; W makes them cheaper.

The path is in the key because it is part of the output: messages and traps contain `file:line`. The same library reached from another
directory is spelled differently, and gets another entry.

### 5.2 Answers that depend on the whole program

While the front end reads a library it asks the planner questions through callbacks (`cx_fn_home`, `cx_fn_private`, `cx_type_rank` and others).
Some answers depend on files after the prefix. Example: `cx_fn_private` gives 2 when another file of the program has a function of that name.

So a P entry also records each distinct question asked while the prefix was read, with its answer. A lookup asks them again
and takes the entry only when every answer is the same. The number of distinct questions is not measured yet; it is the first
thing to measure. If asking again costs more than 5 ms for `cxsh`, use a digest of the visibility tables instead.

### 5.3 What is deliberately not in a key

- The time stamps of source files. A `touch` keeps the hit; a change of content with the old time stamp is a miss.
- `check` or `build`. The front end reads `check_only` once, after the last unit. A gate proves that both write the same bytes
  (section 9.2).
- The output path, and the name of the edited file.

## 6. Invalidation

There is no invalidation step. A changed input gives another key, and the old entry is no longer named by anyone.

| Change | M | U | P |
|---|---|---|---|
| Body of library A | A | A | prefixes that contain A |
| Interface of A | A | A, and with a macro each unit that sees it | prefixes that contain A |
| Body of A, so that the checker knows something else about one of its functions | A | A | prefixes that contain A |
| Comment or blank line in A | A | A | prefixes that contain A, because lines move |
| The program file only | none | none | none, unless it changes a mode, a name or an answer |
| New file that is found before A | A is resolved to the new file | same | same |
| Target, `-D`, `-U`, compiler | all | all | all |
| `--check` or bounds option | none | none | all |

A new file that hides an old one needs no `N` or `C` line as in the direct run cache, because resolving is never taken from the
cache.

## 7. Files, locks and concurrent runs

- **Place.** `run_cache_root()` decides, with its checks of owner and mode (0700, no symbolic link). No root means no cache.
- **Format.** Magic `CXFE`, format number, kind, exact file size, key, SHA-256 of all other bytes, then sections with offset and length.
- **Reading.** Open once without following links; check type, owner and size limit (64 MiB); read into private memory; check
  size, key and SHA-256; check every count, offset and index against its limit; only then restore. The hash finds damage. It does not
  prove that the content is well formed, so both checks stay.
- **Restoring is all or nothing.** The state is built aside and taken over at the end. After any failure the compiler
  continues as on a miss, with nothing left behind.
- **Writing.** A file in the same directory, created with `O_EXCL`, named with pid and counter; then `rename`. Two processes that miss
  together both compile, and both write the same bytes. No process waits for another one, so there is no lock to break after a crash.
- **Windows.** `rename` onto an open file fails there; the later writer removes its own file and goes on.
- **Errors.** Disk full, read-only directory, no permission: the build goes on without an entry and without a message.
- **Size.** Own limit of 256 MiB (`CX_FE_CACHE_MAX_MB`), least recently used first, unused for 30 days goes. This runs inside
  `run_cache_collect` under the existing `.gc.lock`. Today that code leaves unknown names alone, so it needs a rule for `fe/`.
  `run_cache_collect` runs only after a `run` miss, so `check` and `build` must call it after a write too.
- **Cleaning.** `cx cache clean` removes `fe/`. An entry removed during a build is a miss; a reader already has its private copy.
- **Switch.** `CX_FE_CACHE=0` turns reading and writing off. The gates use it to get the reference.
- **Tracing.** `CX_TIMING=1` also prints one line for each kind: hits, misses, refused entries. Tests read this line.

## 8. Relation to the existing caches

| Cache | Holds | Used by | After this change |
|---|---|---|---|
| Direct run cache (`rc-*.dm`) | list of inputs of one command | `run` | unchanged, looked up first |
| Run cache (`<digest>/<name>`) | finished program | `run` | unchanged, looked up second; its key is computed from the joined text, which U makes cheaper |
| `cxtb-l2-*` | the compiler's own image | the launcher | unchanged |
| `CX_TAPE_BLOCK_CACHE` | machine code of a whole program | opt-in `run` | unchanged; P is not used on this route in v0.5.165 |
| Interface files (`$TMPDIR/ua-cxif-*`) | interface texts | the planner | unchanged; on an M hit the text comes from the record |
| **Front-end cache (`fe/`)** | M, U and P | `check`, `build`, and `run` after a miss | new |

`cx check` writes to the private cache directory and to no other place (ruling 1).
The first library module makes the directory: a program without one leaves nothing behind.
When that directory cannot be written, it checks as usual and says nothing. `README.md` and `docs/CLI-AND-PKG-SPEC.md` (both
languages) name the directory, `CX_FE_CACHE=0` and `cx cache clean`.

The earlier draft `module-cache-m1-design.md` caches machine code for each module. It would also save the time of the lowerer (242 ms here), but it needs a
separate compilation of modules. This design does not block it: the module identity and most fields of the M key can be reused.

## 9. Acceptance

One new suite, `tools/check-fe-cache.cx`, split into gate rows that stay under 90 s. Reference: the same compiler with
`CX_FE_CACHE=0`. Each run has its own empty cache directory. Counts are printed with denominators.

### 9.1 Tests come first

Each case below is written before the code. The cases that ask for a hit are red on the base, which has no cache. The cases that ask
for a miss would pass without a cache, so each of them also asks for a hit before the change it makes. A miss case that never had a
hit does not count.

### 9.2 Same bytes

| Case | Expected |
|---|---|
| Every module of `std/` and `pkgs/`, and the self build, on 6 targets: cache off, empty, full | same output bytes, same stderr, same exit code, all three |
| `cx check` fills, `cx build` reads; then the other way round | hits for M, U and P; output as with the cache off |
| The P entry written by `check` and the one written by `build` | equal, byte for byte |
| Two builds into two empty caches | same names and same bytes of all entries |
| Self build with a full cache | g2 == g3, and both equal the build with the cache off |
| Programs that start threads, call `setjmp`, load a library, map code, or use `errno` | same bytes; each has its own P entry |
| Programs that are refused: one error for each stage | same message, line and exit code with an empty and with a full cache |
| A library that gives a warning | the warning appears on every run, same text and same place in stderr; no entry for that stage |
| `cx check` of each module of `std/` and `pkgs/`, of `cxsh` and of the compiler: cache off, empty, full | the last line with the number of unproven reads is the same, byte for byte; so is all of stdout and stderr |
| The same with the option that lists the reads | same lines in the same order |
| `cx build` fills, then `cx check` | number and list as with the cache off |
| One library with 3 unproven reads, one with none, and 2 in the program | 5 in all three states; after one is removed from the library, 4 |
| A library function that always ends the program is changed so that it can return; its interface stays | the calling library is checked again; number and warnings as with the cache off |
| `cx check` with a cache directory that is missing, read-only or full | same output as with the cache off; no file written anywhere else (file list before and after, and a trace of opened files on Linux) |

The rows about unproven reads can be red only after the fifth train has landed. The exact text of the line is taken from it, not from this document.

Bytes are compared for all six targets on the Linux host. Native runs on macOS, Windows and arm64 come from CI, as for every other
gate; without them these cells are "not run", not "pass".

### 9.3 Changes that must miss

| Case | Expected |
|---|---|
| Change a constant in a library body | the program prints the new value |
| The same change, with size and mtime restored | the new value |
| Replace the library file with `mv`, and through a link | the new value |
| Change an exported signature, a type or a macro of a library | users are compiled again; a wrong call is refused with the usual message |
| Change a library that is used only through another one | the new value |
| Add a file that is found before the library | the new file is used |
| Change the lock row, `CX_PKGS` or `cxroot.tsv` | the newly resolved file is used |
| Build for target A, then for B, for all 30 ordered pairs | no P, U or M hit from A; output of B as with the cache off |
| Change `-D`, `-U`, their order, `--check`, bounds | as in the table of section 6 |
| Another compiler, and another version with the same version text | no hit |
| The program defines `close`, then no longer | right function in both |
| The program adds a function with the name of a private library function | output as with the cache off (section 5.2) |
| The same library from two working directories | right path in the message of a trap |
| Two programs that use the same libraries in another order | output as with the cache off |

### 9.4 Damaged entries

For each kind: every single byte of a small entry changed in turn; cut at every section border; one byte added; wrong format number; an entry renamed to
another key; counts, offsets and indexes out of range with a **correct** hash; an entry that is a link, a directory, or owned
by another user. Expected each time: no crash, output as with the cache off, and a good entry afterwards where the
place can be written.

### 9.5 Concurrent runs

- 16 processes start with an empty cache, 8 `check` and 8 `build`: 16 of 16 right, one entry for each key, no temporary file left.
- A writer is killed at each of 5 points: the next run is right.
- `cx cache clean` runs in a loop during 100 builds: 100 of 100 right.
- A library is changed while builds run: each output equals the old or the new program, never a mixture. The planner, the key and
  the preprocessor must therefore use one copy of the bytes, read once (S0). Today `check` has such a copy only for interfaces.
- Directory read-only, disk full (small tmpfs), no `HOME`: right output, no message.

### 9.6 Mutants

Each must be killed by a named case: leave out each key field in turn (one mutant for each row of section 5); accept a wrong SHA-256; skip
the range checks; store after a warning; skip the questions of section 5.2; drop one saved field for each table; keep half-restored
state after a failure; write directly to the final name; leave out the list of unproven reads; take an entry marked "not counted" in `check`;
leave out what the checker knows about other units.

### 9.7 Speed

Measured on one host, old and new compiler in turn, 15 pairs, after one warm run and a one-line edit of `shell.cx`.
"Start" is the commit that opens the `v0.5.165` branch, before S0 and W. The same compiler with the cache off is not the reference here:
it already has S0 and W, and the ratio would hide what they gave.

`cxsh` is measured in a copy outside `$CX_PKGS`. Beside it stand links to `std` and `pkgs` and a copy of `cxroot.tsv`; `CX_PKGS` names the library
as usual. Until `d3704049` a file in `apps/` counted as one of the library, and `cx check` was silent about `shell.cx`. In the copy every compiler
checks `shell.cx` as a file of the user, so both do the same work. (Ruling by cc on `d3704049`; the limit of 1.05 stays.)

| Measure | Limit |
|---|---|
| `cxsh` build after the edit, median of new / start, with M, U and P | <= 0.70 |
| `cxsh` check after the edit, same ratio, without P | <= 0.76; <= 0.85 if L does not ship (section 10) |
| `cxsh` build after the edit, same ratio, without P | <= 0.82 |
| Empty cache, new / start | <= 1.05 (`prd.md`) |
| Empty cache, new with the cache on / off | recorded: the cost of writing, which S0 and W could hide in the row above |
| Program without library modules | no file opened below `fe/`; time within noise |
| Warm `cx run` | unchanged: no access to `fe/` |

Ratios are used because absolute times on this shared host moved by 10% within minutes. CI checks a count that does not depend on
load: no library unit is scanned, preprocessed or parsed on a warm build. The times in ms are recorded for the release and are not a gate.

Measured with the cache on by default, against the start `2d50f552`, in three rounds one after the other. P and L are not in these numbers. The
load of the host was between 5 and 20.

| `cxsh`, ratio of the medians of 15 pairs | check | limit | build | limit |
|---|---|---|---|---|
| Full cache, after the edit, new / start | 0.811, 0.801, 0.774 | 0.85 | 0.793, 0.809, 0.798 | 0.82 |
| Empty cache, new / start | 0.950, 0.938, 0.963 | 1.05 | 0.979, 0.964, 0.990 | 1.05 |
| Cache off, new / start | 0.910, 0.901, 0.926 | - | 0.914, 0.908, 0.904 | - |
| Empty cache, new with the cache on / off | 1.043, 1.039, 1.046 | recorded | 1.057, 1.063, 1.090 | recorded |

Two rounds before these, of a compiler that differs only in when it makes the directory, gave 0.890 and 0.829 for the check with a full cache and
0.795 and 0.845 for the build, with a load of 10 to 17: one of the two is over the limit each time. The count of instructions does not move: a check
with a full cache takes 7,050,333,673 at the start and 5,505,230,670 now, a ratio of 0.781.

## 10. Order of work

| Step | Content | Condition |
|---|---|---|
| 0 | Measure the start again after the fifth train (section 3.1) | the train has landed |
| 1 | S0: each file is read and scanned once by the planner | no cache, no format |
| 2 | W, first part: the passes over the joined text share one scan | no cache, no format |
| 3 | **Stop and measure.** All stages of section 2 again, for `build` and `check`; new values for M, U and P | cc decides which of them are built, and in which order |
| 4 | Container, keys, cleaning, switch, tracing, damage and concurrency tests, with the first kind that was chosen | decision of step 3 |
| 5 | The other chosen kinds | as above |
| 6 | The table of front-end state and its gate, then P, if chosen | as above; may move to a later version |
| 7 | Speed record, documentation, default on | last |

No code of steps 4 to 6 is written before step 3 is decided. The cache is on unless `CX_FE_CACHE=0`. Every step keeps the output
bytes of all six targets.

**One owner for S0 and the safety checker.** Both change the same places of the compiler, so one seat owns both. The order of landing is the list below.

**Ruling by cc, 2026-12-31, after S0 was measured.** The planner and the checker do not get a shared word list in v0.5.165. In `cx check` of `cxsh`
the cutting by the planner is about 2.0 % and by the checker 3.8 %, and the two read different texts (before and after macros),
so a shared list saves at most about 2 %, before the cost of making it. The order is now:

1. S0, as it is (71bd4007), and the declarations that `#if` skips in a module file.
2. W, first part: the passes over the joined text share one scan.
3. The hot places of the checker, one commit each, with the same bytes and the same messages: first `s3_is` (10.9 %; a trial saved 2.6 %).
4. The stop of step 3 in the table above. The new measurement also names the part of `s3_init` (22.3 %): the confirm step of
   `plans/p7-safety-design.md` makes its facts only for functions that are called from the marked one, and `cx check` may gain from the same change.

That several places know how to cut words stays a fault of the structure, not of the
speed: v0.5.165 adds a test that they agree, v0.5.166 brings them to one cutter.

**Ruling by cc, 2026-12-31, at the stop of step 3** (measured at 55e9600c, `cxsh`, smallest of 15 runs, x86_64 Linux on a shared host).

- W is accepted as it was built. The passes were not joined into one: together they are about 9.5 % of a check, of which about 5 % is
  the cutting that joining could save, and two of them move the text. Each pass does less needless work instead. With `s3_is`:
  check 938 -> 855 ms, build 908 -> 846 ms.
- The order is M, then U, then the results of the checker for library modules (L), each as a step of its own with its own measurement.
  The upper limits for an edited program: M about 95 to 100 ms (check and build), U about 52 ms (both), L about 82 ms (check only).
- L is stored only if its answer depends on nothing but the module, what the module uses, the target, the options and the compiler.
  A test proves that: the same module in two different programs gives the same entry and the same messages. If it fails, L is left out.
- P (about 138 ms, the highest risk) is not in v0.5.165. It is decided again when M, U and L have landed and are measured.
- `s3_init` is an item of its own, without a cache: 167 ms of a check, 125 of them in the program's own file, where no library cache helps.
  Same messages, same exit codes, same bytes.
- Limits without P, median of new / start as in section 9.7: build <= 0.82; check <= 0.76, or <= 0.85 without L. What `s3_init` saves
  is recorded apart and does not count for these limits.

P has the highest risk. The version can ship without it (ruling 3); by the estimates of section 3 this gives about 725 ms. The notes then give the
measured number and do not mention 630 ms.

## 11. Rulings by cc on revision 1

1. `cx check` may write to the private cache directory, and only there. If it cannot write, it checks as usual without a message. The
   CLI documentation says so.
2. The speed limit is the ratio of 0.70 on the same host. Times in ms are recorded and are not a gate.
3. The version may ship without P. The notes give measured numbers and do not mention 630 ms.
4. Application modules such as `cxsh.shell` are not libraries.
5. S0 and W come first; then measure; then decide on M, U and P. One seat owns S0 and the reuse of the word cutter by the safety checker.
6. A hit gives the same count of unproven reads and the same warnings as a run without the cache. `cx check` is measured again after the fifth train.

One point follows from rulings 2 and 3 and is still open: 0.70 needs P by the estimates (without P about 0.80). This revision applies 0.70 to the version
with P, and leaves the limit for a version without P to step 3.

## 12. Known limits and open measurements

- The savings are estimates from stage times; no prototype was built.
- The cost of the default safety check is not measured, because the fifth train has not landed (section 3.1).
- Not measured: the number of visibility questions, the size of a P entry on disk (the estimate uses 2.0 MB of Tape text plus tables), how often two different
  programs share a prefix, and any host other than x86_64 Linux.
- An edit in a library near the start of the order loses P for almost everything. That edit stays close to today's time for the front end, but
  keeps M and U for the other modules.
- An edit in less than 100 ms needs reuse of single functions and is outside this version.
