/*
 *****************************************************
Name: 20_reader.c
Author: Kirti Nigam
Description : Write two programs so that both can communicate by FIFO -Use one way communication.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    const char *fifo_name = "myfifo";
    int fd;
    char buffer[100];

    if (mkfifo(fifo_name, 0666) == -1) {
        perror("mkfifo failed (ignore if already exists)");
    }

    fd = open(fifo_name, O_RDONLY);
    if (fd == -1) {
        perror("open failed");
        exit(1);
    }

    read(fd, buffer, sizeof(buffer));
    printf("Reader received: %s", buffer);

    close(fd);
    return 0;
}

 /*
 ********************************************************
 OUTPUT

( Terminal 1 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./20_reader
Reader received: Hello from writer via FIFO

( Terminal 2 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./20_writer


 ********************************************************
 */

