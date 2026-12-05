#include "zero2.h"

int GetMemoryCardDirSizeCluster(int port);
int GetAccessMemoryCardFreeCluster(void);
int GetMemoryCardCheckDirSize(void);

int MemoryCardCheckEmpty(int port)
{
    int size = GetMemoryCardDirSizeCluster(port);

    return !(GetAccessMemoryCardFreeCluster() < size);
}

int MemoryCardCheckEmptyBroken(int port)
{
    int free = GetMemoryCardCheckDirSize();

    free += GetAccessMemoryCardFreeCluster();
    return !(free < GetMemoryCardDirSizeCluster(port));
}
