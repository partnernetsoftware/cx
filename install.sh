#!/usr/bin/env sh
# usage: install.sh [--repo OWNER/NAME] [--prefix DIR]
set -eu
repo=partnernetsoftware/cx
if [ "${1:-}" = --repo ]; then
    repo=${2:?--repo needs OWNER/NAME}
    shift 2
fi
dir=$(mktemp -d "${TMPDIR:-/tmp}/cx-install.XXXXXXXXXX")
trap 'rm -rf "$dir"' EXIT
trap 'exit 1' HUP INT TERM
for f in SHA256SUMS.txt cx.com; do
    curl -fsSL --proto '=https' "https://github.com/$repo/releases/latest/download/$f" -o "$dir/$f"
done
want=$(awk '$2 == "cx.com" || $2 == "*cx.com" { print $1 }' "$dir/SHA256SUMS.txt")
if command -v sha256sum >/dev/null 2>&1; then got=$(sha256sum <"$dir/cx.com"); else got=$(shasum -a 256 <"$dir/cx.com"); fi
if [ "${#want}" -ne 64 ] || [ "$want" != "${got%% *}" ]; then
    echo "install.sh: cx.com does not match SHA256SUMS.txt" >&2
    exit 1
fi
sh "$dir/cx.com" --install "$@"
