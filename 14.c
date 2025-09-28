/*
 *****************************************************
Name: 14.c
Author: Kirti Nigam
Description : Write a simple program to create a pipe, write to the pipe, read from pipe and display on
the monitor.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];
    char write_msg[] = "Hello from pipe!";
    char read_msg[100];

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    write(fd[1], write_msg, strlen(write_msg) + 1);

    read(fd[0], read_msg, sizeof(read_msg));

    printf("Message from pipe: %s\n", read_msg);

    close(fd[0]);
    close(fd[1]);

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./14
Message from pipe: Hello from pipe!

 ********************************************************
 */

