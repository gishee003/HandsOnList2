/*
 *****************************************************
Name: 1bb.c
Author: Kirti Nigam
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
b. ITIMER_VIRTUAL
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

void timer_handler(int sig) {
    static int count = 0;
    count++;
    printf("Timer expired: 10 microseconds of CPU time (count=%d)\n", count);

    if (count >= 10) {
        exit(0);
    }
}

int main() {
    struct itimerval timer;

    signal(SIGVTALRM, timer_handler);

    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = 10;

    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 10;

    if (setitimer(ITIMER_VIRTUAL, &timer, NULL) == -1) {
        perror("Error setting timer");
        exit(1);
    }

    while (1) {

    }
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./1bb
Timer expired: 10 microseconds of CPU time (count=1)
Timer expired: 10 microseconds of CPU time (count=2)
Timer expired: 10 microseconds of CPU time (count=3)
Timer expired: 10 microseconds of CPU time (count=4)
Timer expired: 10 microseconds of CPU time (count=5)
Timer expired: 10 microseconds of CPU time (count=6)
Timer expired: 10 microseconds of CPU time (count=7)
Timer expired: 10 microseconds of CPU time (count=8)
Timer expired: 10 microseconds of CPU time (count=9)
Timer expired: 10 microseconds of CPU time (count=10)

 ********************************************************
 */
