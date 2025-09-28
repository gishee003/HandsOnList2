/*
 *****************************************************
Name: 19d.c
Author: Kirti Nigam
Description : Create a FIFO file by
a. mknod command
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    const char *fifo_name = "myfifo";

    if (mknod(fifo_name, S_IFIFO | 0666, 0) == -1) {
        perror("mknod failed");
        exit(1);
    }

    printf("FIFO %s created successfully.\n", fifo_name);
    return 0;
}

/*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./19a
FIFO myfifo created successfully.

 ********************************************************
 */
