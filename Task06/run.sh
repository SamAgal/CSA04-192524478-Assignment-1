#!/bin/sh
cd "$(dirname "$0")"
F="-std=c11 -Wall -Wextra"
gcc $F jobs.c -o jobs && ./jobs | tee output.txt
gcc $F zombie.c -o zombie
./zombie & P=$!; sleep 2
ps -o pid,ppid,stat,cmd --ppid $P -p $P | tee zombie_ps.txt
kill $P; wait $P 2>/dev/null
gcc $F spawn_bench.c -o spawn_bench -pthread && ./spawn_bench | tee spawn_bench.txt
rm -f jobs zombie spawn_bench
