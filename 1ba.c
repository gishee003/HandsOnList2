/*
 *****************************************************
Name: 1ba.c
Author: Kirti Nigam
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
b. ITIMER_VIRTUAL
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

        signal(SIGVTALRM,timer_handler);

        timer.it_value.tv_sec = 10 ;
        timer.it_value.tv_usec = 0 ;

        timer.it_interval.tv_sec = 10;
        timer.it_interval.tv_usec = 0;

        if(setitimer(ITIMER_VIRTUAL,&timer,NULL)==-1){
                perror("Error setting timer");
                exit(1);
        }

        while(1){
                
        }
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./1ba
Timer expired: 10 seconds interval
Timer expired: 10 seconds interval
Timer expired: 10 seconds interval

 ********************************************************
 */
