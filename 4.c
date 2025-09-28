/*
 *****************************************************
Name: 4.c
Author: Kirti Nigam
Description : Write a program to measure how much time is taken to execute 100 getppid() system call. Use time stamp counter.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <unistd.h>
#include <x86intrin.h>

int main(){
	unsigned long long start, end ;
	int i ;
	
	start = __rdtsc() ;

	for(i=1 ; i<=100 ; i++){
		getppid();
	}

	end = __rdtsc() ;
	
	unsigned long long total_cycles = end-start ;
	double avg_cycles = (double)total_cycles / 100.0 ;

	printf("Total cycles for 100 getppid() calls: %llu\n",total_cycles);
	printf("Average cycles per call: %.2f\n",avg_cycles);

	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./4
Total cycles for 100 getppid() calls: 114599
Average cycles per call: 1145.99

 ********************************************************
 */

