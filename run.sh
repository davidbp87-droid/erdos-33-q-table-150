#!/bin/sh
set -e
cd "$(dirname "$0")"
g++ -O2 -std=c++17 -o bb bb.cpp
python3 verify.py
nice -n 10 ./bb 99 16 || test $? -eq 2
nice -n 10 ./bb 114 17 || test $? -eq 2
nice -n 10 ./bb 122 18 || test $? -eq 2
nice -n 10 ./bb 135 19 || test $? -eq 2
nice -n 10 ./bb 145 20 || test $? -eq 2
nice -n 10 python3 alt_verify.py
echo "run.sh PASS"
