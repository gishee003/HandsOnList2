/*
 *****************************************************
Name: 27b.c
Author: Kirti Nigam
Description : Write a program to receive messages from the message queue.
b. with IPC_NOWAIT as a flag
Date: 22nd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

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

    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Trying to receive message of type 1 (non-blocking)...\n");

    if (msgrcv(msqid, &message, sizeof(message.msg_text), 1, IPC_NOWAIT) == -1) {
        if (errno == ENOMSG) {
            printf("No message available in queue.\n");
        } else {
            perror("msgrcv");
        }
        exit(0);
    }

    printf("Received message: %s\n", message.msg_text);

    return 0;
}


 /*
 ********************************************************
 OUTPUT

 ( Case 1 : If queue is empty )
 kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./27b
Trying to receive message of type 1 (non-blocking)...
No message available in queue.

( Case 2 : If a sender has already sent a message )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./26
Message sent to queue (ID = 0)

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./27b
Trying to receive message of type 1 (non-blocking)...
Received message: Hello, this is a test message!

 ********************************************************
 */
