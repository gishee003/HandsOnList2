/*
 *****************************************************
Name: 5.c
Author: Kirti Nigam
Description : Write a program to print the system limitation of-
a. maximum length of the arguments to the exec family of functions.
b. maximum number of simultaneous process per user id.
c. number of clock ticks (jiffy) per second.
d. maximum number of open files
e. size of a page
f. total number of pages in the physical memory
g. number of currently available pages in the physical memory.
Date: 19th September 2025
 *******************************************************
 */

#include <stdio.h>
#include <unistd.h>
#include <errno.h>

int main(){
	long val ;

	val = sysconf(_SC_ARG_MAX);
	if(val==-1) perror("ARG_MAX");
	else printf("a. Max Length of arguments to exec: %ld\n",val);

	val = sysconf(_SC_CHILD_MAX);
        if(val==-1) perror("CHILD MAX");
        else printf("b. Max processes per user ID: %ld\n",val);

	val = sysconf(_SC_CLK_TCK);
        if(val==-1) perror("CLK_TCK");
        else printf("c. Clock ticks per second: %ld\n",val);

	val = sysconf(_SC_OPEN_MAX);
        if(val==-1) perror("OPEN_MAX");
        else printf("d. Max number of open files: %ld\n",val);

	val = sysconf(_SC_PAGESIZE);
        if(val==-1) perror("PAGESIZE");
        else printf("e. Page size (bytes): %ld\n",val);

	val = sysconf(_SC_PHYS_PAGES);
        if(val==-1) perror("PHYS_PAGES");
        else printf("f. Total physical pages: %ld\n",val);

	val = sysconf(_SC_AVPHYS_PAGES);
        if(val==-1) perror("AVPHYS_PAGES");
        else printf("g. Available physical pages: %ld\n",val);
	
	return 0;
}

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./5
a. Max Length of arguments to exec: 2097152
b. Max processes per user ID: 62025
c. Clock ticks per second: 100
d. Max number of open files: 1024
e. Page size (bytes): 4096
f. Total physical pages: 4009141
g. Available physical pages: 2492633

 ********************************************************
 */

	
