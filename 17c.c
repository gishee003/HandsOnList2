/*
 *****************************************************
Name: 17c.c
Author: Kirti Nigam
Description : Write a program to execute ls -l | wc.
c. use fcntl
Date: 20th September 2025
 *******************************************************
 */


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        close(fd[0]); 

        int newfd = fcntl(fd[1], F_DUPFD, 1);
        if (newfd != 1) {
            close(1);
            fcntl(fd[1], F_DUPFD, 1);
        }
        close(fd[1]);

        execlp("ls", "ls", "-l", NULL);
        perror("execlp failed");
        exit(1);
    } else {

        close(fd[1]);

        int newfd = fcntl(fd[0], F_DUPFD, 0);
        if (newfd != 0) {
            close(0);
            fcntl(fd[0], F_DUPFD, 0);
        }
        close(fd[0]);

        execlp("wc", "wc", NULL);
        perror("execlp failed");
        exit(1);
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./17c
     66     587    4184

 ********************************************************
 */
