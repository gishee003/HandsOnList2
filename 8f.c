/*
 *****************************************************
Name: 8f.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
f. SIGVTALRM (use setitimer system call)
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdlib.h>

void sigvtalrm_handler(int signum) {
    printf("Caught SIGVTALRM (signal %d): Virtual timer triggered!\n", signum);
}

int main() {
    struct itimerval timer;

    if (signal(SIGVTALRM, sigvtalrm_handler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    timer.it_value.tv_sec = 1;     
    timer.it_value.tv_usec = 0;

    timer.it_interval.tv_sec = 2;
    timer.it_interval.tv_usec = 0;

    if (setitimer(ITIMER_VIRTUAL, &timer, NULL) == -1) {
        perror("setitimer");
        return 1;
    }

    printf("Virtual timer set: first alarm in 1s of CPU time, then every 2s of CPU time...\n");

    while (1) {
        for (volatile long i = 0; i < 100000000; i++);
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8f
Virtual timer set: first alarm in 1s of CPU time, then every 2s of CPU time...
Caught SIGVTALRM (signal 26): Virtual timer triggered!
Caught SIGVTALRM (signal 26): Virtual timer triggered!

 ********************************************************
 */
