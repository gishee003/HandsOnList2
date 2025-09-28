/*
 *****************************************************
Name: 8b.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
b. SIGINT
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void sigint_handler(int signum){
	printf("\nCaught SIGINT (signal %d). You pressed Ctrl+C!\n",signum);
	printf("Exiting gracefully...\n");
	_exit(0);
}

int main(){

	if(signal(SIGINT,sigint_handler)==SIG_ERR){
		perror("signal");
		return 1;
	}

	printf("Program is running. Press Ctrl+C to trigger SIGINT.\n");

	while(1){
		printf("Working...\n");
		sleep(2);
	}

	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8
Program is running. Press Ctrl+C to trigger SIGINT.
Working...
Working...
^C
Caught SIGINT (signal 2). You pressed Ctrl+C!
Exiting gracefully...

 ********************************************************
 */
