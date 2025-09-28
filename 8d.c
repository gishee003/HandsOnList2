/*
 *****************************************************
Name: 8d.c
Author: Kirti Nigam
Description : Write a separate program using signal system call to catch the following signals.
d. SIGALRM (use alarm system call)
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

void sigalrm_handler(int signum){
	printf("Caught SIGALRM (signal %d): Alarm triggered\n",signum);
	exit(0);
}

int main(){

	if(signal(SIGALRM,sigalrm_handler)==SIG_ERR){
		perror("signal");
		return 1;
	}

	printf("Setting alarm for 5 seconds ...\n");
	alarm(5);

	printf("Waiting for alarm..\n");

	while(1){
		pause();
	}
	
	return 0;

}

 /*
 ********************************************************
 OUTPUT

 kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./8d
Setting alarm for 5 seconds ...
Waiting for alarm..
Caught SIGALRM (signal 14): Alarm triggered

 ********************************************************
 */
