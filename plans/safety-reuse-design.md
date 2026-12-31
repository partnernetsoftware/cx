# v0.5.165: warnings about proved faults in ordinary builds

Status: revision 5. It has the rulings of cc on revisions 1 to 4 (section 9). No source is changed and nothing was compiled or run for this page.
Base: `3cdf62ea` (branch `v0.5.163`) with the default check of `cx check` on top (`223057db`). Line numbers are those of `223057db`; those of section 9.1 are of `63d0a298` (fifth train).
Belongs to: `plans/scope/v0.5.165.md`, items 1 and 2, and `plans/fe-cache-design.md` revision 2 (called "the S0 design" below).

## 1. Decision summary

- Goal: an ordinary build of a `.cx` file warns about what is proved wrong, and costs at most 1% more instructions.
- **Reusing the words and the names is not enough.** The whole check cost +60.0% on the self-compile. If the words and the names were free,
  about +50% would be left, because the walk over the paths is the expensive part (section 2).
- So the work is split in two:
  1. **Sieve.** The front end, which reads every statement once anyway, keeps a few bits for each local. It prints nothing. It only says
     "something in this function may be wrong".
  2. **Confirm.** Only then the checker of `cx check` runs, on that function. Only the checker prints.
- Therefore every warning of a build is also a warning of `cx check`, with the same words and the same line. The sieve can waste time,
  it cannot give a false warning.
- **The planner and the checker get no shared word list in v0.5.165** (ruling 6). `cx check` gets faster by S0, by one scan of the joined text, and by repairs of single hot places.
- That work and the sieve do not depend on each other. It makes `cx check` and the confirm step cheaper; the sieve makes ordinary builds possible.
- The 1% is a goal, not a measured result. Step 1 of section 8 builds the sieve alone and measures it. Over 1%, parts of the check are left out; still over
  1%, the work stops, is reported, and builds stay silent.

## 2. What the check costs today

On 2026-12-31 one development build ran the check in ordinary compiles, too. It compiled all compiler sources
(`src/selfhost-sources.txt`, `-O2 -b lnx/x86_64`). Instructions, callgrind of valgrind 3.18.1, one host. Four more builds had parts of the
check switched off. The parts are differences between these runs.

| Part | Instructions (M) | Of the compile without check | Can sharing remove it? |
|---|---:|---:|---|
| Compile without any check | 13279.7 | 100% | |
| Release check (`cxf_unit`): own words and walk | 875.5 | 6.59% | the words only; its split was not measured |
| Cut the text into words (`s3_tokenize`) | 538.6 | 4.06% | yes |
| Names and types (`s3_scan`) | 824.4 | 6.21% | in part (section 5.3) |
| Paths (`s3_init`, the `i3_*` functions) | 5724.0 | 43.10% | no |
| All parts | 7962.6 | 59.96% | |

These numbers are from a build before the final one of `223057db`. They show the proportions; they are not the reference for acceptance.

The reference for acceptance today: 13391.6 M for x86_64 and 12229.6 M for arm64 (`4f34730f` and `223057db`, equal within 0.00002%).
**1% is 133.9 M and 122.3 M.** Cutting the words alone already costs four times that. The third column says what sharing could save at most; ruling 6 leaves it out of v0.5.165.

Why the walk is dear: it keeps six 64-bit words for each variable, copies all of them at every branch, walks each function at least twice, and
walks loops until nothing changes. It also works for functions where every local has a first value.

## 3. The two stages

```
planner -> preprocess and join -> later edits of the text -> front end + SIEVE -> lower, link
                                                                   |
                                          no candidate: nothing more happens
                                          candidate: CONFIRM (s3 / cxf on that function) -> warnings
```

### 3.1 Which files

| File | Sieve | Confirm |
|---|---|---|
| `.cx` file of the user, no pragma | on | on a candidate |
| `.cx` file with `#pragma cx safe` | off | not needed: the full check runs as today and refuses |
| `.cx` module of the library, as `cx_from_library` says | off | never |
| `.c` file | off | never |
| Runtime text that the compiler adds (`symbols.in_runtime`) | off | never |

The choice is made once, where a function body begins, from `f->unit`. When it is off, each hook costs one test of a variable.

`cx check` does not use the sieve. It runs the full check as in v0.5.163, because it must also count what is not proved.

### 3.2 What a build prints

- `warning: CXM-E293 read of local ... without definite initialization`
- `warning: CXM-E292 dereference of a null pointer`
- `warning: use after free of ...` and `warning: double free of ...`

Not printed: the number of places that are not proved, the notes of `--unproven`, and the warning that a function returns an owned block
(ruling 2). The exit code and the bytes of the program do not change.

## 4. The sieve

### 4.1 State

The rules are those of `i3_never` and `i3_proved` in the checker (`src/cx_main.cx`, comment above `i3_never`), with one bit for a cell in place of
a mask for a variable.

```c
/* What the paths to this place did to the watched cells of the function. */
struct FeFacts {
    uint64_t never;  /* no path has written the cell */
    uint64_t proved; /* a path with no other choice on it than whether a write runs brings the cell here unwritten */
    uint64_t null;   /* a pointer that every path has set to null */
    uint64_t gone;   /* released on every path */
    uint64_t gone_proved; /* as PROVED, for a release */
    int live;
};
struct FeSieve {
    struct FeFacts now;
    int on, cells;
    int suspect;              /* this function is a candidate; which event said so first, for the counts of step 1 */
    int cell;                 /* of the place read last, else -1; next to g_fe_obj */
};
struct FeCandidate { const char *fn; int unit; }; /* the name of the function in the joined text */
```

- A **cell** is a local scalar or pointer, or one direct member of a local record. An array is one cell. Parameters get cells for `gone` and `null` only.
- `struct FeLocal` gets one member, `cell`: the first cell of the local, or -1. `fe_restore_scope` gives the cells back with the locals.
- A function with more than 64 cells is a candidate without further work. How many there are is measured in step 1.
- The state is 48 bytes, copied by value at a branch, like `g_fe_freed` today. No memory is allocated.

The existing marks of `g_fe_freed` stay as they are: they refuse a program, the sieve does not.

### 4.2 Rules

"Superset" is the one property that must hold: **where the checker would warn, the sieve has a candidate.** When a case is unclear, the sieve
keeps the bit.

| Event | Effect | Place in `src/cx_tape_front.cx` |
|---|---|---|
| Local declared without a first value | set `never` and `proved` of its cells | `fe_add_loc` in the declaration, line 16462 |
| Whole cell written | clear all bits of the cell | assignment, line 14269; after `fe_init_root`, line 16483 |
| `&x`, or an array used as an address | clear all bits | line 13566, next to `fe_obj_loose`; array case of `fe_load_place` |
| Value read | bit in `never` or `proved`, or in `gone` or `gone_proved`: candidate | `fe_rvalue`, line 9296 |
| Value read on the short way | the same | `fe_try_rhs_local`, line 13960: it does not pass `fe_rvalue` |
| `++`, `--`, `+=` | read, then write | `fe_incdec`; assignment with an operator |
| Member selected | `cell` becomes the cell of that member | `fe_postfix_place`, line 9793, after `fe_place` |
| Pointer followed | bit in `null`: candidate | `fe_obj_follow` |
| Null constant assigned | set `null` | assignment, after the write |
| `free(p)` or `mm_free(p)` | bit in `gone` or `gone_proved`: candidate; then set both | `fe_call`, first argument is a plain local |
| `return`, `goto`, `break`, `continue`, call of a function that surely ends the program | join into the target, then `live = 0` | `fe_stmt_body`, `fe_call` |

Joins: `never`, `null` and `gone` keep what both sides have; `proved` and `gone_proved` keep what one side has. A side that is not live counts for nothing.

Choices, as in `i3_choice`: a test keeps of `proved` only what is also in `never`, before its two sides split. Behind a loop only `never` is left
of `proved`. A call that may not return is **not** treated as a choice: the sieve does not know all bodies yet, and keeping the bit only adds a candidate.

### 4.3 Control flow

| Construct | How one pass is enough |
|---|---|
| `if`, `? :`, `&&`, `\|\|` | copy, both sides, join. The right side of `&&` may write: its state is joined with the state before it. |
| `while`, `for`, `do` | the body starts with the state in front of the loop, and the rule for ways back (section 4.4) is applied at its end. |
| `for` step | the front end reads a long step before the body. Its reads and writes are collected and used after the body. |
| `break`, `continue` | `struct FeLoop` gets a `struct FeFacts` for each of them. |
| `switch` | each label joins the state at the head. A jump over a declaration sets the bits of that local again, as `i3_enter` does. |
| Label and `goto` | each label has one state. A `goto` to a label further down joins into it. For a `goto` to a label that was already read, the rule of section 4.4 applies. A backward `goto` over a declaration, a computed `goto` or a statement expression with a jump makes the function a candidate. |

### 4.4 Ways back

One pass reads a loop or a label before it knows what comes back to it. For writes this does no harm: another round can only have written more. **For releases it does:**
the first round frees, the second one uses or frees again. The same holds for code that only a backward `goto` reaches: when the pass reads it, no path leads there yet, so nothing is noted.
Revision 1 missed both. In all three examples `cx check` of `223057db` warns (found by cc in the review; not run again for this page):

```c
for (int i = 0; i < 2; i++) free(p);              /* freed twice */
while (n--) { use(*p); free(p); }                 /* used in the second round */
goto a; b: free(p); return 0; a: free(p); goto b; /* the label is read before any path leads to it */
```

The rule. HEAD is the state where the loop or the label was read. BACK is the state that comes back: at the end of the body joined with every `continue` and after the step of a `for`,
or at the backward `goto`. Only cells that exist at HEAD count. The function becomes a candidate when BACK is live and

- a cell is in `gone` or `gone_proved` of BACK and in neither of them at HEAD, or
- HEAD was not live, and any of the five words of BACK has a bit.

```c
static int fe_sieve_back(const struct FeFacts *head, const struct FeFacts *back, uint64_t cells); /* 1: a candidate */
```

HEAD of a `while` or a `for` lies in front of the condition, because the condition is read again after each round: `while (use(p)) free(p);`. HEAD of a `do` lies in front of the body.
`struct FeLoop` and each label keep one more `struct FeFacts` for it.

The second part of the rule covers more than releases. In `int x; goto a; b: return x; a: goto b;` the read of `x` stands in code that seemed dead, and so does a null pointer that is followed there.

The rule asks for nothing about a use at the head, so it also takes loops that are right, for example a `p` that is declared outside, set at the start of each round and freed at its end. If step 1 finds many of
them, a loop can note which cells it uses or frees before it writes them, and only those count. This is written only if the numbers ask for it.

### 4.5 Where the front end reads text more than once

- `sizeof` and type-only reading (`g_fe_sizeof_depth`, `g_fe_typed_only`) and constant initializers are no use. The hooks test this as `fe_obj_value` does.
- Places that set `f->p` back and read again: a read twice gives the same candidate twice, which does no harm. A **write** in text that is given up would hide a
  fault. Before the code is written, the 237 assignments to `f->p` are looked through and each one that can give up text with an assignment restores the state.
- `fe_c_to_asm` can start again with other options. The list of candidates is emptied at its start.

## 5. Words and names

### 5.1 No shared word list in v0.5.165

Up to revision 4 this page had a new file with one word list and one table of names for the planner, the release check and S3. Ruling 6 takes it out:

- In `cx check` of `cxsh.cx` the planner spends about 2.0% on cutting words and the checker 3.8% (measured with S0).
- The two read different texts, one before macros and one after them. A shared list therefore saves about 2% at most, before the cost of making it.

So each stage keeps its own cutter: the planner and the release check in `src/cxmod.c`, S3 in `src/cx_main.cx`, the front end in `src/cx_tape_front.cx`.
That several places know how to cut words stays a fault of the structure, not of the speed. v0.5.165 adds a test that they agree (piece E); v0.5.166 brings them to one cutter.

### 5.2 What each user reads

| User | In v0.5.165 |
|---|---|
| Planner | its own words and tables; since S0 each file is read once and scanned once |
| Release check | `cxf_lex` on the source of the unit, as today |
| S3 in `cx check` | `s3_tokenize` on the joined text, as today |
| Confirm in a build | the same two, run only when there is a candidate, and only as far as section 6 says. Their cost belongs to the price of confirm |
| Sieve | none of them: it lives in the front end and uses the words, names and types that are there |

The last row is the real reuse, and it needs no table of its own. **The 1% does not depend on ruling 6**, because without a candidate no other cutter runs.

### 5.3 The names of the front end

The checker does not take over `FeSymbols`:

- The front end drops a local at the end of its block; the checker looks at all locals of a function at once, with the place of each declaration.
- In `cx check`, S3 runs in `pp_unit`, before the front end has any table.
- The most that this could save is a part of the 6.21% in section 2.

### 5.4 Pieces and order

| Piece | Content | Files | Needs |
|---|---|---|---|
| A | sieve and confirm | `src/cx_tape_front.cx`, a small driver in `src/cx_main.cx` | nothing |
| B | S0 as it was measured, and the declarations that `#if` skips in a module file | `src/cxmod.c` | nothing |
| C | W, first part: the passes over the joined text share one scan | `src/cx_main.cx` | B |
| D | hot places of the checker, one commit each: first `s3_is` (10.9% of `cx check`; a trial saved 2.6%), then the part of `s3_init` (22.3%) | `src/cx_main.cx` | C |
| E | a test that the cutters agree | a tool under `tools/` | nothing |

B, C and D land in this order and have one owner; then all stages are measured again (step 3 of the S0 design). A touches other functions and can go in front of them or beside them.

A and D meet in one place. The confirm step makes the facts about called functions on demand (section 6), and `s3_init` makes them for all functions today. `cx check` may gain from the same change.
It is written once, by whoever comes first, and the other one uses it.

Piece E sends one list of hard spellings through the planner, S3 and the front end: comments, joined lines, numbers, characters, strings, and words made of two or three signs.
It compares where each word begins and ends. The planner takes a sign such as `->` as single characters on purpose; the test lists such differences by name, and any other one fails.

A has a side effect on the S0 design: its section 3.1 expects more work in `pp_unit` for `build`; with the sieve that work does not come, so the numbers for part U stay valid for `build`.

Caches: part P stores the front end behind library modules, where the sieve is off, so P needs no new field. A program with a candidate is confirmed again in each
build, because the edited program is never in P.

## 6. The confirm step

Input: the candidates and the joined text, after `tape_compile_with_runtime` has returned 0 and before the text is freed. A program that is refused gives no such warning.

```c
int cx_confirm(char *merged, const struct FeCandidate *c, int n); /* prints; the number of warnings */
```

1. Fill the words and names of the units up to the last candidate. `s3_tokenize` and `s3_scan` already go on from one unit to the next.
2. Walk only the candidate function, with the messages on. When the walk meets a call, the facts about the called function (`value`, `reads_entry`, `partial`, `asks`, `hit`, `order`)
   are made at that moment and kept. Today `s3_init` makes them for all functions of the unit in its first pass. A chain of calls that comes back to itself uses the
   values of the first pass, as today.
3. For a candidate with `gone` or `gone_proved`, run `cxf_body` on the function in the source of its unit. This is the text before macros, as in `cx check`.
4. Print in the order of `cx check`: first the release check, then S3; inside each, by unit and place.

Two differences between the texts have to be handled. In `cx check` S3 sees a unit before `own_reserved_functions`, `isolate_c_modules` and `pp_shorten_names`; here it sees the text after them.
Messages must therefore take the name of a local from the source line, not from a changed text, and the names in `i3_ends` must be those that reach the library.

Order in stderr: warnings of a build come after those of the preprocessor and the front end.

## 7. Acceptance

### 7.1 The six known faults

They are the real faults that the check of v0.5.163 was judged by. **Only one of them is proved; the other five are not, and a build stays silent about them.**
That is the ruling for v0.5.163 (no warning without proof) and does not change here.

| File and name | `cx check` | Build, today | Build, v0.5.165 | `cx check --unproven` | With `#pragma cx safe` |
|---|---|---|---|---|---|
| `apps/ujs/product/net-gold-check.cx` `f` | warning, line 74 | silent | **warning, line 74** | line 74 | refused |
| `apps/cxemu/tests/run-desktop-a1.cx` `t`, double free | silent | silent | silent | line 358 | refused |
| `apps/cxsh/shell.cx` `par` | silent | silent | silent | lines 6297, 6298, 6299 | refused |
| `std/sys/tests/check-truncate.cx` `b` | silent | silent | silent | line 25 | refused |
| `pkgs/proxy/check-dns.cx` `done_r` | silent | silent | silent | lines 199, 213 (the fault) and more | refused |
| `tools/check-tape-struct-limits.cx` `rc` | silent | silent | silent | line 399 | refused |

Files: cx-pkgs `f43b0422`, cx `67e376d7`. The last fault is repaired since `4f34730f`, and the first may be repaired in cx-pkgs before v0.5.165. The gate therefore uses six small
copies of these shapes in `tests/`, not the live files. `shell.cx` has no `main`; its copy gets one.

### 7.2 Same warnings as `cx check`

| Check | Expected |
|---|---|
| The 35 cases and 10 module cases of `check-default-safety`, as a build | 9 warn, 26 do not; the 9 are red on the base |
| All programs of cx-pkgs, cx and moltbaby that build (2171 of 3136 files at `223057db`) | the warnings of `cx -o` and of `cx check` are equal, line by line, without those of section 3.2 that a build leaves out |
| A difference | one row in `facts/build-warn-diff.tsv` with the reason; the table starts empty if possible and only gets shorter |
| Warning in a build that `cx check` does not give | never; no row is allowed |
| Program bytes and exit code, new against base, on 6 targets | equal for all files |
| stderr of a file without a warning | equal, byte for byte |
| Files with `#pragma cx safe` | stdout, stderr, exit code and bytes as before |

A test build with the sieve open (every function is a candidate) must give the same warnings as the normal build. This finds a fault that the sieve lets through, without a second checker.

New small cases, each as a warning and as a silent partner: a read in the step of a `for`; `a && (x = 1)`; `break` out of a loop before the write; a `case` that jumps over a declaration;
`goto` forward and backward; a member of a record; `sizeof x`; an array index read on the short way (`v[i]`); a function with 65 cells; a file that starts the front end twice; a
candidate that a call of a function without return makes harmless.

One case for the run cache (ruling 4), with an empty cache directory of its own: `cx run` of a program with one proved fault, three times. **Each run warns**, with the same text, and the exit code and stdout are
the same in all three. The same with `CX_TAPE_BLOCK_CACHE=1`, and natively on macOS arm64. A silent partner: a program whose candidate is not confirmed gives no warning, and its second run uses the stored image.

New small cases for ways back (section 4.4). The first three are the examples there; `cx check` of `223057db` warns in each, and a build must, too:

| Case | Kind |
|---|---|
| `for (int i = 0; i < 2; i++) free(p);` | double free |
| A loop whose body uses `p` and then frees it | use after free |
| `goto a; b: free(p); return 0; a: free(p); goto b;` | double free |
| `while (use(p)) free(p);`; the same with `continue` in front of the end; the release in the step of a `for` | as `cx check` says |
| `int x; goto a; b: return x; a: goto b;` and the same with a null pointer | as `cx check` says |
| Silent partners: `p` set at the start of each round; `p` declared in the body; `break` behind the release | silent, as in `cx check`; the first is a candidate |

### 7.3 Mutants

Each is killed by a named case, and at least one only by the new suite: leave out the hook in `fe_try_rhs_local`; a join that keeps `never` of one side; no copy at a branch; `live` not
cleared after `return`; **no rule for ways back** (killed by the three examples); the rule without its part for a HEAD that is not live (killed by the third example); the warnings of confirm not added to `tape_warnings()` (killed by the case that runs three times); the step of a `for` used before the body; no new bits when a `case` jumps over a declaration; cells not given back at the end of a block; the sieve on for library modules; the sieve
off for user files; confirm skipped; confirm prints what is not proved; candidates kept from the first start of the front end; a cell of the wrong member.

### 7.4 Instructions

Same host, same source list, base and new compiler, one run each, `cmp` of the two outputs:

```
valgrind --tool=callgrind CX -O2 -b lnx/x86_64 -o OUT $(cat src/selfhost-sources.txt)
valgrind --tool=callgrind CX -O2 -b lnx/arm64  -o OUT $(cat src/selfhost-sources.txt)
```

| Measure | Limit |
|---|---|
| Self-compile, x86_64 and arm64, no warning in the program | <= +1.00% each |
| `cxsh.cx`, and a program with `main` only | <= +1.00% each |
| The same with the sieve switched off by hand | recorded: what the tests of "is it on" cost |
| Candidates that the checker does not confirm: functions and programs, of all functions with the sieve on and of 2171 programs, by cause (section 8) | delivered with step 1; a limit is set then |
| A program with a candidate that is confirmed | recorded: this is the price of confirm; not under the 1% |
| `cx check`, new against base, all files | <= 1.00 after each commit of pieces B, C and D. How much of the 1.24 of `223057db` against `4f34730f` comes back is measured, not promised |
| `cx check` with the pragma | not slower than the base |

The base is the commit that opens `v0.5.165`. CI measures with valgrind 3.22.0. No row of `facts/compile-ir-tape-ratchet.tsv` is raised. The programs that the compiler writes do not change, so
the rule of 0.5% for the speed of compiled programs is not touched.

The 1% is for programs without a candidate. **The self-compile is the exception:** if it has a candidate that the checker does not confirm, the cost of that confirm step counts inside its 1%.

## 8. Steps

| Step | Content | Goes on when |
|---|---|---|
| 1 | Sieve alone, with a counter in place of confirm. Measure section 7.4 and the candidates over the 2171 programs. | <= 1.00% on both targets, and no warning of `cx check` without a candidate |
| 2 | Confirm for one function, with facts about called functions on demand | same warnings as `cx check`; the self-compile is still <= 1.00% with every confirm step that it needs |
| 3 | Gates, mutants, the six shapes, documentation of the CLI in both languages and release notes, with the sentence of ruling 4; the repair of `CXM-W293` (section 9.1) | all green on 6 targets |
| 4 | Pieces B, C, D with the owner of S0; piece E beside them | same bytes and same messages for each commit; the row of `cx check` above; piece E fails when one cutter is changed |

Step 1 delivers, next to the instructions, a table of the candidates that `cx check` does not confirm: how many of the functions and of the programs, and the cause of each.
`suspect` holds the event that marked the function first. The causes:

| Cause | Example |
|---|---|
| A call that may not return, or that the checker knows not to return | `if (!f) die(); read(x);` |
| One cell for a whole array | `v[0] = 1; return v[0];` |
| Way back with a release (section 4.4) | `p` set at the start of each round and freed at its end |
| Way back to code that seemed dead | a common exit label above its `goto` |
| Backward `goto` over a declaration, computed `goto`, jump in a statement expression | |
| More than 64 cells | |
| Right side of `&&`, `\|\|` or `? :` | `if (a && (x = f())) use(x);` |
| Other | listed one by one |

If step 1 is over 1%: first leave out members of records, then `null`; each time the lost warnings are counted against `cx check`. If scalars and releases alone are over 1%, stop and report. Builds
then stay silent, and `cx check` stays the place for warnings.

## 9. Rulings by cc

1. Sieve and confirm, in place of reuse only: yes. Step 1 is the sieve alone, and its cost is measured. Over 1%, parts are left out; still over 1%, stop and report, and builds stay silent.
2. "Function returns an owned block" is not a warning of a build. It stays one of `cx check`.
3. The 1% is for programs without a candidate; the cost of confirm is recorded apart. In the self-compile the cost of a candidate that is not confirmed counts inside the 1%. Step 1 delivers the rate of such candidates and their causes.
4. A program with a warning is not stored in the run cache, so each `cx run` warns again. This is what the compiler does for `CXM-struct-pointer` (section 9.1), and no new cache file is needed. It
   replaces the ruling on revision 2, by which a hit was silent. The CLI documentation in both languages and the release notes say: a program with such a warning is compiled at each `cx run`, and warns each time.
5. One seat owns pieces B, C and D. Piece A may go to another one.
6. The planner and the checker do not share a word list in v0.5.165 (section 5.1). The order is S0, one scan of the joined text, the hot places of the checker, then measure again. A test that the cutters agree
   is part of v0.5.165; one cutter is work for v0.5.166.

### 9.1 Warnings and the run cache

`cx run` looks twice. The direct record (`rc-*.dm`) is found before the planner runs. The image is found by a key over the joined text, after the preprocessor and before the front end.

| Warning | Printed by | What it does to the cache | On the next run of an unchanged program |
|---|---|---|---|
| Old spelling of a pragma, and all other messages of the planner | `cxm_say` | `cxm_dep('X')`: no direct record | printed again; the image is used |
| Program defines a reserved library function | `own_reserved_functions` | the same | the same |
| Conversion that C99 does not have | the check of `printf` formats | the same | the same |
| `CXM-struct-pointer` | front end | `tape_warnings()`: the image is not kept | compiled and printed again |
| Read that is not proved, in a file with `#pragma cx safe` (`CXM-W293`) | `i3_read` | nothing | **silent when the direct record is hit** |
| **New: a proved fault in a build** | confirm step | as `CXM-struct-pointer` | compiled and printed again |

The new warning arises behind both lookups, as `CXM-struct-pointer` does, and takes the same way. `tape_warnings()` is asked in three places of `src/cx_main.cx`, and the confirm step has to be over before each of them:

| Line | Image |
|---:|---|
| 11721 | the usual one: `cache_exe[0] = 0`, so nothing is stored |
| 11608 | the one of `CX_TAPE_BLOCK_CACHE`: removed after it is loaded |
| 10535 | the one that is made in memory on macOS arm64: removed after it is read |

So `cx_confirm` runs right behind `tape_compile_with_runtime`, before the joined text is freed, and adds its warnings to the number that `tape_warnings()` gives. One function does both for all three places. A candidate
that is not confirmed adds nothing, and its image is stored as usual.

A direct record may be written before the front end runs and then name an image that is not there. The lookup already tests the image (`run_cache_probe`) and goes on when it is missing.

The price: a program with a proved fault is compiled at each `cx run` until the fault is repaired.

**Small repair in v0.5.165:** `CXM-W293` calls `cxm_dep('X')`, as the other warnings in front of the image lookup do. Then no direct record is written and the warning comes at each run; the image is still used.
Its case: a file with `#pragma cx safe` and one such read is run three times and warns three times; on the base the later runs are silent.

`cx build` and `cx -o` have no run cache and warn each time.

## 10. Risks and what is not known

- The cost of the sieve is not measured. The table of section 2 only shows the room: 133.9 M instructions.
- The number of candidates that are not confirmed is not known. Calls that may not return and releases in loops are the likely main sources.
- "Superset" is an argument, not a proof. The open sieve and the comparison with `cx check` in section 7.2 are what guards it.
- The checker cuts off some functions itself (inline assembly, too deep nesting). There it is silent, and so is the build.
- Revision 1 had a hole in the superset (ways back). Others of this kind are possible; the build with the open sieve over all 2171 programs is there to find them.
- Several cutters stay until v0.5.166. Until then only piece E sees it when one of them is changed alone.
- An array is one cell. A write of one element at a constant place must keep the bit, so such a function can become a candidate that is not confirmed.
- All numbers are from one shared x86_64 Linux host. arm64 machines, macOS and Windows: not measured.
