#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <spawn.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>
extern char **environ;
#define N 1000
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static void *job(void *a){return a;}
int main(void)
{
    char *av[] = {"true", NULL};
    double t = now();
    for (int i = 0; i < N; i++) {
        pid_t p = fork();
        if (p == 0) { execv("/bin/true", av); _exit(127); }
        waitpid(p, NULL, 0);
    }
    printf("fork+exec    : %.1f us per command\n", (now()-t)/N*1e6);
    t = now();
    for (int i = 0; i < N; i++) {
        pid_t p;
        if (posix_spawn(&p, "/bin/true", NULL, NULL, av, environ)) return 1;
        waitpid(p, NULL, 0);
    }
    printf("posix_spawn  : %.1f us per command\n", (now()-t)/N*1e6);
    t = now();
    for (int i = 0; i < N; i++) {
        pthread_t h;
        if (pthread_create(&h, NULL, job, NULL)) return 1;
        pthread_join(h, NULL);
    }
    printf("thread       : %.1f us per job (no program is loaded)\n", (now()-t)/N*1e6);
    return 0;
}
