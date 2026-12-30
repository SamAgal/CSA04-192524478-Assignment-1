#define _DEFAULT_SOURCE
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <poll.h>
#include <sys/wait.h>
static double cpu(void){struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
static double wall(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
/* mode 0: busy polling, 1: check every 5 ms, 2: sleep until the event */
static void run(const char *name, int mode)
{
    int fd[2]; if (pipe(fd)) return;
    fflush(stdout);
    if (fork() == 0) { usleep(1002500); double s = wall(); if (write(fd[1], &s, sizeof s) < 0) _exit(1); _exit(0); }
    struct pollfd p = { .fd = fd[0], .events = POLLIN };
    double c = cpu(), sent;
    if (mode == 0) while (poll(&p, 1, 0) == 0) ;
    if (mode == 1) while (poll(&p, 1, 0) == 0) usleep(5000);
    if (mode == 2) poll(&p, 1, -1);
    double seen = wall();
    if (read(fd[0], &sent, sizeof sent) != sizeof sent) return;
    printf("%-18s delay %.3f ms, CPU used %.2f ms in about 1 s\n", name, seen - sent, cpu() - c);
    wait(NULL); close(fd[0]); close(fd[1]);
}
int main(void){ run("busy polling",0); run("5 ms polling",1); run("blocking (event)",2); return 0; }
