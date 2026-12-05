#include "zero2.h"

extern "C" {
int sceMcSync(int mode, int *cmd, int *result);
}

int GetAccessMemoryCardFreeCluster(void);

int MemoryCardExeEndSync(int *result)
{
    return sceMcSync(1, 0, result);
}

int GetMemoryCardFreeSizeForBrowser(void)
{
    int size = GetAccessMemoryCardFreeCluster() - 2;

    if (size < 0)
    {
        size = 0;
    }
    return size;
}

int CalcMemoryCardDataCheckSum(char *data, int size)
{
    int i;
    int sum = 0;

    for (i = 0; i < size; i++)
    {
        sum += *data++;
    }
    return sum;
}

void SetMemoryCardDataCheckSum(char *data, int sum)
{
    int i;
    char *p = (char *)&sum;

    for (i = 0; i < 4; i++)
    {
        *data++ = *p++;
    }
}
