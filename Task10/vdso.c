#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#define N 1000000
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(void)
{
    struct timespec ts; double t;
    t = now(); for (int i=0;i<N;i++) syscall(SYS_getpid);
    printf("getpid real system call      : %.1f ns\n", (now()-t)/N*1e9);
    t = now(); for (int i=0;i<N;i++) clock_gettime(CLOCK_MONOTONIC,&ts);
    printf("clock_gettime via vDSO       : %.1f ns\n", (now()-t)/N*1e9);
    t = now(); for (int i=0;i<N;i++) syscall(SYS_clock_gettime,CLOCK_MONOTONIC,&ts);
    printf("clock_gettime forced syscall : %.1f ns\n", (now()-t)/N*1e9);
    return 0;
}
