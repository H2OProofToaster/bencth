#!/usr/bin/env bash
set -euo pipefail

[[ $# -eq 1 && -f "$1" ]] || { echo "usage: $0 <tarball>" >&2; exit 1; }

TARBALL=$(realpath "$1")
NAME=$(basename "$TARBALL" .tar.gz)

cd "$(dirname "$0")/.."

TESTS="${TESTS:-bencthc/tests}"
[[ -d "$TESTS" ]] || { echo "test folder not found" >&2; exit 1; }

TEMP=$(mktemp -d)
trap 'rm -rf -- "$TEMP"' EXIT

# verify
(cd "$(dirname "$TARBALL")" && sha256sum -c "$NAME.tar.gz.sha256")

# unpack
tar -xzf "$TARBALL" -C "$TEMP"
P="$TEMP/$NAME"

# check stuff is there
for f in bin/bencth bin/bencthc lib/libc.a lib/b_crt.o include/stdlib.h README.md; do
  [[ -e "$P/$f" ]] || { echo "Missing: $f" >&2; exit 1; }
done
[[ -x "$P/bin/bencthc" ]] || { echo "bin/bencthc not executable" >&2; exit 1; }

# run tests
FAILS=0
for DIR in "$TESTS"/*/; do
  TEST=$(basename "$DIR")
  EXPECTED=$(cat "$DIR/expected")
  OUT="$TEMP/work/$NAME"

  mkdir -p "$TEMP/work"

  "$P/bin/bencthc" "$DIR/$TEST.c" -o "$OUT" >/dev/null
  as "$OUT.s" -o "$OUT.o"
  ld "$P/lib/b_crt.o" "$OUT.o" -o "$OUT"

  CODE=0
  "$OUT" || CODE=$?
  if [[ "$CODE" -eq "$EXPECTED" ]]; then echo "PASS $TEST"
  else echo "FAIL $TEST (expected $EXPECTED, got $CODE)"; FAILS=$((FAILS + 1))
  fi
done

[[ "$FAILS" -eq 0 ]]