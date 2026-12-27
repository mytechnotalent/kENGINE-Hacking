#!/bin/sh
# Pack the signed app and write its checksum (macOS).
# Usage: sh pack/zip.sh build/kENGINE.app build/mac
set -e
APP=$1
OUT=$2
ZIP="$(./build/parcel name macos "$(uname -m)").zip"

rm -rf "$OUT"
mkdir -p "$OUT"
ditto -c -k --norsrc --noextattr --keepParent "$APP" "$OUT/$ZIP"
(cd "$OUT" && shasum -a 256 "$ZIP" >"$ZIP.sha256" && cat "$ZIP.sha256")
./build/parcel check "$OUT/$ZIP"
