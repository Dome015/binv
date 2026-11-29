#!/bin/sh
# Compile every .c file under ../src into ../build/app (C99).
set -e
cd "$(dirname "$0")"

mkdir -p ../build
gcc -std=c99 -Wall -Wextra -O2 -I../src $(find ../src -name '*.c') -o ../build/app

echo "Built ../build/app"