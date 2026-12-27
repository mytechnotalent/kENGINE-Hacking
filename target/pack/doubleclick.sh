#!/bin/sh
# Let macOS open the app, as a double-click does, and show what it printed.
# Usage: sh pack/doubleclick.sh build/kENGINE.app
set -e
# A home of its own, outside of folders such as Desktop, which macOS guards.
HOUSE=$(mktemp -d)
trap 'rm -rf "$HOUSE"' EXIT
OUT="$HOUSE/open.txt"

open -n -g --env HOME="$HOUSE" --stdout "$OUT" "$1" --args --check
for i in 1 2 3 4 5 6 7 8 9 10; do
  grep -qs "^check:" "$OUT" && break
  sleep 1
done
cat "$OUT"
grep -q "^check: ok" "$OUT"
