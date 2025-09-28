/*
 *****************************************************
Name: 3.c
Author: Kirti Nigam
Description : Write a program to set (any one) system resource limit. Use setrlimit system call.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <errno.h>

int main(){
	struct rlimit limit ;

	if(getrlimit(RLIMIT_NOFILE,&limit)==-1){
		perror("getrlimit");
		exit(1);
	}

	printf("Current limits for open files:\n");
	printf("Soft = %llu, Hard = %llu\n", 
			(unsigned long long) limit.rlim_cur,
			(unsigned long long) limit.rlim_max);

	limit.rlim_cur = 512 ;

	if(setrlimit(RLIMIT_NOFILE,&limit) == -1){
		perror("setrlimit");
		exit(1);
	}

	if(getrlimit(RLIMIT_NOFILE,&limit)==-1){
		perror("getrlimit");
		exit(1);
	}

	printf("\nUpdated limits for open files:\n");
	printf("Soft = %llu, Hard = %llu\n",
			(unsigned long long)limit.rlim_cur,
			(unsigned long long)limit.rlim_max);
	return 0;
}

 /*
 ********************************************************
 OUTPUT
 
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./3
Current limits for open files:
Soft = 1024, Hard = 1048576

Updated limits for open files:
Soft = 512, Hard = 1048576

 ********************************************************
 */

