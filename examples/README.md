# `examples/` — Runnable `.cx` Examples

- `hello.cx` — minimal `.cx` program importing `text.text::tx_len` without `#include`.
  - With `cx v0.2.0+`: `cx run examples/hello.cx a b`
  - Pre-`v0.2.0` (`unisacc.com` inside a root with `cxroot.tsv`): `sh ./unisacc.com examples/hello.cx -- a b`
- `cx.toml.example` — sample declarative project manifest consumed by `cx pkg` in `v0.2.0`.
