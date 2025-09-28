/*
 *****************************************************
Name: 10c.c
Author: Kirti Nigam
Description : Write a separate program using sigaction system call to catch the following signals.
c. SIGFPE
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void handle_sigfpe(int signum) {
    printf("Caught SIGFPE (signal %d). Division by zero error!\n", signum);
    exit(1); 
}

int main() {
    struct sigaction sa;

    sa.sa_handler = handle_sigfpe;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGFPE, &sa, NULL) == -1) {
        perror("sigaction failed");
        return 1;
    }

    printf("Program started. Causing division by zero...\n");

    int x = 1;
    int y = 0;
    int z = x / y;

    printf("Result = %d\n", z);
    return 0;
}

/*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./10c
Program started. Causing division by zero...
Caught SIGFPE (signal 8). Division by zero error!

 ********************************************************
 */
