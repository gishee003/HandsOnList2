/*
 *****************************************************
Name: 8e.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
e. SIGALRM (use setitimer system call)
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdlib.h>

void sigalrm_handler(int signum) {
    printf("Caught SIGALRM (signal %d): Timer triggered!\n", signum);
}

int main() {
    struct itimerval timer;

    if (signal(SIGALRM, sigalrm_handler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    timer.it_value.tv_sec = 2;
    timer.it_value.tv_usec = 0;

    timer.it_interval.tv_sec = 3;
    timer.it_interval.tv_usec = 0;

    if (setitimer(ITIMER_REAL, &timer, NULL) == -1) {
        perror("setitimer");
        return 1;
    }

    printf("Timer set: first alarm in 2s, then every 3s...\n");

    while (1) {
        pause();
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8e
Timer set: first alarm in 2s, then every 3s...
Caught SIGALRM (signal 14): Timer triggered!
Caught SIGALRM (signal 14): Timer triggered!
Caught SIGALRM (signal 14): Timer triggered!

 ********************************************************
 */
