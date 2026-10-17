#!/usr/bin/env bash
# Configure and build every plugin under plugin/ with CMake + Ninja
# Usage: ./build_plugins.sh [Debug|Release|RelWithDebInfo|MinSizeRel]  (default: Release)
set -euo pipefail

if ! command -v cmake &> /dev/null; then
    echo "Error: cmake not found in PATH." >&2
    exit 1
fi

if ! command -v ninja &> /dev/null; then
    echo "Error: ninja not found in PATH." >&2
    exit 1
fi

BUILD_TYPE="${1:-Release}"
REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# kept separate from the IDE's build-debug/ dirs so the two don't fight over one cache
BUILD_SUBDIR="build/$(echo "$BUILD_TYPE" | tr '[:upper:]' '[:lower:]')"

for PLUGIN_DIR in "$REPO_ROOT"/plugin/*/; do
    PLUGIN_DIR="${PLUGIN_DIR%/}"
    [[ -f "$PLUGIN_DIR/CMakeLists.txt" ]] || continue

    echo "==> Building $(basename "$PLUGIN_DIR") ($BUILD_TYPE)"
    cmake -S "$PLUGIN_DIR" -B "$PLUGIN_DIR/$BUILD_SUBDIR" -G Ninja \
        -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
    cmake --build "$PLUGIN_DIR/$BUILD_SUBDIR" --parallel
done

echo "Built plugins copied to $REPO_ROOT/pluginLibrary"
