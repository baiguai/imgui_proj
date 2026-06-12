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

BUILD_DIR="build/$BUILD_TYPE"

cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
cmake --build "$BUILD_DIR" --parallel

echo "Build complete. Binary placed in bin/$BUILD_TYPE/"
