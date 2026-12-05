#include "zero2.h"

struct EV_FLAG
{
    unsigned char state;
    unsigned char pad[3];
};

struct EV_WRK
{
    int unk0;
    int unk4;
    EV_FLAG flg[0x78B];
    unsigned char wait_flg;
    unsigned char pad[3];
};

struct BYTE4
{
    unsigned char b[4];
};

extern EV_WRK ev_wrk;
extern float D_00340110;

int Get4Byte(unsigned char *p);
void RotLimitChk(float *rot);
unsigned char *EvGetTblAddr(int tbl);
unsigned char *EvGetExeAddr(int tbl, int no);
void EvSetSubId(unsigned char *p, int *sub);

int GetEvState(int no)
{
    return ev_wrk.flg[no].state;
}

int GetEvWrkWaitFlg(void)
{
    return ev_wrk.wait_flg;
}

unsigned int EvBinChangeAddr4(unsigned char *base, unsigned char *p)
{
    return (unsigned int)(base + Get4Byte(p));
}

unsigned char *EvGetTblAddr(int tbl)
{
    unsigned char *base = (unsigned char *)0xD4EC00;

    if ((unsigned int)tbl < 7)
    {
        return (unsigned char *)EvBinChangeAddr4(base, base + tbl * 4);
    }
    return 0;
}

unsigned char *EvGetExeAddr(int tbl, int no)
{
    unsigned char *addr;

    if ((unsigned int)tbl < 7)
    {
        addr = EvGetTblAddr(tbl);
    }
    else
    {
        addr = 0;
    }
    if (addr)
    {
        return (unsigned char *)EvBinChangeAddr4((unsigned char *)0xD4EC00, addr + no * 4);
    }
    return 0;
}

int EvGetParentID(int no)
{
    unsigned char *p = EvGetExeAddr(5, no);
    int id = -1;

    if (Get4Byte(p) != -1)
    {
        do
        {
            id = Get4Byte(p);
            p += 4;
        } while (Get4Byte(p) != -1);
    }
    return id;
}

void EvSetSubId(unsigned char *p, int *sub)
{
    int i;
    int v;

    for (i = 0; i < 50; i++)
    {
        sub[i] = -1;
    }
    v = Get4Byte(p);
    p += 4;
    i = 0;
    if (v != -1)
    {
        do
        {
            *sub++ = v;
            v = Get4Byte(p);
            p += 4;
            i++;
        } while (v != -1 && i < 50);
    }
}

void EvGetSubId(int no, int *sub)
{
    EvSetSubId(EvGetExeAddr(6, no), sub);
}

unsigned char Get1Byte(unsigned char *p)
{
    unsigned char v;

    v = *p;
    return v;
}

unsigned short Get2Byte(unsigned char *p)
{
    union
    {
        unsigned short s;
        char b[2];
    } u;

    u.s = 0;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return u.s;
}

int Get4Byte(unsigned char *p)
{
    union
    {
        int w;
        BYTE4 b;
    } u;

    u.w = 0;
    u.b = *(BYTE4 *)p;
    return u.w;
}

float EvGetRot360(short rot)
{
    float r = (float)rot / 180.0f * D_00340110;

    RotLimitChk(&r);
    return r;
}
