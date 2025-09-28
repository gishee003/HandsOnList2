/*
 *****************************************************
Name: 6.c
Author: Kirti Nigam
Description : Write a simple program to create three threads.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* thread_function(void* arg){
	int thread_num = *(int*)arg;
	printf("Hello from Thread %d (Thread ID: %lu)\n",thread_num,pthread_self());
	return NULL;
}

int main(){
	pthread_t threads[3];
	int thread_nums[3];

	for(int i=0 ; i<3 ; i++){
		thread_nums[i] = i+1;
		if(pthread_create(&threads[i],NULL,thread_function,&thread_nums[i]) != 0){
			perror("Failed to create thread");
			return 1;
		}
	}

	for(int i=0 ; i<3 ; i++){
		pthread_join(threads[i],NULL);
	}

	printf("All threads finished.\n");
	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./6
Hello from Thread 2 (Thread ID: 130703266145984)
Hello from Thread 1 (Thread ID: 130703274538688)
Hello from Thread 3 (Thread ID: 130703257753280)
All threads finished.

 ********************************************************
 */
