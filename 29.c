/*
 *****************************************************
Name: 29.c
Author: Kirti Nigam
Description :Write a program to remove the message queue.
Date: 23rd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>

int main() {
    key_t key;
    int msqid;

    key = ftok("msgfile", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl - IPC_RMID");
        exit(1);
    }

    printf("Message queue removed successfully.\n");
    return 0;
}

/*
 ********************************************************
 OUTPUT
 
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0x410510ab 0          kirtinigam 644        0            0           

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ vim 29.c
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ gcc 29.c -o 29
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./29
Message queue removed successfully.
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages  
 ********************************************************
 */
