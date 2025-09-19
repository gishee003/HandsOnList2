/*
 *****************************************************
Name: 2.c
Author: Kirti Nigam
Description : Write a program to print the system resource limits. Use getrlimit system call.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <errno.h>

void print_limit(int resource, const char *name){
	struct rlimit limit ;

	if(getrlimit(resource,&limit)==0){
		printf("%-20s: Soft = ",name);

		if(limit.rlim_cur == RLIM_INFINITY)
			printf("Unlimited");
		else
			printf("%llu",(unsigned long long)limit.rlim_cur);
		
		printf(", Hard = ");
		if(limit.rlim_max == RLIM_INFINITY)
			printf("Unlimited\n");
		else
			printf("%llu\n",(unsigned long long)limit.rlim_max);
	}
	else{
		perror("getrlimit");
	}
}

int main(){
	printf("System Resource Limits: \n\n");

	print_limit(RLIMIT_CPU, "CPU time(sec)");
	print_limit(RLIMIT_FSIZE, "File size (bytes) ");
	print_limit(RLIMIT_DATA, "Data seg size") ;
	print_limit(RLIMIT_STACK, "Stack size");
	print_limit(RLIMIT_CORE, "Core file size");
	print_limit(RLIMIT_RSS, "Resident set size");
	print_limit(RLIMIT_NOFILE, "Open files");
	print_limit(RLIMIT_AS, "Address space");
	print_limit(RLIMIT_NPROC, "Processes");
	print_limit(RLIMIT_MEMLOCK, "Locked Memory");
	print_limit(RLIMIT_LOCKS, "File locks");

	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./2
System Resource Limits:

CPU time(sec)       : Soft = Unlimited, Hard = Unlimited
File size (bytes)   : Soft = Unlimited, Hard = Unlimited
Data seg size       : Soft = Unlimited, Hard = Unlimited
Stack size          : Soft = 8388608, Hard = Unlimited
Core file size      : Soft = 0, Hard = Unlimited
Resident set size   : Soft = Unlimited, Hard = Unlimited
Open files          : Soft = 1024, Hard = 1048576
Address space       : Soft = Unlimited, Hard = Unlimited
Processes           : Soft = 62025, Hard = 62025
Locked Memory       : Soft = 2052677632, Hard = 2052677632
File locks          : Soft = Unlimited, Hard = Unlimited

 ********************************************************
 */
