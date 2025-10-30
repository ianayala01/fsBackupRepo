#include "vcb.h"
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <stdio.h>

vcb initVCB(uint64_t totalBlocks, uint64_t blockSize, const char *volumeName){
    vcb volume;
    memset(&volume, 0, sizeof(vcb));

    //set ONE current time
    time_t currTime = time(NULL);

    //set each timestamp to the current time
    volume.created = currTime;
    volume.lastWritten = currTime;
    //formatting a drive doesn't necessarily mean it's mounted
    //update this time later when volume is mounted
    volume.lastMounted = 0;

    //setting the signature with a hex
    volume.signature = 0x0DDB10B5;
    //this may need to change if we want to support
    //additional volumes
    volume.volumeID = 1;

    //declaring offsets which will probably be updated in initFileSystem
    //block 0 will contain vcb, so bitmap is at block 1
    volume.freeBlockStart = 1;

    //placeholder-this will change to be after freeBlockStart
    volume.rootDirLocation = 0;
    //placeholder-will be after rootDirLocation
    volume.dataBlockStart = 0;

    //1 to include the vcb itself
    volume.usedBlockCount = 1;
    volume.freeBlockCount = totalBlocks - volume.usedBlockCount;

    //find bitmap and root offsets
    uint64_t bytesNeeded = (totalBlocks + 7) / 8;
    uint64_t bitmapBlocks = (bytesNeeded + (blockSize-1)) / blockSize;

    volume.totalBlocks = totalBlocks;
    volume.blockSize = blockSize;

    //set bitmap to block 1
    volume.freeBlockStart = 1;
    //set root directory to first block after bitmap
    volume.rootDirLocation = bitmapBlocks + 1;
    //first write-able data block is after root directory
    volume.dataBlockStart = volume.rootDirLocation + 1;
    //blocks used is equal to the index of the first free block
    //ex: block[0-6] are vcb, bitmap and root => block[7] is free & 7 blocks are used
    volume.usedBlockCount = volume.dataBlockStart;
    //subtract used blocks from total to find free block count
    volume.freeBlockCount = volume.totalBlocks - volume.usedBlockCount;

    //set volume name
    strncpy(volume.volumeName, volumeName, MAX_VOLUME_NAME);
    //null terminate the name
    volume.volumeName[MAX_VOLUME_NAME - 1]= '\0';

    //initFileSystem() will call LBAwrite() with the return volume
    return volume;
}
