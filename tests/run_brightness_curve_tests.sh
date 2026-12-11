#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
binary=$(mktemp /tmp/brightness-curve-tests.XXXXXX)
trap 'rm -f "$binary"' EXIT
${CXX:-c++} -std=c++20 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -Isrc tests/brightness_curve_test.cpp src/brightness_curve.cpp -o "$binary"
"$binary"
