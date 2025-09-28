/*
 *****************************************************
Name: 8g.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
g. SIGPROF (use setitimer system call)
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdlib.h>

void sigprof_handler(int signum) {
    printf("Caught SIGPROF (signal %d): Profiling timer triggered!\n", signum);
}

int main() {
    struct itimerval timer;

    if (signal(SIGPROF, sigprof_handler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;

    timer.it_interval.tv_sec = 2;
    timer.it_interval.tv_usec = 0;

    if (setitimer(ITIMER_PROF, &timer, NULL) == -1) {
        perror("setitimer");
        return 1;
    }

    printf("Profiling timer set: first alarm in 1s (CPU+system), then every 2s...\n");

    while (1) {
        for (volatile long i = 0; i < 100000000; i++);
        sleep(1);
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8g
Profiling timer set: first alarm in 1s (CPU+system), then every 2s...
Caught SIGPROF (signal 27): Profiling timer triggered!

 ********************************************************
 */
