#!/bin/sh
cd "$(dirname "$0")"
F="-std=c11 -Wall -Wextra"
gcc $F access.c -o access && ./access | tee output.txt
gcc $F sensitivity.c -o sens && ./sens | tee sensitivity.txt
python3 dma_vs_irq.py | tee dma_vs_irq.txt
rm -f access sens
