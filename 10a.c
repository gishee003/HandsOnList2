/*
 *****************************************************
Name: 10a.c
Author: Kirti Nigam
Description : Write a separate program using sigaction system call to catch the following signals.
a. SIGSEGV
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void handle_sigsegv(int signum){
	printf("Caught SIGSEGV (signal %d). Exiting safely.\n",signum);
	exit(1);
}

int main(){
	struct sigaction sa ;
	
	sa.sa_handler = handle_sigsegv ;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags=0;

	if(sigaction(SIGSEGV,&sa,NULL)==-1){
		perror("sigaction failed");
		return 1;
	}

	printf("Causing segmentation fault...\n");

	int *ptr = NULL ;
	*ptr=42;

	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./10
Causing segmentation fault...
Caught SIGSEGV (signal 11). Exiting safely.

 ********************************************************
 */
