#!/usr/bin/env bash
set -euo pipefail

# flags
# -d (dev): clones full tool instead of flag listed in manifest
DEV=false
# -c (check): turns on confirmation that existing tools match manifest tag (does not clone tools)
CHECK=false
# -s (strict): turns on --check implicitly and fails on a mismatch
STRICT=false

while getopts ":dcsh" opt; do
  case "$opt" in
    d) DEV=true ;;
    c) CHECK=true ;;
    s) STRICT=true; CHECK=true ;;
    h) echo "Usage: -d clones full tool instead of flag listed in manifest; -c turns on confirmation that existing tools match manifest tag (does not clone tools); -s turns on --check implicitly and fails on a mismatch; -h prints this"; exit 0 ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      exit 1
  esac
done

# relative paths resolve from bencth
cd "$(dirname "$0")/.."

# check if MANIFEST.txt exists
[[ -f MANIFEST.txt && -r MANIFEST.txt ]] || { echo "MANIFEST.txt not found"; exit 1; }

FAIL=false
while read -r NAME URL TAG || [[ -n "$NAME" ]]; do

  # skip non-tool lines
  case "$NAME" in bundle|requires|'#'*|'') continue ;; esac

  # tool doesn't exist
  if [[ ! -d "$NAME" ]]; then

    if [[ $CHECK == false ]]; then

      if [[ $DEV == true ]]; then
        git clone "$URL" "$NAME"

      else
        git -c advice.detachedHead=false clone --branch "$TAG" --depth 1 "$URL" "$NAME"

      fi
    fi
  fi

  # run checks
  if "$CHECK"; then

    # check if missing
    if [[ ! -d "$NAME" ]]; then
      echo "$NAME $TAG MISSING"
      FAIL=true

    # check if dirty
    elif [[ -n "$(git -C "$NAME" status --porcelain)" ]]; then
      echo "$NAME $TAG DIRTY"
      FAIL=true

    else

      WANT=$(git -C "$NAME" rev-parse "$TAG^{commit}") || WANT=""
      CURR=$(git -C "$NAME" rev-parse HEAD)

      # check if tag doesn't exist
      if [[ "$WANT" == "" ]]; then
        echo "$NAME $TAG NOTAG (try 'git -C $NAME fetch --tags')"
        FAIL=true

      # check if mismatch
      elif [[ "$WANT" != "$CURR" ]]; then
        echo "$NAME $TAG MISMATCH (at ${CURR:0:7})"
        FAIL=true

      else
        echo "$NAME $TAG OK"

      fi
    fi
  fi

done < MANIFEST.txt

if "$STRICT" && "$FAIL"; then
  exit 1

else
  exit 0

fi