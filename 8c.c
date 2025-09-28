/*
 *****************************************************
Name: 8c.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
c. SIGFPE
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void sigfpe_handler(int signum){
	printf("Caught SIGFPE (signal %d) : Arithmetic Error\n",signum);
	exit(1);
}

int main(){

	if(signal(SIGFPE, sigfpe_handler) == SIG_ERR){
		perror("signal");
		return 1;
	}

	printf("Program started. Intentionally causing divide by zero error\n");

	int x=5;
	int y=0;
	int z = x/y;

	printf("Result = %d\n",z);
	return 0;
}

 /*
 ********************************************************
 OUTPUT
 
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8c
Program started. Intentionally causing divide by zero error
Caught SIGFPE (signal 8) : Arithmetic Error

 ********************************************************
 */
