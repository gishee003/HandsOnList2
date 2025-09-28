/*
 *****************************************************
Name: 19c.c
Author: Kirti Nigam
Description : Create a FIFO file by
c. use strace command to find out, which command (mknod or mkfifo) is better.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <method: mkfifo|mknod> <fifo_name>\n", argv[0]);
        exit(1);
    }

    const char *method = argv[1];
    const char *fifo_name = argv[2];

    if (strcmp(method, "mkfifo") == 0) {
        if (mkfifo(fifo_name, 0666) == -1) {
            perror("mkfifo failed");
            exit(1);
        }
        printf("FIFO %s created using mkfifo()\n", fifo_name);

    } else if (strcmp(method, "mknod") == 0) {
        if (mknod(fifo_name, S_IFIFO | 0666, 0) == -1) {
            perror("mknod failed");
            exit(1);
        }
        printf("FIFO %s created using mknod()\n", fifo_name);

    } else {
        fprintf(stderr, "Invalid method. Use mkfifo or mknod.\n");
        exit(1);
    }

    return 0;
}


 /*
 ********************************************************
 OUTPUT
 


 ********************************************************
 */



