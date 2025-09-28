/*
 *****************************************************
Name: 32.c
Author: Kirti Nigam
Description : Write a program to implement semaphore to protect any critical section.
a. rewrite the ticket number creation program using semaphore
b. protect shared memory from concurrent write access
c. protect multiple pseudo resources ( may be two) using counting semaphore
d. remove the created semaphore
Date: 23rd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

#define SHM_SIZE 1024

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

struct sembuf sem_wait = {0, -1, 0};
struct sembuf sem_signal = {0, 1, 0};

struct sembuf count_wait = {0, -1, 0};
struct sembuf count_signal = {0, 1, 0};

key_t shm_key = 1234;
key_t sem_key = 5678;
key_t count_sem_key = 6789;

int main() {
    int shmid, semid, count_semid;
    char *data;

    shmid = shmget(shm_key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) { perror("shmget"); exit(1); }

    data = (char *)shmat(shmid, NULL, 0);
    if (data == (char *)-1) { perror("shmat"); exit(1); }

    int *ticket = (int *)data;
    *ticket = 0;

    semid = semget(sem_key, 1, 0666 | IPC_CREAT);
    if (semid == -1) { perror("semget"); exit(1); }

    union semun arg;
    arg.val = 1;
    if (semctl(semid, 0, SETVAL, arg) == -1) { perror("semctl"); exit(1); }

    count_semid = semget(count_sem_key, 1, 0666 | IPC_CREAT);
    if (count_semid == -1) { perror("semget count"); exit(1); }

    arg.val = 2;
    if (semctl(count_semid, 0, SETVAL, arg) == -1) { perror("semctl count"); exit(1); }

    printf("Starting ticket increment simulation with semaphore protection...\n");

    for (int i = 0; i < 5; i++) {
        if (fork() == 0) {
            semop(semid, &sem_wait, 1);
            (*ticket)++;
            printf("Process %d: ticket = %d\n", getpid(), *ticket);
            sleep(1);
            semop(semid, &sem_signal, 1);

            semop(count_semid, &count_wait, 1);
            printf("Process %d: using a resource\n", getpid());
            sleep(2);
            printf("Process %d: released a resource\n", getpid());
            semop(count_semid, &count_signal, 1);

            shmdt(data);
            exit(0);
        }
    }

    for (int i = 0; i < 5; i++) wait(NULL);

    shmdt(data);

    shmctl(shmid, IPC_RMID, NULL);

    semctl(semid, 0, IPC_RMID);
    semctl(count_semid, 0, IPC_RMID);

    printf("Shared memory and semaphores removed.\n");

    return 0;
}

/*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./32
Starting ticket increment simulation with semaphore protection...
Process 10936: ticket = 1
Process 10936: using a resource
Process 10937: ticket = 2
Process 10937: using a resource
Process 10938: ticket = 3
Process 10936: released a resource
Process 10938: using a resource
Process 10939: ticket = 4
Process 10937: released a resource
Process 10939: using a resource
Process 10940: ticket = 5
Process 10938: released a resource
Process 10940: using a resource
Process 10939: released a resource
Process 10940: released a resource
Shared memory and semaphores removed.

 ********************************************************
 */
