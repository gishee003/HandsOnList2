/*
 *****************************************************
Name: 31b.c
Author: Kirti Nigam
Description :Write a program to create a semaphore and initialize value to the semaphore.
a. create a counting semaphore
Date: 23rd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    key_t key;
    int semid;
    union semun arg;

    key = ftok("semfile", 80);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    semid = semget(key, 1, 0666 | IPC_CREAT);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    arg.val = 5;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl - SETVAL");
        exit(1);
    }

    printf("Counting semaphore created and initialized to 5.\n");
    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ touch semfile
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./31b
Counting semaphore created and initialized to 5.

 ********************************************************
 */

