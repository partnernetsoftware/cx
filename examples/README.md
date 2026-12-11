# `examples/` — Runnable `.cx` Examples

- `hello.cx` — minimal `.cx` program importing `text.text::tx_len` without `#include`.
  - Run: `cx run examples/hello.cx a b`
  - Compile: `cx build examples/hello.cx -o hello`
  - Check without linking: `cx check examples/hello.cx`
- `cx.toml.example` — sample declarative manifest for the future `cx pkg` command.
