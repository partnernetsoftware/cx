#!/usr/bin/env sh
set -eu
curl -fsSL "https://github.com/${CX_RELEASE_REPO:-partnernetsoftware/cx}/releases/latest/download/cx.com" -o /tmp/cx.com && sh /tmp/cx.com --install "$@"
