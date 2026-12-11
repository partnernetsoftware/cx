# P3 design: workspaces with `cx.toml` + `cx.lock`

North Star dimensions: D9/D10/D11 (reproducibility, developer experience, agent friendliness).

Status: design by cc, 2026-12-11. Commit as `plans/p3-workspace-design.md` with the first P3 slice.
Inputs: `docs/BLUEPRINT.md` (zero-symlink workspaces, single-file scripts), P2 CLI design,
`p3-cx-toml-readiness.md` (only `src/cxmod.c`, `tools/cx-pkgs-lock.cx` and two CI pin steps read the
current TSV files; `cli/` has no coupling).

## 1. Problem

Today a project that uses a library writes `cxroot.tsv` by hand (P rows into `$CX_PKGS`, R rows to
repo-local dirs), keeps a cx-pkgs checkout at the right commit, and sometimes symlinks. Nothing
records which library commit a project was built with, and a single `.cx` script outside a repo can
only use what happens to be on disk.

## 2. Goals and non-goals

Goals:
- A project declares what it uses in `cx.toml`; `cx.lock` records exactly what was resolved; builds are
  reproducible from those two files plus the cx.com version.
- No symlinks, no hand-written `cxroot.tsv`.
- Builds never touch the network. Fetching is one explicit command.
- Single-file scripts work outside any project with `std.*` and cached cx-pkgs modules.

Non-goals for P3: semver ranges, a package registry server, publishing, per-project std overrides,
precompiled `.tlib` caches (later), replacing `cxpack.tsv` (library-author side, unchanged).

## 3. Model

- `std.*` is bundled in `cx.com` at cx.com's own pinned cx-pkgs commit. Projects cannot change it.
- Every other library module comes from cx-pkgs at one commit per project (the "registry commit").
  P3 resolves by commit, not by version number. A version string in `cx.toml` is accepted only as a
  label and must be `"*"` or match the `version` column of cx-pkgs `index.tsv` at the locked commit;
  otherwise refuse.
- Fetched trees live in `~/.cache/cx/pkgs/<commit>/` (read-only after fetch, verified by tree hash).
- Local modules of the project are declared in `[paths]` (replaces R rows).

## 4. File formats

`cx.toml` (subset of TOML, parsed by cx-pkgs `pkgs/toml`; unknown keys refuse):

```toml
[package]
name = "bbt-zgrid"
version = "0.1.0"
min_cx = "0.5.104"

[registry]
repo = "https://github.com/partnernetsoftware/cx-pkgs"   # default; may be omitted
commit = "2a4e571fc09d1922059bb09df72187bc3752f87f"      # optional; cx pkg update fills it

[dependencies]
"http.httpc" = "*"
"tsvx.read" = "*"

[paths]
lib = "src/lib"          # module prefix "lib" -> ./src/lib
```

`cx.lock` (generated, TSV, one header line, sorted, LF):

```
CXLOCK1
registry	https://github.com/partnernetsoftware/cx-pkgs	2a4e571fc09d1922059bb09df72187bc3752f87f	<tree-sha256>
module	http.httpc	pkgs/http/httpc	<file-sha256>
module	http.url	pkgs/http/url	<file-sha256>      # transitive, from #pragma cx use
...
```

The lock lists every module in the closure (direct and transitive), its path in cx-pkgs and the hash
of its source bytes.

## 5. Resolution

1. Find the nearest ancestor directory with `cx.toml`; that is the project root. None -> script mode.
2. Project mode: `cx.lock` must exist and match `cx.toml` (same registry, deps subset of lock closure);
   else refuse with the exact command to run (`cx pkg lock`).
3. Module lookup order: `std.*` (bundled) -> `[paths]` prefixes -> lock entries (from the cache dir
   for the locked commit). Anything else: refuse naming the module and the file that asked for it.
4. Script mode: `std.*` plus modules in `~/.cache/cx/pkgs/<cx.com pinned commit>/`; missing module
   refuses with `cx pkg fetch --default`.
5. Compatibility: when no `cx.toml` exists but `cxroot.tsv` does, the old resolver runs unchanged and
   prints one deprecation line to stderr. Both present: `cx.toml` wins, `cxroot.tsv` ignored with a
   warning. `cxroot.tsv` support is removed no earlier than v0.6.

Internally the resolver turns `cx.toml` + `cx.lock` into the same in-memory root table that
`cxroot.tsv` produces today, so `src/cxmod.c` gains one front end and keeps one resolver.

## 6. Commands (enables `cx pkg`, which P2 left refusing)

| Command | Network | Effect |
|---|---|---|
| `cx init [NAME]` | no | writes `cx.toml` with `[package]`; refuses if one exists |
| `cx pkg add MODULE...` | no | adds to `[dependencies]`; does not lock |
| `cx pkg lock` | no | resolves the closure from the cache (or a local cx-pkgs checkout given by `$CX_PKGS` at the registry commit) and writes `cx.lock`; refuses if the commit is not in cache |
| `cx pkg fetch [--default]` | yes | fetches the registry commit (or cx.com's pin) into the cache, verifies tree hash; the only networked command |
| `cx pkg update` | yes | moves `[registry] commit` to cx-pkgs main HEAD, fetches, relocks |
| `cx pkg check` | no | verifies `cx.lock` matches `cx.toml` and cache bytes; exit 0/1 |

`cx build`, `cx run`, `cx check`, `cx test` use the resolver in section 5 and never fetch.

## 7. Contracts (each needs a red-first fixture under `tests/cli/p3/`)

- D1 No network in build/run/check/test: run them with no network namespace access; they must
  succeed when the cache is complete and refuse (exit 2, exact message) when it is not.
- D2 Determinism: same `cx.toml`, `cx.lock`, cx.com version -> byte-identical output binary.
- D3 Lock integrity: flipping one byte of a cached module makes every build refuse naming the file.
- D4 Lock freshness: adding a dependency to `cx.toml` without relocking refuses with `cx pkg lock`.
- D5 Closure completeness: a dependency whose module uses another module appears transitively in
  the lock; removing that line refuses.
- D6 Precedence: `cx.toml` over `cxroot.tsv`; `cxroot.tsv`-only projects build byte-identically to
  v0.5.103.
- D7 Script mode: a lone `.cx` using `std.*` runs with an empty cache; one using `http.httpc` refuses
  with `cx pkg fetch --default`, then succeeds after it.
- D8 No symlinks are read or created by the resolver (fixture with a symlinked module dir refuses).
- D9 Unknown keys or malformed TOML refuse with file:line.
- D10 `std.*` cannot be shadowed by `[paths]` or dependencies (refuse).

## 8. Slices

| Slice | Content | Version |
|---|---|---|
| S1 | `cx.toml` + `cx.lock` parsing and in-memory root table; D6, D9, D10 | v0.5.104 |
| S2 | resolver in project mode from cache; `cx pkg lock`, `cx pkg check`; D1-D5, D8 | v0.5.104 |
| S3 | `cx init`, `cx pkg add`, `cx pkg fetch`, `cx pkg update` | v0.5.105 |
| S4 | script mode; D7 | v0.5.105 |
| S5 | migrate cx's own tools and agy2 `bbt-zgrid` from `cxroot.tsv` to `cx.toml` (agy2 only after one release with S1-S4 green and byte-identical builds proven, D2/D6) | v0.5.106 |

## 9. Risks

- `pkgs/toml` maturity: if it lacks something, fix it in cx-pkgs first (AGENTS.md section 2).
- cx-pkgs has no `index.tsv` version column for every module: until it does, only `"*"` is accepted.
- agy2 is in production: its migration is last and must prove byte-identical binaries before switching.
- Cache corruption or partial fetch: fetch writes to a temp dir and renames atomically; D3 covers reads.
