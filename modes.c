/* Runs the same input in three ways, and prints the executions a second:
 * in one process, in a fork per input, and in a new process per input. */
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "run_bf.h"

#define SECONDS 2.0

extern char **environ;
static const char input[] = "++++[>++++[>++++<-]<-]>>[-<+>]<.";

static void one(void) { run_bf((const uint8_t *)input, sizeof input - 1); }

static void in_process(char *self) {
    (void)self;
    one();
}

static void by_fork(char *self) {
    (void)self;
    pid_t pid = fork();
    if (pid == 0) {
        one();
        _exit(0);
    }
    if (pid < 0 || waitpid(pid, NULL, 0) != pid) abort();
}

static void by_exec(char *self) {
    pid_t pid;
    char *argv[] = {self, "once", NULL};
    if (posix_spawn(&pid, self, NULL, NULL, argv, environ) != 0) abort();
    if (waitpid(pid, NULL, 0) != pid) abort();
}

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

static void measure(const char *name, void (*run)(char *), char *self) {
    long runs = 0;
    double start = now(), elapsed;
    do {
        for (int i = 0; i < 100; i++) run(self);
        runs += 100;
        elapsed = now() - start;
    } while (elapsed < SECONDS);
    printf("%-12s %10.0f a second\n", name, (double)runs / elapsed);
    fflush(stdout);
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "once") == 0) {
        one();
        return 0;
    }
    for (int round = 0; round < 3; round++) {
        measure("new process", by_exec, argv[0]);
        measure("fork", by_fork, argv[0]);
        measure("in-process", in_process, argv[0]);
    }
    return 0;
}
