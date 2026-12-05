#include "zero2.h"

int GetMemoryCardAllFileNum(int no);
int GetMemoryCardCheckDirFileNum(void);
int GetMemoryCardDirSizeCluster(int no);
int GetMemoryCardCheckDirSize(void);
int CalcMemoryCardDataCheckSum(char *data, int size);
void MemoryCardPrint(char *fmt, ...);

int MemoryCardCheckDirBroken(int no)
{
    int ret = 0;

    if (GetMemoryCardAllFileNum(no) == GetMemoryCardCheckDirFileNum())
    {
        ret = GetMemoryCardDirSizeCluster(no) == GetMemoryCardCheckDirSize();
    }
    return ret;
}

int MemoryCardCheckFileBroken(void *data, int size)
{
    int i;
    int calc;
    int sum = 0;
    int n = size - 4;
    char *src = (char *)data;
    char *dst = (char *)&sum;
    int ret;

    src += n;
    calc = CalcMemoryCardDataCheckSum((char *)data, n);
    for (i = 0; i < 4; i++)
    {
        *dst++ = *src++;
    }
    MemoryCardPrint("load check sum %d data check sum %d\n", sum, calc);
    ret = calc == sum;
    if (calc == 0 && sum == -1)
    {
        ret = 1;
    }
    return ret;
}

int MemoryCardCheckNewFileLoad(void *data, int size)
{
    int i;
    int calc;
    int ret = 0;
    int sum = 0;
    int n = size - 4;
    char *src = (char *)data + n;
    char *dst = (char *)&sum;
    char *p;

    calc = CalcMemoryCardDataCheckSum((char *)data, n);
    for (i = 0; i < 4; i++)
    {
        *dst++ = *src++;
    }
    MemoryCardPrint("load check sum %d data check sum %d\n", sum, calc);
    p = (char *)data;
    if (calc == 0)
    {
        ret = sum == -1;
    }
    for (i = 0; i < n; i++, p++)
    {
        if (*p != 0)
        {
            ret = 0;
            break;
        }
    }
    return ret;
}
