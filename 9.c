/*
 *****************************************************
Name: 9.c
Author: Kirti Nigam
Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal - Use signal system call.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main(){

	if(signal(SIGINT,SIG_IGN)==SIG_ERR){
		perror("signal-ignore failed");
		return 1;
	}

	printf("SIGINT is now ignored. Try pressing Ctrl+C (nothing will happen)...\n");
	sleep(5);

	if(signal(SIGINT,SIG_DFL)==SIG_ERR){
		perror("signal-reset failed");
		return 1;
	}

	printf("SIGINT reset to default. Press Ctrl+C again to terminate..\n");

	while(1){
		pause();
	}

	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./9
SIGINT is now ignored. Try pressing Ctrl+C (nothing will happen)...
^C^CSIGINT reset to default. Press Ctrl+C again to terminate..
^C

 ********************************************************
 */
