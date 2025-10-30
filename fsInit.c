/**************************************************************
* Class::  CSC-415-03 Spring 2024
* Name::
* Student IDs::
* GitHub-Name::  ianayala01
* Group-Name::
* Project:: Basic File System
*
* File:: fsInit.c
*
* Description:: Main driver for file system assignment.
*
* This file is where you will start and initialize your system
*
**************************************************************/


#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <string.h>

#include "fsLow.h"
#include "mfs.h"
#include "vcb.h"


int initFileSystem (uint64_t numberOfBlocks, uint64_t blockSize)
	{
	printf ("Initializing File System with %ld blocks with a block size of %ld\n", numberOfBlocks, blockSize);
	/* TODO: Add any code you need to initialize your file system. */


    //allocate memory equal to block size
    void *blkBuf = calloc(1,blockSize);

    //read block 0 into the buffer since vcb should be there
    LBAread(blkBuf, 1, 0);

    //whatever is read into buffer must be treated as a vcb struct
    vcb *checkVCB = (vcb *)blkBuf;

    //check if the signature matches our vcb signature
    if(checkVCB->signature == 0x0DDB10B5){
        printf("Volume already formatted\n");//mostly for debugging
        //updating access time so I can compare in the hexdump
        checkVCB->lastWritten = time(NULL);
        //write new time into block 0
        LBAwrite(blkBuf, 1, 0);
        //free block buffer
        free(blkBuf);
        return 0;
    }
    //here for debugging purposes
    printf("No vcb found, formatting volume\n");

    //initicalize vcb in memory
    vcb volume = initVCB(numberOfBlocks, blockSize, "SampleVolume");

    //copy vcb data to the zero'd out buffer
    memcpy(blkBuf, &volume, sizeof(vcb));

    //write buffer to disk
    LBAwrite(blkBuf, 1, 0);
    //free the buffer
    free(blkBuf);
	return 0;
	}
	
	
void exitFileSystem ()
	{
	printf ("System exiting\n");
	}
