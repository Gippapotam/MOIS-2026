#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
c++ -std=c++17 -O2 main.cpp -o "$tmp/lab"
dest="$PWD/local_time.csv"
cd "$tmp"
echo 'n,attempts,median_ns,t1_ns,t2_ns,t3_ns,t4_ns,t5_ns,t6_ns,t7_ns' > data.csv
for n in 1 2 3 4 5; do
    echo "$n" > input.txt
    : > times
    for i in 1 2 3 4 5 6 7; do
        ./lab
        if grep -q 'лимит' output.txt; then
            echo "Поиск при n = $n не завершён"
            exit 1
        fi
        awk '/^Время поиска/ {print $NF}' output.txt >> times
    done
    tries=$(awk '/^Попыток/ {print $NF}' output.txt)
    med=$(sort -n times | sed -n '4p')
    echo "$n,$tries,$med,$(paste -sd ',' times)" >> data.csv
    echo "n = $n   попыток = $tries   медиана = $med нс"
done
cp data.csv "$dest"
echo "Измерения сохранены в local_time.csv"
