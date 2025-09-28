/*
 *****************************************************
Name: 12.c
Author: Kirti Nigam
Description : Write a program to create an orphan process. Use kill system call to send SIGKILL signal to the parent process from the child process.
Date: 20th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main(){
	pid_t pid ;

	pid = fork() ;

	if(pid<0){
		perror("fork failed");
		exit(1);
	}

	if(pid == 0){

		printf("Child: My PID is %d, Parent PID is %d\n",getpid(),getppid());

		printf("Child: Sending SIGKILL to parent (PID %d)\n", getppid());
		kill(getppid(),SIGKILL);

		sleep(2);

		printf("Child: Now my new parent PID is %d (should be 1 = init)\n", getppid());
		printf("Child: I am an orphan now!\n");

	}

	else{

		while(1){
			printf("Parent: My PID is %d. Waiting...\n",getpid());
			sleep(2);
		}
	}

	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./12
Parent: My PID is 12688. Waiting...
Child: My PID is 12689, Parent PID is 12688
Child: Sending SIGKILL to parent (PID 12688)
Killed
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ Child: Now my new parent PID is 2024 (should be 1 = init)
Child: I am an orphan now!

 ********************************************************
 */
