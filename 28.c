/*
 *****************************************************
Name: 28.c
Author: Kirti Nigam
Description : Write a program to change the exiting message queue permission. (use msqid_ds structure)
Date: 22nd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <errno.h>

int main() {
    key_t key;
    int msqid;
    struct msqid_ds buf;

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

    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl - IPC_STAT");
        exit(1);
    }

    printf("Current permissions: %o\n", buf.msg_perm.mode);

    buf.msg_perm.mode = 0644;

    if (msgctl(msqid, IPC_SET, &buf) == -1) {
        perror("msgctl - IPC_SET");
        exit(1);
    }

    printf("Permissions changed successfully.\n");

    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl - IPC_STAT");
        exit(1);
    }
    printf("New permissions: %o\n", buf.msg_perm.mode);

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

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./28
Current permissions: 666
Permissions changed successfully.
New permissions: 644

 ********************************************************
 */

