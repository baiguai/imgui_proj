#!/usr/bin/env bash
set -euo pipefail

BUILD_TYPE="${1:-debug}"
BUILD_TYPE="$(tr '[:upper:]' '[:lower:]' <<< "$BUILD_TYPE")"

case "$BUILD_TYPE" in
  release|rel)  BUILD_TYPE="Release" ;;
  debug)        BUILD_TYPE="Debug"   ;;
  *)
    echo "Usage: $0 [debug|release]"
    exit 1
    ;;
esac

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
BINARY="$SCRIPT_DIR/bin/$BUILD_TYPE/ImGuiApp"

if [ ! -f "$BINARY" ]; then
    "$SCRIPT_DIR/build.sh" "$BUILD_TYPE"
fi

exec "$BINARY"
