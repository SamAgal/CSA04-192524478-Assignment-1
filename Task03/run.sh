#!/bin/sh
cd "$(dirname "$0")"
gcc -std=c11 -Wall -Wextra -O2 ipc_cost.c -o ipc && ./ipc | tee output.txt; rm -f ipc
