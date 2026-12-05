#include "zero2.h"

extern "C" {
int FileStreamStart(void);
int FileStreamRead(void *buf, int size, int flag);
int FileStreamIsAct(void);
int FileStreamStop(void);

extern int pss_block_read;

int MyStrStart(void)
{
    pss_block_read = 0;
    return FileStreamStart();
}

int MyStrRead(void *buf, int size)
{
    if (!pss_block_read)
    {
        FileStreamRead(buf, size, 0);
        pss_block_read = 1;
    }
    if (FileStreamIsAct())
    {
        return 0;
    }
    pss_block_read = 0;
    return size;
}

int MyStrStop(void)
{
    return FileStreamStop();
}
}
