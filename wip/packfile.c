#include "zero2.h"

unsigned int *PakAlign128(unsigned int *addr)
{
    unsigned int rem = (unsigned int)addr & 0xF;

    if (rem != 0)
    {
        addr = (unsigned int *)((unsigned int)addr - rem + 0x10);
    }
    return addr;
}

int GetNumInPak(void *pak)
{
    if (pak == 0)
    {
        return 0;
    }
    return *(int *)pak;
}

void *GetFileInPak(void *pak, int no)
{
    char *p = 0;
    int i;

    if (no < *(int *)pak)
    {
        p = (char *)pak + 0x10;
        for (i = 0; i < no; i++)
        {
            p = (char *)((int *)p + 4) + *(int *)p;
        }
        p += 0x10;
    }
    return p;
}

int GetFileSizeInPak(void *pak, int no)
{
    char *p;
    int i;
    int size;

    if (no < *(int *)pak)
    {
        p = (char *)pak + 0x10;
        for (i = 0; i < no; i++)
        {
            size = *(int *)p;
            p = (char *)((int *)p + 4) + size;
            if (i == no)
            {
                return size;
            }
        }
    }
    return 0;
}

unsigned int *GetPakTaleAddr(void *pak)
{
    char *p = (char *)pak + 0x10;
    int i;

    for (i = 0; i < *(int *)pak; i++)
    {
        p += *(int *)p + 0x10;
    }
    return PakAlign128((unsigned int *)(p + 0x10));
}

int Pk2GetNum(unsigned int *pk)
{
    if (pk == 0)
    {
        return 0;
    }
    return pk[0];
}

void *Pk2GetAddr(unsigned int *pk, int no)
{
    if (no < 0 || no >= Pk2GetNum(pk))
    {
        return 0;
    }
    return (char *)pk + pk[no + 4];
}
