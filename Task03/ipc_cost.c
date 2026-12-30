#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#define N 100000
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(void)
{
    int req[2], rep[2]; char c = 'x';
    if (pipe(req) || pipe(rep)) return 1;
    pid_t p = fork();
    if (p == 0) {                       /* the "server" process */
        close(req[1]); close(rep[0]);
        while (read(req[0], &c, 1) == 1) if (write(rep[1], &c, 1) != 1) break;
        _exit(0);
    }
    close(req[0]); close(rep[1]);
    double t = now();
    for (int i = 0; i < N; i++) syscall(SYS_getpid);
    printf("one system call              : %.2f us\n", (now()-t)/N*1e6);
    t = now();
    for (int i = 0; i < N; i++)
        if (write(req[1], &c, 1) != 1 || read(rep[0], &c, 1) != 1) return 1;
    printf("request/reply to a server    : %.2f us\n", (now()-t)/N*1e6);
    close(req[1]); wait(NULL);
    return 0;
}
