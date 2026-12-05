#include "zero2.h"

/* owns: data bss */

extern "C" {
void *memset(void *p, int c, unsigned int n);
void SndBankPlay(int bank, int no, int unk2, int unk3, int vol, int pitch, int unk6, struct _SND_3D_SET *set);
}

struct _SND_3D_SET
{
    float *pos;
    int unk4;
    int unk8;
};

struct ENE_MOT_WRK
{
    int type;
    short frame;
    short se;
};

struct ENE_MOT_CTRL
{
    short mot;
    short frame;
};

struct MOTION_WRK
{
    char unk0[0x74];
    int mot;
    int frame;
};

struct ENE_DAT
{
    char unk0[0x16];
    unsigned short chr_no;
};

struct ENE_WRK
{
    char unk0[0x194];
    unsigned char ene_no;
    char unk195[0xCB];
    float pos[4];
    char unk270[0x90];
    unsigned long sta;
    char unk308[0xC0];
    MOTION_WRK *mot_wrk;
    char unk3CC[0x14];
    ENE_DAT *dat;
    char unk3E4[8];
    int snd_bank;
    char unk3F0[0x80];
    unsigned char mot_stop;
};

ENE_MOT_WRK enemot_ch019anm002[] = {
    {6, 0, 8},
    {0, -1, 0},
};

ENE_MOT_WRK *enemot_ch019[18] = {
    0, enemot_ch019anm002, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0,
};

ENE_MOT_WRK enemot_ch021anm010[] = {
    {6, 86, 7},
    {6, 86, 8},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch021anm011[] = {
    {6, 62, 7},
    {6, 62, 8},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch021anm012[] = {
    {6, 51, 7},
    {6, 51, 8},
    {0, -1, 0},
};

ENE_MOT_WRK *enemot_ch021[14] = {
    0, 0, 0, 0,
    0, 0, enemot_ch021anm010, enemot_ch021anm011,
    enemot_ch021anm012, 0, 0, 0,
    0, 0,
};

ENE_MOT_WRK enemot_ch025anm016[] = {
    {1, 35, 0},
    {0, 55, 0},
    {0, -1, 0},
};

ENE_MOT_WRK *enemot_ch025[14] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    enemot_ch025anm016, 0,
};

ENE_MOT_WRK enemot_ch031anm000[] = {
    {6, 80, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm002[] = {
    {6, 56, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm014[] = {
    {6, 135, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm015[] = {
    {6, 81, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm016[] = {
    {6, 100, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm017[] = {
    {6, 150, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm018[] = {
    {6, 82, 7},
    {0, -1, 0},
};

ENE_MOT_WRK enemot_ch031anm019[] = {
    {6, 90, 7},
    {0, -1, 0},
};

ENE_MOT_WRK *enemot_ch031[16] = {
    enemot_ch031anm000, enemot_ch031anm002, 0, 0,
    0, 0, 0, 0,
    0, enemot_ch031anm014, enemot_ch031anm015, enemot_ch031anm016,
    enemot_ch031anm017, enemot_ch031anm018, enemot_ch031anm019, 0,
};

ENE_MOT_WRK **ene_mot_char_tbl[66] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, enemot_ch019, 0, enemot_ch021,
    0, 0, 0, enemot_ch025,
    0, 0, 0, 0,
    0, enemot_ch031, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0,
};

ENE_MOT_CTRL ene_mot_ctrl[12] __attribute__((section(".bss")));

void SetEneMotAttr(ENE_WRK *ew, ENE_MOT_WRK *mw);

void InitEneMotAlgCtrl(ENE_WRK *ew)
{
    ene_mot_ctrl[ew->ene_no].mot = -1;
    ene_mot_ctrl[ew->ene_no].frame = -1;
}

void EneMotAlgCtrl(ENE_WRK *ew)
{
    MOTION_WRK *mw;
    ENE_MOT_WRK **tbl;
    ENE_MOT_WRK *p;
    ENE_MOT_CTRL *ctrl;
    int mot;
    int frame;
    int prev;
    int chr;

    mw = ew->mot_wrk;
    if (ew->mot_stop)
    {
        return;
    }
    chr = ew->dat->chr_no;
    if (chr >= 63)
    {
        return;
    }
    tbl = ene_mot_char_tbl[chr];
    if (tbl == 0)
    {
        return;
    }
    mot = mw->mot;
    frame = mw->frame;
    p = tbl[mot];
    ctrl = &ene_mot_ctrl[ew->ene_no];
    prev = ctrl->frame;
    if (p)
    {
        if (frame < prev)
        {
            prev = -1;
        }
        while (p->frame != -1)
        {
            if (p->frame <= frame && prev < p->frame)
            {
                SetEneMotAttr(ew, p);
            }
            p++;
        }
    }
    ctrl->mot = mot;
    ctrl->frame = frame;
}

void ClearEneMotAttr(ENE_WRK *ew)
{
    ew->sta &= ~0x1000;
    ew->sta &= ~0x2000;
    ew->sta &= ~0x80000;
}

void SetEneMotAttr(ENE_WRK *ew, ENE_MOT_WRK *mw)
{
    _SND_3D_SET s;

    switch (mw->type)
    {
    case 0:
        ew->sta &= ~0x1000;
        break;
    case 1:
        ew->sta |= 0x1000;
        break;
    case 2:
        ew->sta &= ~0x2000;
        break;
    case 3:
        ew->sta |= 0x2000;
        break;
    case 4:
        ew->sta &= ~0x80000;
        break;
    case 5:
        ew->sta |= 0x80000;
        break;
    case 6:
        memset(&s, 0, sizeof(s));
        s.pos = ew->pos;
        SndBankPlay(ew->snd_bank, mw->se, 0, 0, 0x3200, 0x1000, 0, &s);
        break;
    }
}
