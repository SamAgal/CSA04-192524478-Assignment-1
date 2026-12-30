#!/bin/sh
cd "$(dirname "$0")"
F="-std=c11 -Wall -Wextra -O2"
gcc $F protect.c -o protect && ./protect | tee protect.txt
gcc $F poll_vs_block.c -o pvb && ./pvb | tee polling.txt
rm -f protect pvb
