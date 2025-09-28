/*
 *****************************************************
Name: 8a.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
a. SIGSEGV
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void sigsegv_handler(int signum){
	printf("Caught signal SIGSEGV (%d): Segmentation Fault!\n",signum);
	exit(1);
}

int main(){
	if(signal(SIGSEGV,sigsegv_handler)==SIG_ERR){
		perror("Signal");
		return 1;
	}

	printf("Program started. Intentionally causing segmentation fault...\n");

	int *ptr = NULL ;
	*ptr = 42 ;

	printf("This line will not be executed");
	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8
Program started. Intentionally causing segmentation fault...
Caught signal SIGSEGV (11): Segmentation Fault!

 ********************************************************
 */
