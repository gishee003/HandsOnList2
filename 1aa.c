/*
 *****************************************************
Name: 1aa.c
Author: Kirti Nigam
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
a. ITIMER_REAL
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

void timer_handler(int sig){
	printf("Timer expired: 10 seconds interval\n");
}

int main(){
	struct itimerval timer ;

	signal(SIGALRM,timer_handler);

	timer.it_value.tv_sec = 10 ;
	timer.it_value.tv_usec = 0 ;

	timer.it_interval.tv_sec = 10;
	timer.it_interval.tv_usec = 0;

	if(setitimer(ITIMER_REAL,&timer,NULL)==-1){
		perror("Error setting timer");
		exit(1);
	}
	
	while(1){
		pause();
	}
}

/*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./1aa
Timer expired: 10 seconds interval

 ********************************************************
 */
