#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT=$PWD
UPSTREAM=${1:-$ROOT/upstream}
EXPECTED_UPSTREAM=f6f34cbc3e10dd688f8348cc7f4300a859064621
mkdir -p "$ROOT/dist"
rm -f "$ROOT/dist/AirScanCZ.app"
if [[ ! -d "$UPSTREAM/.git" ]]; then
  git clone --depth 1 --branch v7.0.0 https://github.com/armel/uv-k1-k5v3-firmware-custom.git "$UPSTREAM"
fi
[[ "$(git -C "$UPSTREAM" rev-parse HEAD)" == "$EXPECTED_UPSTREAM" ]] || { echo 'Expected pinned upstream v7.0.0 commit'; exit 1; }
git -C "$UPSTREAM" diff --quiet HEAD -- || { echo 'Upstream tracked files have local changes'; exit 1; }
DEST="$UPSTREAM/App/apps/airscancz"
mkdir -p "$DEST"
cp "$ROOT"/airscancz/{airscancz_app.c,scan_core.h,gain_profile.h,app.ld,build.sh} "$DEST/"
if command -v arm-none-eabi-gcc >/dev/null; then
  bash "$DEST/build.sh"
  cp "$DEST/AirScanCZ.app" "$ROOT/dist/"
else
  rm -f "$UPSTREAM/build/Apps/AirScanCZ.app"
  (cd "$UPSTREAM" && ./compile-app.sh airscancz)
  cp "$UPSTREAM/build/Apps/AirScanCZ.app" "$ROOT/dist/"
fi
