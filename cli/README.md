# `cli/` — Unified `cx` Subcommand Frontend (`v0.2.0` Slot)

Target directory for the productized `cx` command-line dispatcher:

- `cx run <file> [file...] [--] [args...]` — compile and run consecutive source files. After the first file, `.c`, `.cx`, and `.o` paths are inputs until the first program argument or `--`. Use `--` to pass a source-shaped argument to `main`. Legacy `cx -run` without `--` also starts the program arguments at the first nonexistent source-shaped path.
- `cx build <file.cx> -o <out> [--target <os/arch>]` — emit standalone zero-dependency native ELF / Mach-O / PE binaries.
- `cx test [paths...]` — discover and run `check-*.cx` offline verification suites.
- `cx pkg <init|add|lock|verify|sync>` — manage `cx.toml` & `cx.lock` against `partnernetsoftware/cx-pkgs`.
- `cx check <file.cx>` — fast module graph, interface (`CXIF`), and safety contract check without code emission.
- `cx self-update` — verified binary upgrade from official GitHub Releases.

See [../docs/CLI-AND-PKG-SPEC.md](../docs/CLI-AND-PKG-SPEC.md) for the complete specification.
