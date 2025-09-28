/*
 *****************************************************
Name: 21_p2.c
Author: Kirti Nigam
Description : Write two programs so that both can communicate by FIFO -Use two way communications.
Date: 21st September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

int main() {
    const char *fifo1 = "fifo1";
    const char *fifo2 = "fifo2";

    mkfifo(fifo1, 0666);
    mkfifo(fifo2, 0666);

    int fd1 = open(fifo1, O_RDONLY);
    char buffer[100];
    read(fd1, buffer, sizeof(buffer));
    printf("Process 2 received: %s", buffer);
    close(fd1);

    int fd2 = open(fifo2, O_WRONLY);
    char msg2[] = "Hello from Process 2\n";
    write(fd2, msg2, strlen(msg2) + 1);
    close(fd2);

    return 0;
}

 /*
 ********************************************************
 OUTPUT

( Terminal 1 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./p1
Process 1 received: Hello from Process 2

( Terminal 2 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./p2
Process 2 received: Hello from Process 1

 ********************************************************
 */

