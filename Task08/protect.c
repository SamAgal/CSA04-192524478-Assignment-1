#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
static void attempt(const char *name, int mode)
{
    fflush(stdout);
    pid_t p = fork();
    if (p == 0) {
#if defined(__x86_64__) || defined(__i386__)
        if (mode == 0) __asm__ volatile("cli");   /* disable interrupts */
        if (mode == 1) __asm__ volatile("hlt");   /* halt the CPU */
#endif
        if (mode == 2) { volatile char *k = (char *)0xffff800000000000UL; *k = 1; }
        _exit(0);
    }
    int s; waitpid(p, &s, 0);
    if (WIFSIGNALED(s)) printf("%-28s blocked: signal %d (%s)\n", name, WTERMSIG(s), strsignal(WTERMSIG(s)));
    else printf("%-28s was allowed\n", name);
}
int main(void)
{
    attempt("cli in user mode", 0);
    attempt("hlt in user mode", 1);
    attempt("write to kernel address", 2);
    int secret = 1234;
    fflush(stdout);
    if (fork() == 0) { secret = 9999; _exit(0); }
    wait(NULL);
    printf("child wrote 9999; parent still sees %d (separate address spaces)\n", secret);
    return 0;
}
