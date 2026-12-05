#include "zero2.h"

struct SPRT_DAT
{
    char work[0x20];
};

struct DISP_SPRT
{
    char unk0[0x60];
    unsigned long alphareg;
    char unk68[0x28];
};

struct PAD_STRUCT
{
    char unk0[0x186];
    unsigned short one;
};

struct PAD_DAT
{
    unsigned short *btn[8];
};

struct KEY_TBL
{
    unsigned short *key[16];
};

struct _SND_3D_SET;

extern PAD_STRUCT pad;
extern PAD_DAT *paddat;
extern KEY_TBL key_now;
extern signed char title_menu_ctrl;
extern SPRT_DAT title_top[];
extern float D_0034083C;

int GetPadAnalogRpt(int dir);
int SystemBankPlay(int no, int a, int b, int c, _SND_3D_SET *set, int vol, int pitch);
void MoveTitleMovieTimerRestart(void);
void DispTitleZeroLogo(int x, int y, unsigned char alpha);
void DispTitleTecmoLogo(int x, int y, unsigned char alpha);
unsigned char GetTitleAnimRGB(void);
unsigned int GetTitleLogoTexAddr(void);
void PK2SendVram(unsigned int addr, int a, int b, int c);
void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);
void DispTitleCursorL(float x, float y, unsigned char alpha, unsigned char rgb);
void DispTitleCursorR(float x, float y, unsigned char alpha, unsigned char rgb);

void TitleMenuPad(void);
void TitleMenuMovePhase(void);
void DispTitleMenuItem(int x, int y, unsigned char alpha);
void DispTitleMenuCursor(unsigned char rgb);

static inline void LoopAdd(signed char *p, int add, int max)
{
    *p = (*p + add) % max;
}

void TitleMenuCtrlInit(void)
{
    title_menu_ctrl = 0;
}

void TitleMenuMain(void)
{
    TitleMenuPad();
}

void TitleMenuPad(void)
{
    if ((pad.one & 0x8000) || GetPadAnalogRpt(2))
    {
        SystemBankPlay(0, 1, 0, 0, 0, 0x3200, 0x1000);
        LoopAdd(&title_menu_ctrl, 4, 5);
    }
    else if ((pad.one & 0x2000) || GetPadAnalogRpt(3))
    {
        SystemBankPlay(0, 1, 0, 0, 0, 0x3200, 0x1000);
        LoopAdd(&title_menu_ctrl, 1, 5);
    }
    else if (*paddat->btn[0] == 1)
    {
        TitleMenuMovePhase();
    }
    else if (*paddat->btn[1] == 1)
    {
        SystemBankPlay(1, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x31);
    }
    if (*key_now.key[4] | *key_now.key[5] | *key_now.key[6] | *key_now.key[7] | *key_now.key[8] | *key_now.key[9] |
        *key_now.key[10] | *key_now.key[11])
    {
        MoveTitleMovieTimerRestart();
    }
}

void TitleMenuMovePhase(void)
{
    switch (title_menu_ctrl)
    {
    case 0:
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x33);
        break;
    case 1:
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x34);
        break;
    case 2:
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x36);
        break;
    case 3:
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x37);
        break;
    case 4:
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x38);
        break;
    }
}

void TitleMenuDispMain(int x, int y, unsigned char alpha)
{
    DispTitleZeroLogo(0, 0, 0x80);
    DispTitleTecmoLogo(0, 0, 0x80);
    DispTitleMenuItem(x, y, alpha);
    DispTitleMenuCursor(GetTitleAnimRGB());
}

void DispTitleMenuItem(int x, int y, unsigned char alpha)
{
    static const int title_tbl[5][2] = {
        {16, -1},
        {18, -1},
        {17, -1},
        {19, 20},
        {15, -1},
    };
    DISP_SPRT ds;
    int i;
    int n;

    PK2SendVram(GetTitleLogoTexAddr(), -1, -1, 0);
    for (i = 0; i < 2; i++)
    {
        n = title_tbl[title_menu_ctrl][i];
        if (n != -1)
        {
            CopySprDToSpr(&ds, &title_top[n]);
            ds.alphareg = 0x48;
            DispSprD(&ds);
        }
    }
}

void DispTitleMenuCursor(unsigned char rgb)
{
    float y = D_0034083C;

    DispTitleCursorL(238.0f, y, 0x80, rgb);
    DispTitleCursorR(382.0f, y, 0x80, rgb);
}
