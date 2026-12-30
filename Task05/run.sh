#!/bin/sh
cd "$(dirname "$0")"
F="-std=c11 -Wall -Wextra"
gcc $F count.c -o count && ./count | tee output.txt
strace -c -o strace_c.txt ./count
strace -e trace=read,write,openat -o strace_trace.txt ./count
: > buffer_sizes.txt
for b in 8 64 4096; do
  gcc $F -DBUFSZ=$b count.c -o count_$b && echo "buffer=$b: $(./count_$b)" | tee -a buffer_sizes.txt
done
gcc $F count_stdio.c -o count_stdio
yes "train 12 arrived at platform 2" | head -c 1048576 > big.log
strace -e trace=read -o t.txt ./count_stdio big.log > stdio_vs_read.txt
echo "read() calls with fopen/fgets on 1 MiB (incl. loader): $(grep -c '^read(' t.txt)" >> stdio_vs_read.txt
rm -f count count_8 count_64 count_4096 count_stdio big.log t.txt
