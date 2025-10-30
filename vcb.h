#ifndef VCB_H
#define VCB_H

#include <stdint.h>
#include <time.h>

#define MAX_VOLUME_NAME 64

typedef struct{
    //times to represent when volume was create, mounted and written
    //time_t has an alignment of 8 bytes so are first in the struct
    time_t created;
    time_t lastMounted;
    time_t lastWritten;

    //integers aligned to every 4 bytes and are next

    //unsigned 32-bit integer for volume signature
    uint32_t signature;
    //unique ID of a volume
    int volumeID;
    //how many bytes in one block
    int blockSize;
    //total number of blocks in volume
    int totalBlocks;
    //location of free-space bitmap on disk
    int freeBlockStart;
    //location of root directory
    int rootDirLocation;
    //location of free space to write to
    //this would be after vcb, freespace bitmap and root
    int dataBlockStart;
    //number of blocks that are free
    int freeBlockCount;
    //number of blocks that are used
    int usedBlockCount;

    //this field is last because char has byte alignment of 1
    //name of this volume
    char volumeName[MAX_VOLUME_NAME];
}vcb;

//initialize fields for vcb
vcb initVCB(uint64_t totalBlocks, uint64_t blockSize, const char *volumeName);

#endif
