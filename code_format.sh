#!/usr/bin/env bash
# Format all C++ sources in src/ and test/ using clang-format (K&R brace style).
set -euo pipefail

if ! command -v clang-format &> /dev/null; then
    echo "Error: clang-format not found in PATH." >&2
    exit 1
fi

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
STYLE='{BasedOnStyle: Google, BreakBeforeBraces: Attach}'

find "$REPO_ROOT/src" "$REPO_ROOT/test" \
    \( -name '*.cpp' -o -name '*.h' -o -name '*.hpp' -o -name '*.cc' -o -name '*.cxx' \) \
    -print0 | xargs -0 clang-format -i -style="$STYLE"

echo "Formatted C++ sources in src/ and test/ (K&R brace style)."
