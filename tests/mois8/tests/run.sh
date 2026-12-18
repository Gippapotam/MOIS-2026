#!/bin/sh
set -eu
program=$1
dir=$(cd "$(dirname "$0")/$2" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp "$dir/input.txt" "$tmp/input.txt"
cd "$tmp"
status=0
"$program" || status=$?
test "$status" -eq "$(cat "$dir/exit_code.txt")"
if [ "$status" -eq 0 ]; then
    # Проверяем формат замера, затем сравниваем остальные строки.
    tail -n 1 output.txt | grep -Eq '^Время поиска, нс = [0-9]+$'
    sed '$d' output.txt > actual.txt
else
    cp output.txt actual.txt
fi
diff -u "$dir/expected.txt" actual.txt
echo "Тест $2 пройден"
