# `cx` CLI & Package Management Specification (`v0.2.0` Target)

Status: current

[中文版 (Chinese)](CLI-AND-PKG-SPEC_zh.md) | [Blueprint](BLUEPRINT.md)

> **Purpose:** Defines the user-facing CLI subcommands, single-file script execution rules, and `cx.toml` / `cx.lock` package resolution workflow for `cx.com v0.2.0`, bridging `partnernetsoftware/cx` with `partnernetsoftware/cx-pkgs` (`std/` + `pkgs/`).

---

## 1. Design Goals

1. **Eliminate the `--` Argument Trap:** In `unisacc v0.1.x`, running `sh ./unisacc.com tool.cx -o out.txt` silently treats `-o` as the compiler output flag and invalidates the 7 ms `run-cache` whenever script arguments change without `--`. In `cx v0.2.0`, explicit subcommands separate compiler flags from program `argv` unambiguously.
2. **Eliminate Manual Symlinks & `cxroot.tsv` Boilerplate:** Users should never have to run `ln -sfn ~/repos/unisacc r` or hand-edit `CXROOT1` tab-separated files just to import `http.httpc` or `sqlite.db`. `cx` manages `~/.cache/cx/pkgs` automatically and synthesizes internal root tables behind the scenes.
3. **Preserve Air-Gapped / High-Assurance Mode:** Internal compiler bootstrap and regulated FinTech builds retain `--offline` / `--vendor` deterministic verification using the exact same dual-hash proof model established in `ext-package-pin.cx`.
4. ** Expose Only Three Layers Publicly:** Hide internal R&D coordinates (`L0–L4`, `cx-L0..L3`, `T1–T5`, `K/S/X/A`, `lane A/B/C`) and present a clean three-tier mental model: **`std` (built-in) → `pkgs` (curated extensions) → `app` (user code)**.

---

## 2. Unified CLI Subcommands (`cx`)

```text
cx <subcommand> [options] [target] [args...]
```

| Subcommand | Invocation | Behavior |
|---|---|---|
| **`cx run`** | `cx run [run-flags] <file> [file...] [--] [script-args...]` | Compiles and runs the source files. After the first file, consecutive `.c`, `.cx`, and `.o` paths are inputs. `--` ends the input list without changing `argv[0]` or appearing in the program's arguments. Otherwise the first non-input token starts the arguments to `main`; only compiler inputs affect the cache key. Legacy `cx -run` without `--` also starts the program arguments at the first nonexistent source-shaped path. On POSIX, if `CX_RUN_CACHE_DIR` names a directory that fails the owner and mode `0700` check, cx reports why on stderr and runs without using that cache. |
| **`cx build`** | `cx build <file.cx> -o <bin> [--target <os/arch>]` | Emits a standalone, zero-dependency native executable (ELF, Mach-O, or PE) for any of `{lnx, osx, win} × {x86_64, arm64}`. |
| Module link restriction | All targets | Until modules have separate private namespaces, `CXM-static-collision` names both source locations of a same-named file-scope `static` definition. Two functions are allowed with a warning and may bind incorrectly; collisions involving an object are rejected. The module scan checks source declarations before conditional preprocessing. |
| Reserved `__cx_` prefix | All targets | Identifiers starting with `__cx_` belong to the compiler runtime. Any such identifier spelled in a source file or a header read from disk (a declaration, a use, `#define`, `#ifdef`, `#if`) is refused with `CXM-reserved-prefix <name> at <file>:<line>`; text the compiler supplies (prelude, its headers, the embedded runtime, macro expansions of them) is never checked, and names merely containing `__cx_` (`__UN__cx_slurp`) are not reserved. `--cx-internal` lifts the check for one compile (tests of runtime internals) and says so on stderr; it is not passed to child processes, and neither a comment nor an environment variable grants it. |
| Library function defined by the program | Six targets | A function the program defines under a library name (`strlen`, `sin`, `read`, ...) is the one every call and address in the program reaches, whether the definition comes before or after the use and in whichever unit; the backend's own version is not linked. A definition with external linkage prints `warning: program defines reserved library function <name>`; a `static` one serves its own unit without a warning, and sources under `CX_PKGS` are not warned about. A unit that imports the name with `#pragma cx import` keeps the import. Compiler messages show such a function as `__cx_own_NAME`. |
| **`cx check`** | `cx check FILE...` | The linter of cx. Preprocesses, parses and type-checks the files and every module they use, and reports module, visibility and safety errors, without writing an executable. The only place it writes to is the front-end cache, `fe/` in the directory of the run cache (`CX_FE_CACHE=0` turns it off, `cx cache clean` empties it); when it cannot write there, it checks as usual. Several files are checked as one program; a directory is not accepted. Exit 0 when the files are accepted. Like a build, it refuses a handwritten declaration in a `.cx` file if another module of the program defines that function and the file has no `#pragma cx use` of its own for that module, even when the module is a dependency of another module (`CXM-declared-by-hand`, with file and line). For functions not defined in a module the diagnostic is still a warning and does not change the exit status. |
| **`cx test`** | `cx test [PATH]` | Discovers and runs `*_test.cx` and `*_test.c` test files with bounded per-test timeouts (default 88 s) and structured pass/fail receipts. |
| **`cx pkg`** | `cx pkg <init\|add\|remove\|lock\|verify\|vendor>` | Declarative package and lockfile management backed by `partnernetsoftware/cx-pkgs` (and optional private L2 registries). |
| **`cx self-update`** | `cx self-update [--version vX.Y.Z]` | Downloads `cx.com` + `SHA256SUMS.txt` from `partnernetsoftware/cx`, verifies cryptographic integrity, and atomically updates the local binary. |

### Lint: one job, two parts

Lint in cx has one meaning: what a source file must satisfy before it is committed. It has two parts.

| Name | Part | Where it runs |
|---|---|---|
| `cx check` | The language: the compiler's own check of a file and its modules | Anywhere, for every user of cx |
| `cx-lint` | The rules of a repository that the compiler does not know, such as no raw system calls outside L0 | A gate of the repository, or its commit hook |

A rule that holds for every cx program belongs in `cx check`. A repository's `cx-lint` keeps only its own rules.
The prefix `cx-check:` in the output of a program built with `--check` is a run-time error report, not lint.

### Build timing

Set `CX_TIMING=1` to report successful executable builds on stderr. Five
`CX_TIMING` lines report `preprocess`, `parse`, `lower`, `link`, and `total` in
integer microseconds (`elapsed_us`). Preprocessing includes module planning;
the total covers planning through executable output. Timing does not affect stdout or the
executable, and is silent when disabled. Two more lines, `fe-cache kind=M` and `kind=U`, count what came from
the front-end cache; `cx check` prints these two alone. Timing does not cover `cx run`, `cx check`,
or preprocessing-only requests.

### Backward Compatibility Mode

The internal diagnostic `CX_CLI_INVENTORY=1` lists parser entries on stderr when general help is requested; it is not a command-line option and does not change help on stdout.

When invoked with legacy flags (`cx -c`, `cx -S`, `cx -cx-plan`, or `sh ./cx.com file.cx -- args`), `cx.com` preserves `unisacc` driver behavior for one transition cycle (`v0.2.x`) so existing fleet scripts continue working unmodified.

---

### Inspecting Tape

`cx --emit-tape [-b TARGET] FILE... [-o OUT]` prints the target's canonical
Tape text before lowering. The default output is stdout (`-o -`). A module
need not define `main`. `cx --emit-tape=NAME FILE...` selects a single source
definition, including its entry and internal labels. This excerpt is not a
standalone program. Missing or ambiguous names fail without replacing OUT.
Use the whole output for replay with the matching target lowerer.

## 3. Declarative Workspaces: `cx.toml` & `cx.lock`

### 3.1 `cx.toml` (Human-Authored Manifest)

```toml
[package]
name = "market-feed-auditor"
version = "0.1.0"
min_cx = "0.2.0"

[registries]
default = "https://github.com/partnernetsoftware/cx-pkgs"
# Optional private L2 registry for proprietary FinTech / fleet modules:
# pn = "https://github.com/partnernetsoftware/pn-cx-pkgs"

[dependencies]
"http.httpc" = "0.1.0"
"net.ws" = "0.1.0"
"tsvx.table" = "0.1.0"
"sqlite.db" = "0.1.0"
```

### 3.2 `cx.lock` (Deterministic Content-Addressed Lockfile)

Generated by `cx pkg add` / `cx pkg lock` directly from `cx-pkgs/index.tsv`. Uses strict sorted TSV (matching `cx`'s zero-bloat parser conventions) so both `cx` and offline audit tools can verify it in microseconds:

```tsv
CXLOCK1
pkg	ver	registry	commit	path	sha256	deps
crypto.aes	0.1.0	default	a854215000000000000000000000000000000000	pkgs/crypto/aes.cx	ecd789c8112156d8178f929539ce09452e29ac35bb7526f1c9c11013497354ce	-
http.httpc	0.1.0	default	a854215000000000000000000000000000000000	pkgs/http/httpc.cx	24580fde4095cf71cb0a4be2ef5f3b0784ab1d1d853c0fa9423fd16932b56b45	http.httperr,http.httpurl,http.x509chain,http.tlsconn
```

### 3.3 Resolution & `.tlib` Precompiled Cache Flow

1. **Built-in `std.*`:** Resolved directly from `cx.com`'s embedded `std` payload (pinned to `std.lock.tsv`). Zero network or disk setup needed.
2. **Workspace `pkgs` (`cx.toml` present):** `cx` verifies cached sources under `~/.cache/cx/pkgs/<sha256>/` against `cx.lock`, auto-synthesizes the in-memory `CXROOT1` mapping table, and links precompiled `.tlib` archives (`~/.cache/cx/tlib/<cx_sha>-<target>-<pkg_sha>.tlib`) when available.
3. **Standalone Single-File Scripts (No `cx.toml`):** A standalone `.cx` script anywhere on disk can import any `std.*` module immediately, or declare inline dependencies at the top of the file (`// cx:dep http.httpc@0.1.0`) resolved against `~/.cache/cx/pkgs`.
4. **Air-Gapped Vendor Mode (`cx pkg vendor`):** Materializes locked dependencies into `./vendor/` with dual-hash verification (`cx pkg verify --offline`), satisfying strict FinTech and compiler-chain isolation rules.
