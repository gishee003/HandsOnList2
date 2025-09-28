<< "COMMENT"

/*
 *****************************************************
Name: 19a.c
Author: Kirti Nigam
Description : Create a FIFO file by
a. mknod command
Date: 21st September 2025
 *******************************************************
 */

COMMENT


#!/bin/bash

FIFO_NAME="my_fifo" 

if [[ -p $FIFO_NAME ]] ; then
	echo "FIFO $FIFO_NAME already exists."
else
	echo "Creating FIFO $FIFO_NAME ..." 
	mknod $FIFO_NAME p
	echo "FIFO $FIFO_NAME created."
fi

<< "COMMENT" 
 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./19a.sh
Creating FIFO my_fifo ...
FIFO my_fifo created.

 ********************************************************
 */

COMMENT
