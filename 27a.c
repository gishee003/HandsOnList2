/*
 *****************************************************
Name: 27a.c
Author: Kirti Nigam
Description : Write a program to receive messages from the message queue.
a. with 0 as a flag
Date: 22nd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Message structure
struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msqid;
    struct msg_buffer message;

    // Generate the same key as the sender
    key = ftok(".", 'B');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Get the existing message queue
    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Waiting for message of type 1...\n");

    // Receive message of type 1, blocking
    if (msgrcv(msqid, &message, sizeof(message.msg_text), 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Received message: %s\n", message.msg_text);

    return 0;
}

 /*
 ********************************************************
 OUTPUT
 
 ( Terminal 1 )
 kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./27
Received message: Hello, this is a test message!

( Terminal 2 ) 
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./26
Message sent to queue (ID = 0)

 ********************************************************
 */
