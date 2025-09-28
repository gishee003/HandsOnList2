/*
 *****************************************************
Name: 18.c
Author: Kirti Nigam
Description : Write a program to find out total number of directories on the pwd.
Execute ls -l | grep ^d | wc ? Use only dup2
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid1, pid2;

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid1 = fork();
    if (pid1 < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid1 == 0) {
        close(pipe1[0]);
        dup2(pipe1[1], STDOUT_FILENO); 
        close(pipe1[1]);

        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls failed");
        exit(1);
    } else {
        pid2 = fork();
        if (pid2 < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid2 == 0) {
            close(pipe1[1]); 
            dup2(pipe1[0], STDIN_FILENO); 
            close(pipe1[0]);

            close(pipe2[0]);
            dup2(pipe2[1], STDOUT_FILENO);
            close(pipe2[1]);

            execlp("grep", "grep", "^d", NULL);
            perror("execlp grep failed");
            exit(1);
        } else {
            close(pipe1[0]); close(pipe1[1]);
            close(pipe2[1]); 

            dup2(pipe2[0], STDIN_FILENO);
            close(pipe2[0]);

            execlp("wc", "wc", "-l", NULL);
            perror("execlp wc failed");
            exit(1);
        }
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./18
0
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ mkdir 18Dir
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./18
1

 ********************************************************
 */
