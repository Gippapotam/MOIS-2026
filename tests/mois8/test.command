#!/bin/sh
set -eu
cd "$(dirname "$0")"
cmake -S . -B build-tests
cmake --build build-tests
cd build-tests
ctest --output-on-failure
