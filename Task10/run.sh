#!/bin/sh
cd "$(dirname "$0")"
F="-std=c11 -Wall -Wextra -O2"
: > strace_counts.txt
echo "file_bytes buffer read_calls" >> strace_counts.txt
for size in 69 4096 65536 1048576; do
  head -c $size /dev/zero > in.dat
  for b in 8 64 4096; do
    cat > drv.c <<EOF
#define main original_main
#define BUFSZ $b
#include "../Task05/count.c"
#undef main
int main(void){long l,n; return count_file("in.dat",&l,&n)<0;}
EOF
    gcc -std=c11 drv.c -o drv
    strace -c -o s.txt ./drv
    echo "$size $b $(awk '$NF=="read"{print $4}' s.txt)" >> strace_counts.txt
  done
done
cat strace_counts.txt
: > time.txt
for p in getpid_loop func_loop; do
  gcc $F $p.c -o $p
  for r in 1 2 3; do /usr/bin/time -f "$p run$r: real %es user %Us sys %Ss" -a -o time.txt ./$p; done
done
cat time.txt
gcc $F fork1000.c -o fork1000 && for r in 1 2 3; do ./fork1000; done | tee fork.txt
gcc $F vdso.c -o vdso && ./vdso | tee vdso.txt
rm -f in.dat drv drv.c s.txt getpid_loop func_loop fork1000 vdso
