/*
 *****************************************************
Name: 24.c
Author: Kirti Nigam
Description : Write a program to create a message queue and print the key and message queue id.
Date: 22nd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msqid;

    key = ftok(".", 'B');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Message Queue Key: %d\n", key);
    printf("Message Queue ID : %d\n", msqid);

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./24
Message Queue Key: 1107627349
Message Queue ID : 0

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x42050d55 0          kirtinigam 666        0            0

 ********************************************************
 */
