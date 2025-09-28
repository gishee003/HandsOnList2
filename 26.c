/*
 *****************************************************
Name: 26.c
Author: Kirti Nigam
Description : Write a program to send messages to the message queue. Check $ipcs -q
Date: 22nd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msqid;
    struct msg_buffer message;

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

    message.msg_type = 1;
    strcpy(message.msg_text, "Hello, this is a test message!");

    if (msgsnd(msqid, &message, sizeof(message.msg_text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    printf("Message sent to queue (ID = %d)\n", msqid);

    return 0;
}

/*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ gcc 26.c -o 26
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./26
Message sent to queue (ID = 0)
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x42050d55 0          kirtinigam 666        100          1

 ********************************************************
 */

