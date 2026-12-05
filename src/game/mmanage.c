#include "zero2.h"

class OL_LOAD
{
public:
    int Req(int no);
    int IsReady(int no, int *addr);
    int Clear(int no);

private:
    char work[0x100];
};

class CFEneEntry
{
public:
    int Release(void);

private:
    char work[0x100];
};

struct SGDFILEHEADER;

extern OL_LOAD ol_load;
extern CFEneEntry fene_entry;

int PreloadedEneAllRelease(int no);
void EneAllRelease(void);
SGDFILEHEADER *Pk2GetAddr(unsigned int *addr, int no);
void sgdRemap(SGDFILEHEADER *sgd);
void motInitOneEnemyMdl(unsigned int *addr, unsigned int no);
SGDFILEHEADER *GetItemSgdAddr(int *addr);
void ModelMemoryFree(int no);

void ModelMemoryFree(int no)
{
    if (fene_entry.Release() == 0)
    {
        if (PreloadedEneAllRelease(no) == 0)
        {
            EneAllRelease();
        }
    }
}

SGDFILEHEADER *GetItemSgdAddr(int *addr)
{
    return Pk2GetAddr((unsigned int *)addr, 0);
}

int mmanageReqItemMdl(int no)
{
    return ol_load.Req(no + 0x76E);
}

int mmanageIsReadyItemMdl(int no, int *addr, int free)
{
    switch (ol_load.IsReady(no + 0x76E, addr))
    {
    case 1:
        return 1;
    case 3:
        sgdRemap(GetItemSgdAddr((int *)*addr));
        return 1;
    case 4:
        if (free)
        {
            ModelMemoryFree(-1);
        }
        return 0;
    }
    return 0;
}

int mmanageClearItemMdl(int no)
{
    return ol_load.Clear(no + 0x76E);
}

int mmanageReqMdl(int no)
{
    return ol_load.Req(no + 0xBE);
}

int mmanageIsReadyMdl(int no, int *addr, int free)
{
    switch (ol_load.IsReady(no + 0xBE, addr))
    {
    case 1:
        return 1;
    case 3:
        motInitOneEnemyMdl((unsigned int *)*addr, no);
        return 1;
    case 4:
        if (free)
        {
            ModelMemoryFree(-1);
        }
        return 0;
    }
    return 0;
}

int mmanageClearMdl(int no)
{
    return ol_load.Clear(no + 0xBE);
}

int mmanageReqAnm(int no)
{
    return ol_load.Req(no + 0x10D);
}

int mmanageIsReadyAnm(int no, int *addr, int free)
{
    switch (ol_load.IsReady(no + 0x10D, addr))
    {
    case 1:
        return 1;
    case 3:
        return 1;
    case 4:
        if (free)
        {
            ModelMemoryFree(-1);
        }
        return 0;
    }
    return 0;
}

int mmanageClearAnm(int no)
{
    return ol_load.Clear(no + 0x10D);
}
