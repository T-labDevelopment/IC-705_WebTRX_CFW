#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
${CC:-cc} -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -g -Isrc src/probe.c tests/test_probe.c -o build/test_probe
./build/test_probe
