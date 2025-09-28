/*
 *****************************************************
Name: 16.c
Author: Kirti Nigam
Description : Write a program to send and receive data from parent to child vice versa. Use two way communication.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid;
    char parent_msg[] = "Hello Child, this is Parent!";
    char child_msg[]  = "Hello Parent, this is Child!";
    char buffer[100];

    if (pipe(pipe1) == -1) {
        perror("pipe1 failed");
        exit(1);
    }

    if (pipe(pipe2) == -1) {
        perror("pipe2 failed");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid > 0) {
        close(pipe1[0]);
        close(pipe2[1]);

        write(pipe1[1], parent_msg, strlen(parent_msg) + 1);
        close(pipe1[1]); 

        read(pipe2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);
        close(pipe2[0]);

    } else {
        close(pipe1[1]); 
        close(pipe2[0]); 

        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        close(pipe1[0]);

        write(pipe2[1], child_msg, strlen(child_msg) + 1);
        close(pipe2[1]);
    }

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./16
Child received: Hello Child, this is Parent!
Parent received: Hello Parent, this is Child!

 ********************************************************
 */
