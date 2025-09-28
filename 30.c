/*
 *****************************************************
Name: 30.c
Author: Kirti Nigam
Description : Write a program to create a shared memory.
a. write some data to the shared memory
b. attach with O_RDONLY and check whether you are able to overwrite.
c. detach the shared memory
d. remove the shared memory
Date: 23rd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_SIZE 1024 

int main() {
    key_t key;
    int shmid;
    char *data;

    key = ftok("shmfile", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }
    printf("Shared memory created with id: %d\n", shmid);

    data = (char *)shmat(shmid, NULL, 0);
    if (data == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    strcpy(data, "Hello from shared memory!");
    printf("Data written: %s\n", data);

    if (shmdt(data) == -1) {
        perror("shmdt");
        exit(1);
    }

    data = (char *)shmat(shmid, NULL, SHM_RDONLY);
    if (data == (char *)-1) {
        perror("shmat read-only");
        exit(1);
    }

    printf("Data read in O_RDONLY: %s\n", data);

    printf("Attempting to overwrite in READ-ONLY mode...\n");
 
    if (shmdt(data) == -1) {
        perror("shmdt");
        exit(1);
    }

    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl - IPC_RMID");
        exit(1);
    }
    printf("Shared memory removed.\n");

    return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ touch shmfile
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./30
Shared memory created with id: 0
Data written: Hello from shared memory!
Data read in O_RDONLY: Hello from shared memory!
Attempting to overwrite in READ-ONLY mode...
Shared memory removed.

 ********************************************************
 */

