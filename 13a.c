/*
 *****************************************************
Name: 13a.c
Author: Kirti Nigam
Description : Write two programs: first program is waiting to catch SIGSTOP signal, the second program will send the signal (using kill system call). Find out whether the first program is able to catch
the signal or not.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handle_sigstop(int signum) {
    printf("Caught SIGSTOP (signal %d)\n", signum);
}

int main() {
    struct sigaction sa;

    sa.sa_handler = handle_sigstop;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGSTOP, &sa, NULL) == -1) {
        perror("sigaction failed for SIGSTOP");
    }

    printf("Program 1 (PID = %d) running. Waiting for SIGSTOP...\n", getpid());

    while (1) {
        printf("Still alive...\n");
        sleep(2);
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

(Terminal 1)

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./13a
sigaction failed for SIGSTOP: Invalid argument
Program 1 (PID = 12861) running. Waiting for SIGSTOP...
Still alive...
Still alive...
Still alive...

[1]+  Stopped                 ./13a

(Terminal 2)

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./13b 12861
Sent SIGSTOP to process 12861

 ********************************************************
 */
