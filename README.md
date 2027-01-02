English | [Chinese](README_zh.md)

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
-->

<a id="what"></a>
# cx

**`cx` is a single-file C99 compiler that runs your program by default.** One portable `cx.com`
compiles C99 and the `.cx` dialect in memory and runs it, or writes native ELF, Mach-O and PE
executables for six targets (Linux, macOS, Windows x x86_64, arm64). It carries its own startup
code and standard library, needs no external toolchain, and builds itself.

Source version: [`VERSION`](VERSION). Changes and known issues for each release are in
[`release/`](release/); downloads are on [GitHub Releases](https://github.com/partnernetsoftware/cx/releases).
Before relying on a release, read its **Known issues** section. When a wrong-value bug is found
later, it is added there with the measured versions and targets.

<a id="start"></a>
## Install and use

```sh
curl -fsSL https://github.com/partnernetsoftware/cx/releases/latest/download/cx.com -o cx.com
sh cx.com --install          # verifies SHA256, installs to ~/.local/share/cx-lgc/v<VER>/, links ~/.local/bin/cx
```

> Agents: start at https://github.com/partnernetsoftware/cx-pkgs/blob/main/docs/AGENT-GUIDE.md

Without a command word, `cx` takes the usual C compiler options; the one difference is that the
default action is compile-and-run:

```sh
cx hello.cx arg1 arg2        # .cx script mode: args after hello.cx go to program (except immediate -o/-E; use -b/-o before .cx or cx build for multi-file)
cx hello.c arg1 arg2         # .c mode: non-source args go to program
cx a.c b.c arg1              # .c multi-file mode: compile a.c + b.c, pass arg1
cx a.c -- b.c                # explicit -- when a program argument ends in .c/.cx/.o
cx -DDEBUG=1 -I include app.c -- --verbose
cx -o hello hello.c          # write an executable for this host (or: cx hello.cx -o hello)
cx -b win/arm64 -o hello.exe hello.c   # cross-compile (multi-file .cx/-b also accepts trailing -o)
cx -E file.c                 # preprocess only
```

Every target is compiled by one backend, Tape. `--via-tape`, which older versions accept, is refused: leave it out.

Meaning-changing options (`-D -U -I -E -o`, and `-x c`) behave as in gcc; options cx does not implement are
refused with exit code 2, never ignored. `-O0 -O1 -O2 -O3 -Os -Og`, `-g`, warning options `-W...`,
`-pedantic` and `-pipe` are accepted and have no effect; `-Ofast`, `-Wl,...` and others are refused.
`-std=c99`, `-std=c11`, `-std=c17` and their `gnu99`, `gnu11`, `gnu17` spellings select the same language.
`__STDC_VERSION__` remains `199901L`; unsupported constructs still fail at their use.
`-lm`, `-lc`, `-lpthread`, `-ldl`, `-pthread` and `-fno-strict-aliasing` need no change to code generation.
These flags do not add headers such as `pthread.h` or enable external linking. `-L DIR` and `-LDIR`
consume a directory without searching it. Other `-l` names are refused.

`cx -dumpmachine` prints the target triple; `-b TARGET` selects a cross target.
`-fPIC`, `-fomit-frame-pointer` and `-funroll-loops` are accepted for executable builds
without changing code generation. They do not enable shared libraries or object output.
Pass the C files together in one command. The planner grows its unit tables as needed.
Use a C module for an external library's sources, or `--emit-tape` to inspect generated Tape instead of `-S`.

Use `-` once in place of a C source to read standard input. `-MD` and `-MMD` write a make rule
for the output and the source files and headers actually read. Built-in system headers have no
file on disk, so both forms list the same files. With `-o bin/tool` the default file is
`bin/tool.d`; without `-o`, `main.c` gives `main.d` and target `main.o`. Use `-MF FILE` to
choose the file (`-` for stdout), `-MT TARGET` for one or more literal make targets, and `-MP`
to add an empty rule for each header. For example: `cx -MMD -MP -Iinclude main.c -o bin/tool`.

Subcommands are also available: `cx run`, `cx build`, `cx check`, `cx test`, `cx fmt`, `cx pkg`, `cx cache clean`.
`cx --help` lists everything.

The run cache (`~/.cache/cx/runcache`, `%LOCALAPPDATA%\cx\runcache`, or `CX_RUN_CACHE_DIR`) is trimmed at most once
every 15 minutes, after a compile: programs unused for 30 days go, then the least recently used ones until the rest is
not more than `CX_RUN_CACHE_MAX_MB` (default 1024) and `CX_RUN_CACHE_MAX_ENTRIES` programs (default 4096).
`CX_RUN_CACHE_GC_INTERVAL` sets the interval in seconds. Running programs and those used in the last 20 minutes stay.
`cx cache clean` empties it at once, except for running programs.

The front-end cache (`fe/` in the same directory) keeps what the compiler reads from library modules (`std/` and `pkgs/`), so that
`cx check` and builds need not read them again. A changed file is read again; the output is the same with and without the cache. It holds
at most `CX_FE_CACHE_MAX_MB` (default 256), entries unused for 30 days go, and `cx cache clean` empties it too. `CX_FE_CACHE=0` turns it off.

Windows: every executable cx writes, and `cx.com` itself, declares the UTF-8 active code page in
its manifest, so `argv` and the narrow C library functions use UTF-8. That needs Windows 10 1903
or Windows Server 2022 or later; on older Windows an argument character outside the system ANSI
code page arrives as `?`. Console output encoding is not changed.

<a id="arms"></a>
## Two arms, one library

| Product | What | Install path |
|---|---|---|
| `cx.com` (logic arm, to be renamed `cx-lgc.com`) | hand-written compiler in [`src/`](src/); the default | `~/.local/share/cx-lgc/<tag>/` |
| `cx-nn.com` (nn arm, experimental) | compiler generated from fact tables | `~/.local/share/cx-nn/<tag>/` |

Both arms share the libraries and the tests; whichever is better at a task is used for it.
The libraries live in [partnernetsoftware/cx-pkgs](https://github.com/partnernetsoftware/cx-pkgs)
(`std/` and `pkgs/`), pinned to one commit by [`std.lock.tsv`](std.lock.tsv). The earlier
`unisacc` repository, where the nn arm started, is archived and read-only.

<a id="index"></a>
## Where to read next

| Document | For |
|---|---|
| [`prd.md`](prd.md) | what cx is, repository map, test suite, current status, roadmap |
| [`AGENTS.md`](AGENTS.md) | rules for anyone changing this repository (people and agents) |
| [`plans/north-star.md`](plans/north-star.md) | goals D1-D12 and how they are measured |
| [`plans/`](plans/) | one design per file (P2 CLI ... P9 libc bridge, quality, reuse, tests) |
| [`docs/CLI-AND-PKG-SPEC.md`](docs/CLI-AND-PKG-SPEC.md) | command line, `cx.toml` and `cx.lock` |
| [`docs/HOST-DRIVERS.md`](docs/HOST-DRIVERS.md) | using gcc or clang as the host compiler for `.cx` |
| [`docs/BLUEPRINT.md`](docs/BLUEPRINT.md) | product positioning |
| [`spec/`](spec/) | `.cx` language, safety model, tape format |
| [`facts/prepush-gates.tsv`](facts/prepush-gates.tsv) | every check that must pass before a push |
| [`docs/TRUSTING-TRUST.md`](docs/TRUSTING-TRUST.md) | how cx guards its self-hosting bootstrap ([中文](docs/TRUSTING-TRUST_zh.md)) |
| [`release/`](release/) | release notes and scoreboards per version |

<a id="windows-signing"></a>
## Windows signing

Dispatch `release-sign-publish.yml` on `main`. The default `mode=sign-only`
requires the version `branch` (vX.Y.Z), its full head `source_sha` and the
`candidate_run_id` of its successful APE Matrix push. Dispatch APE Matrix
with an empty `tag` on the same frozen commit and pass that distinct run ID
as `tape_freeze_run_id`. Leave the signing workflow's `tag` empty. Before
signing, the controller verifies the build, six native receipts, and both
three-round Tape freeze medians.

The `release-signing` environment admits only the `main` branch, not tags.
The agent uses `cx-release-signing` and the `minicon-public` certificate
profile without a human reviewer. After Authenticode, Defender and six native
checks pass for the same signed bytes, download `cx.com` from
`reviewed-rc-<source_sha>-<attempt>` for offline review. No release is created.

To publish, dispatch `mode=publish` on the same `main` SHA with the same
inputs plus the protected annotated `tag` (same name as the branch, peeling
to `source_sha`), `rc_run_id` and the reviewed file's `approved_sha256`.
Keep the original artifacts available. The controller runs the release gate,
checks the signed bytes and receipts, and verifies the draft assets before
publication. It never re-signs or overwrites a public release. Qualification
alone does not publish; `release_eligible` is not a publication switch.

<a id="license"></a>
## License

Dual-licensed under [MIT](LICENSE-MIT) or [Apache-2.0](LICENSE-APACHE), at your option.
