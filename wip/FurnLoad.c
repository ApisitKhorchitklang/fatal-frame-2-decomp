#include "zero2.h"

/* owns: data */

struct FURN_KEY
{
    char name[8];
    int label;
    int attr;
};

extern "C" {
int strlen(const char *s);
int strncmp(const char *a, const char *b, int n);
}

int FurnCtlGetID(char *name);
int FurnCtlGetType(char *name);
void FurnCtlGetMdoelName(char *dst, char *name);
void FurnCtlRegist(int no, char *name, char *addr, int attr, unsigned int size);
char *LoadReqGetAddr(int label, unsigned int addr, int *size);
void *RegDatGetStPtrStart(int id, int no);
void *RegDatGetNextStPtr(int id);
void CBuffInit(int num, int size);
void CBuffSetStr(char *str);
char *CBuffGetStr(int no);
int CBuffGetRegistNum(void);
void CBuffTerm(void);

FURN_KEY FurnTbl[16] = {
    {"f0", 0x306, 0},
    {"f1", 0x36A, 4},
    {"f2", 0x3CE, 0},
    {"f3", 0x432, 0},
    {"f4", 0x496, 0},
    {"f5", 0x4FA, 5},
    {"f6", 0x55E, 4},
    {"f7", 0x5C2, 0},
    {"f8", 0x626, 2},
    {"f9", 0x68A, 1},
    {"d0", 0x6EE, 3},
    {"d1", 0x6F9, 3},
    {"d2", 0x718, 3},
    {"d3", 0x739, 3},
    {"d4", 0x762, 3},
    {"d8", 0x763, 3},
};

FURN_KEY *FurnLoadGetKeyPtr(const char *name)
{
    FURN_KEY *p = FurnTbl;
    int i;

    for (i = 0; i < 16; i++, p++)
    {
        if (strncmp(name, p->name, strlen(p->name)) == 0)
        {
            return p;
        }
    }
    return 0;
}

int FurnLoadGetKeyLabel(const char *name)
{
    FURN_KEY *p = FurnLoadGetKeyPtr(name);

    int ret = -1;

    if (p)
    {
        ret = p->label;
    }
    return ret;
}

int FurnLoadGetAttr(char *name)
{
    FURN_KEY *p = FurnLoadGetKeyPtr(name);

    int ret = -1;

    if (p)
    {
        ret = p->attr;
    }
    return ret;
}

char *FurnLoadOne(const char *name, char *addr, int *size)
{
    int label = FurnLoadGetKeyLabel(name);
    int id;

    if (label >= 0)
    {
        id = FurnCtlGetID((char *)name);
        if (id >= 0)
        {
            addr = LoadReqGetAddr(label + id % 100, (unsigned int)addr, size);
        }
    }
    return addr;
}

void FurnLoadRegistDoor(void *p)
{
    char buf[0x30];
    char *name = (char *)p + 8;

    if (FurnCtlGetType(name))
    {
        FurnCtlGetMdoelName(buf, name);
        CBuffSetStr(buf);
    }
}

void FurnLoadRegistObj(void *p)
{
    char buf[0x30];
    char *name = (char *)p + 0xC;

    if (FurnCtlGetType(name))
    {
        FurnCtlGetMdoelName(buf, name);
        CBuffSetStr(buf);
    }
}

void FurnLoadRegistPut(void *p)
{
    char buf[0x30];
    char *name = (char *)p + 8;

    if (FurnCtlGetType(name))
    {
        FurnCtlGetMdoelName(buf, name);
        CBuffSetStr(buf);
    }
}

void FurnLoadCallFunc(int id, int no, void (*func)(void *))
{
    void *p = RegDatGetStPtrStart(id, no);

    goto next;
loop:
    func(p);
    p = RegDatGetNextStPtr(id);
next:
    if (p)
    {
        goto loop;
    }
}

char *FurnLoadRegID(int no, int id, char *addr)
{
    int i;
    char *name;
    char *next;

    CBuffInit(0x24, 0x200);
    FurnLoadCallFunc(id, 7, FurnLoadRegistDoor);
    FurnLoadCallFunc(id, 3, FurnLoadRegistObj);
    FurnLoadCallFunc(id, 0xB, FurnLoadRegistPut);
    for (i = 0; i < CBuffGetRegistNum(); i++)
    {
        name = CBuffGetStr(i);
        next = FurnLoadOne(name, addr, 0);
        if (next != addr)
        {
            FurnCtlRegist(no, name, addr, FurnLoadGetAttr(name), next - addr);
            addr = next;
        }
    }
    CBuffTerm();
    return addr;
}
