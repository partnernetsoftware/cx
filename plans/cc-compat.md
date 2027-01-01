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
- `-shared` has no version. It needs position-independent code and a table of exported names on three systems; it is taken up with the first program of the table below that needs it.

## Done when

| What | Measure |
|---|---|
| Real programs | Five C projects by other people, chosen before the work starts, each with its own `Makefile` and its own tests. The table says for each whether `make CC=cx` and its tests pass. Part 1 states the number before and after; part 2 is done at five of five |
| No silent change | Every option of this page is a case of one check: accepted and run, or refused with its text |
| Results | A program built with `-c` and then joined has the same output as the one built in one command, on all six targets |
| `make` | After a header changes, exactly the files that read it are built again |
