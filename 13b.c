/*
 *****************************************************
Name: 13b.c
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

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
        exit(1);
    }

    pid_t pid = atoi(argv[1]);

    if (kill(pid, SIGSTOP) == -1) {
        perror("kill failed");
        exit(1);
    }

    printf("Sent SIGSTOP to process %d\n", pid);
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

