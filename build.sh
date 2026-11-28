#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT=$PWD
UPSTREAM=${1:-$ROOT/upstream}
if [[ ! -d "$UPSTREAM/.git" ]]; then
  git clone --depth 1 --branch v7.0.0 https://github.com/armel/uv-k1-k5v3-firmware-custom.git "$UPSTREAM"
fi
[[ "$(git -C "$UPSTREAM" rev-parse HEAD)" == "$(git -C "$UPSTREAM" rev-list -n1 v7.0.0)" ]] || { echo 'Expected upstream v7.0.0'; exit 1; }
DEST="$UPSTREAM/App/apps/airscancz"
mkdir -p "$DEST" "$ROOT/dist"
rm -f "$ROOT/dist/AirScanCZ.app"
cp "$ROOT"/airscancz/{airscancz_app.c,scan_core.h,gain_profile.h,app.ld,build.sh} "$DEST/"
if command -v arm-none-eabi-gcc >/dev/null; then
  bash "$DEST/build.sh"
  cp "$DEST/AirScanCZ.app" "$ROOT/dist/"
else
  (cd "$UPSTREAM" && ./compile-app.sh airscancz)
  cp "$UPSTREAM/build/Apps/AirScanCZ.app" "$ROOT/dist/"
fi
