#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
binary=$(mktemp /tmp/brightness-dimming-tests.XXXXXX)
trap 'rm -f "$binary"' EXIT
${CXX:-c++} -std=c++20 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -Isrc tests/brightness_dimming_delay_test.cpp \
  src/brightness_dimming_delay.cpp -o "$binary"
"$binary"
