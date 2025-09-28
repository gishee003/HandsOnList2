<< "COMMENT"

/*
 *****************************************************
Name: 19b.c
Author: Kirti Nigam
Description : Create a FIFO file by
b. mkfifo command
Date: 21st September 2025
 *******************************************************
 */

COMMENT

#!/bin/bash

FIFO_NAME="myfifo"

if [[ ! -p $FIFO_NAME ]]; then
    mkfifo "$FIFO_NAME"
    echo "FIFO $FIFO_NAME created."
else
    echo "FIFO $FIFO_NAME already exists."
fi


<< "COMMENT"

 /*
 ********************************************************
 OUTPUT

kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./19b.sh
FIFO myfifo created.

 ********************************************************
 */

COMMENT

