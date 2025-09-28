/*
 *****************************************************
Name: 10b.c
Author: Kirti Nigam
Description : Write a separate program using sigaction system call to catch the following signals.
b. SIGINT
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handle_sigint(int signum){
	printf("\nCaught SIGINT (signal %d). You pressed Ctrl+C.\n",signum);
}

int main(){
	struct sigaction sa;

	sa.sa_handler = handle_sigint ;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0 ;

	if(sigaction(SIGINT,&sa,NULL)==-1){
		perror("sigaction failed");
		exit(1);
	}

	printf("Program running...press Ctrl+C to trigger SIGINT..\n"); 
	
	while(1){
		printf("Workin...n");
		sleep(2);
	}

	return 0;
}


