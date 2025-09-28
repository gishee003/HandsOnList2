/*
 *****************************************************
Name: 17a.c
Author: Kirti Nigam
Description : Write a program to execute ls -l | wc.
a. use dup
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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

        close(1);           
        dup(fd[1]);      
        close(fd[1]);

        execlp("ls", "ls", "-l", NULL);
        perror("execlp failed");
        exit(1);
    } else {
        close(fd[1]);   

        close(0);  
        dup(fd[0]);  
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

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./17a
     62     551    3924

 ********************************************************
 */
