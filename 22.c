/*
 *****************************************************
Name: 22.c
Author: Kirti Nigam
Description : Write a program to wait for data to be written into FIFO within 10 seconds, use select
system call with FIFO.
Date: 21st September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/select.h>

int main() {
    const char *fifo = "myfifo";
    mkfifo(fifo, 0666);

    int fd = open(fifo, O_RDONLY | O_NONBLOCK);

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    struct timeval tv = {10, 0}; // 10 sec timeout

    printf("Waiting for data (10s)...\n");

    int ret = select(fd + 1, &readfds, NULL, NULL, &tv);

    if (ret > 0) {
        char buf[100];
        int n = read(fd, buf, sizeof(buf)-1);
        if (n > 0) {
            buf[n] = '\0';
            printf("Received: %s\n", buf);
        }
    } else if (ret == 0) {
        printf("Timeout: No data.\n");
    } else {
        perror("select failed");
    }

    close(fd);
    return 0;
}

 /*
 ********************************************************
 OUTPUT

( Case 1 : No input )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./22
Waiting for data (10s)...
Timeout: No data.

( Case 2 : Input within 10sec )

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./22
Waiting for data (10s)...
Received: hello

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ echo "hello" > myfifo

 ********************************************************
 */
