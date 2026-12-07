#!/usr/bin/env sh
# cx installer — PARTNERNET SOFTWARE (https://partnernetsoftware.com/)
# Installs the single-file cx.com toolchain into ~/.local/bin/cx (or $CX_INSTALL_DIR)
# after verifying SHA-256 against the official GitHub Release SHA256SUMS.txt.

set -eu

REPO="${CX_RELEASE_REPO:-partnernetsoftware/cx}"
VERSION="${CX_VERSION:-latest}"
INSTALL_DIR="${CX_INSTALL_DIR:-$HOME/.local/bin}"

if [ "$VERSION" = "latest" ]; then
    BASE_URL="https://github.com/${REPO}/releases/latest/download"
else
    BASE_URL="https://github.com/${REPO}/releases/download/${VERSION}"
fi

echo "==> Checking cx release (${REPO} @ ${VERSION})..."
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT INT TERM

if ! curl -fsSL "${BASE_URL}/SHA256SUMS.txt" -o "${TMP_DIR}/SHA256SUMS.txt" 2>/dev/null; then
    echo "[cx] Release v0.2.0+ is not published on ${REPO} yet (pre-cutover scaffold)." >&2
    echo "[cx] For pre-0.2.0 builds, see https://github.com/partnernetsoftware/unisacc/releases" >&2
    exit 1
fi

echo "==> Downloading cx.com..."
curl -fsSL "${BASE_URL}/cx.com" -o "${TMP_DIR}/cx.com"

echo "==> Verifying SHA-256..."
EXPECTED="$(awk '$2 == "cx.com" || $2 == "*cx.com" { print $1; exit }' "${TMP_DIR}/SHA256SUMS.txt")"
if [ -z "$EXPECTED" ]; then
    echo "[cx] Error: cx.com entry missing in SHA256SUMS.txt" >&2
    exit 1
fi

if command -v sha256sum >/dev/null 2>&1; then
    ACTUAL="$(sha256sum "${TMP_DIR}/cx.com" | awk '{ print $1 }')"
elif command -v shasum >/dev/null 2>&1; then
    ACTUAL="$(shasum -a 256 "${TMP_DIR}/cx.com" | awk '{ print $1 }')"
else
    echo "[cx] Error: neither sha256sum nor shasum found" >&2
    exit 1
fi

if [ "$EXPECTED" != "$ACTUAL" ]; then
    echo "[cx] Error: SHA-256 mismatch (expected ${EXPECTED}, got ${ACTUAL})" >&2
    exit 1
fi

mkdir -p "$INSTALL_DIR"
chmod +x "${TMP_DIR}/cx.com"
mv "${TMP_DIR}/cx.com" "${INSTALL_DIR}/cx.com"
ln -sf "${INSTALL_DIR}/cx.com" "${INSTALL_DIR}/cx"

echo "==> Installed cx to ${INSTALL_DIR}/cx (linked to cx.com)"
case ":${PATH:-}:" in
    *":${INSTALL_DIR}:"*) ;;
    *) echo "Note: add ${INSTALL_DIR} to your PATH: export PATH=\"${INSTALL_DIR}:\$PATH\"" ;;
esac
