#!/bin/sh
# Make an icon file from one picture of 1024 x 1024 pixels (macOS).
# Usage: sh pack/icon.sh picture.png build/kENGINE.icns
set -e
PICTURE=$1
ICON=$2
FOLDER="${ICON%.icns}.iconset"

shrink() {
  sips -z "$1" "$1" "$PICTURE" --out "$FOLDER/$2" >/dev/null
}

rm -rf "$FOLDER"
mkdir -p "$FOLDER"
for size in 16 32 128 256 512; do
  shrink "$size" "icon_${size}x${size}.png"
  shrink "$((size * 2))" "icon_${size}x${size}@2x.png"
done
iconutil -c icns "$FOLDER" -o "$ICON"
