/*
 *****************************************************
Name: 23.c
Author: Kirti Nigam
Description : Write a program to print the maximum number of files can be opened within a process and size of a pipe (circular buffer).
Date: 21st September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/resource.h>

#ifndef F_GETPIPE_SZ
#define F_GETPIPE_SZ 1032   // Linux kernel constant
#endif

int main() {
    struct rlimit rl;

    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("Max open files per process: %ld\n", (long)rl.rlim_cur);
    } else {
        perror("getrlimit");
        exit(1);
    }

    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    int size = fcntl(fd[0], F_GETPIPE_SZ);
    if (size == -1) {
        perror("fcntl");
        exit(1);
    }
    printf("Pipe buffer size: %d bytes\n", size);

    close(fd[0]);
    close(fd[1]);

    return 0;
}


 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./23
Max open files per process: 1024
Pipe buffer size: 65536 bytes

 ********************************************************
 */

