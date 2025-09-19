/*
 *****************************************************
Name: 1ab.c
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
	static int count=0 ;
	count++;
	printf("Timer expired: 10 microseconds interval (count=%d)\n",count);
	if(count>=10){
		exit(0);
	}
}

int main(){
        struct itimerval timer ;

        signal(SIGALRM,timer_handler);

        timer.it_value.tv_sec = 0 ;
        timer.it_value.tv_usec = 10 ;

        timer.it_interval.tv_sec = 0;
        timer.it_interval.tv_usec = 10;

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

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./1ab
Timer expired: 10 microseconds interval (count=1)
Timer expired: 10 microseconds interval (count=2)
Timer expired: 10 microseconds interval (count=3)
Timer expired: 10 microseconds interval (count=4)
Timer expired: 10 microseconds interval (count=5)
Timer expired: 10 microseconds interval (count=6)
Timer expired: 10 microseconds interval (count=7)
Timer expired: 10 microseconds interval (count=8)
Timer expired: 10 microseconds interval (count=9)
Timer expired: 10 microseconds interval (count=10)

 ********************************************************
 */
