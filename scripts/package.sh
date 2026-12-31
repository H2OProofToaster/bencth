#!/usr/bin/env bash
set -euo pipefail

# relative paths resolve from bencth
cd "$(dirname "$0")/.."

# get version number
VERSION=$(awk '$1=="bundle" {print $2}' MANIFEST.txt)
[[ -n "$VERSION" ]] || { echo "no bundle version in MANIFEST.txt" >&2; exit 1; }

NAME="bencth-$VERSION-linux-x86_64"

rm -rf dist

cmake --preset release && cmake --build build/release
cmake --install build/release --prefix "dist/stage/$NAME"

cp README.md "dist/stage/$NAME"

tar --owner=0 --group=0 --numeric-owner -czf "dist/$NAME.tar.gz" -C dist/stage "$NAME"

(cd dist && sha256sum "$NAME.tar.gz" > "$NAME.tar.gz.sha256")