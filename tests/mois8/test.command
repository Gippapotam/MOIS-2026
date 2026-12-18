#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
c++ -std=c++17 -O2 main.cpp -o "$tmp/lab"
for i in 01 02 03 04 05 06 07 08 09 10; do
    sh tests/run.sh "$tmp/lab" "$i"
done
echo "Пройдено 10 из 10 тестов"
