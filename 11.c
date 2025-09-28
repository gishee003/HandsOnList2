/*
 *****************************************************
Name: 11.c
Author: Kirti Nigam
Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal - use sigaction system call.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main() {
    struct sigaction sa;

    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction failed");
        exit(1);
    }

    printf("SIGINT is being ignored. Try pressing Ctrl+C (nothing will happen).\n");
    sleep(5);

    sa.sa_handler = SIG_DFL;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction failed");
        exit(1);
    }

    printf("SIGINT reset to default. Press Ctrl+C now to terminate.\n");

    while (1) {
        printf("Working... Press Ctrl+C to stop.\n");
        sleep(2);
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./11
SIGINT is being ignored. Try pressing Ctrl+C (nothing will happen).
^CSIGINT reset to default. Press Ctrl+C now to terminate.
Working... Press Ctrl+C to stop.
^C

 ********************************************************
 */
