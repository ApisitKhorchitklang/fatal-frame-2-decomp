#include "zero2.h"

extern "C" {
int sceMcInit(void);
int sceMcSync(int mode, int *cmd, int *result);
}

void MemoryCardSoftResetLock(void);
void MemoryCardSoftResetUnlock(void);
void MemoryCardInfoCtrlInit(void);
void MemoryCardPlayDataHeadInit(void);
void LiberateMemoryCardIconDataMem(void);

void MemoryCardInit(void)
{
    sceMcInit();
}

void MemoryCardExeInit(void)
{
    MemoryCardSoftResetLock();
    MemoryCardInfoCtrlInit();
    MemoryCardPlayDataHeadInit();
}

void MemoryCardEnd(void)
{
    LiberateMemoryCardIconDataMem();
    sceMcSync(0, 0, 0);
    MemoryCardSoftResetUnlock();
}
