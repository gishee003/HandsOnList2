/*
 *****************************************************
Name: 7.c
Author: Kirti Nigam
Description : Write a simple program to print the created thread ids.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <pthread.h>

void* thread_function(void* arg){
	printf("Thread created with ID: %lu\n", (unsigned long)pthread_self());
	return NULL;
}

int main(){
	pthread_t threads[3];

	for(int i=0 ; i<3 ; i++){
		if(pthread_create(&threads[i],NULL,thread_function,NULL)!=0){
			perror("Failed to create thread");
			return 1;
		}
	}

	for(int i=0 ; i<3 ; i++){
		pthread_join(threads[i],NULL);
	}

	printf("Main thread finished.\n");
	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./7
Thread created with ID: 125936433358528
Thread created with ID: 125936441751232
Thread created with ID: 125936424965824
Main thread finished.

 ********************************************************
 */

