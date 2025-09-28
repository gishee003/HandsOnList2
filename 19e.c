/*
 *****************************************************
Name: 19e.c
Author: Kirti Nigam
Description : Create a FIFO file by
b. mkfifo command
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    const char *fifo_name = "myfifo";

    if (mkfifo(fifo_name, 0666) == -1) {
        perror("mkfifo failed");
        exit(1);
    }

    printf("FIFO %s created successfully.\n", fifo_name);
    return 0;
}

/*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./19b
FIFO myfifo created successfully.

 ********************************************************
 */
