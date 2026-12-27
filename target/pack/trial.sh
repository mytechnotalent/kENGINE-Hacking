#!/bin/sh
# Try a release as a player would: unpack it somewhere else and start it.
# Usage: sh pack/trial.sh build/mac/kENGINE-1.0.0-macos-arm64.zip
set -e
FOLDER=$(cd "$(dirname "$1")" && pwd)
ZIP=$(basename "$1")
PLACE=$(mktemp -d)
trap 'rm -rf "$PLACE"' EXIT
APP="$PLACE/unpacked/kENGINE.app"

cd "$FOLDER"
shasum -a 256 -c "$ZIP.sha256"
mkdir "$PLACE/unpacked" "$PLACE/home"
ditto -x -k "$ZIP" "$PLACE/unpacked"
codesign --verify --strict "$APP"

# Start in the folder / with an empty environment and a home of its own.
cd /
env -i HOME="$PLACE/home" "$APP/Contents/MacOS/kengine" --check

# The game must not have written into its own folder.
codesign --verify --strict "$APP"
echo "release: ok, $ZIP"
