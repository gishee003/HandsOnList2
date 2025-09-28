/*
 *****************************************************
Name: create_queue.c
Author: Kirti Nigam
Description :Helper C program for Q28.  Write a program to change the exiting message queue permission. (use msqid_ds structure)
Date: 22nd September 2025
 *******************************************************
 */

#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    key_t key = ftok("msgfile", 65);
    int msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }
    printf("Message queue created with id: %d\n", msqid);
    return 0;
}

/*
 ********************************************************
 OUTPUT

 kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./create_queue
Message queue created with id: 0
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x410510ab 0          kirtinigam 666        0            0

 ********************************************************
 */
