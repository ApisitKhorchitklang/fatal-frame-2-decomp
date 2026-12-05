#include "zero2.h"

struct SPRT_DAT
{
    char work[0x20];
};

struct DISP_SPRT
{
    char unk0[0x60];
    unsigned long tex1;
    char unk68[0x14];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    char unk80[0x10];
};

struct PAD_DAT
{
    unsigned short *btn[8];
};

struct _SND_3D_SET;

extern PAD_DAT *paddat;
extern SPRT_DAT title_top[];

void SystemBankPlay(int bank, int no, int unk2, int unk3, _SND_3D_SET *set, int vol, int pitch);
void DispTitleZeroLogo(int x, int y, unsigned char alpha);
void DispTitleTecmoLogo(int x, int y, unsigned char alpha);
unsigned char GetTitleAnimRGB(void);
unsigned int GetTitleLogoTexAddr(void);
void PK2SendVram(unsigned int addr, int x, int y, int unk3);
void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);
void TitleTopPad(void);
void TitleTopPressStartDisp(unsigned char rgb);

void TitleTopMain(void)
{
    TitleTopPad();
}

void TitleTopPad(void)
{
    if (*paddat->btn[7] == 1 || *paddat->btn[0] == 1)
    {
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        SetNextGPhase((GPHASE_ID_ENUM)0x32);
    }
}

void TitleTopDispMain(int x, int y, unsigned char alpha)
{
    DispTitleZeroLogo(x, y, alpha);
    DispTitleTecmoLogo(x, y, alpha);
    TitleTopPressStartDisp(GetTitleAnimRGB());
}

void TitleTopPressStartDisp(unsigned char rgb)
{
    DISP_SPRT ds;

    PK2SendVram(GetTitleLogoTexAddr(), -1, -1, 0);
    CopySprDToSpr(&ds, &title_top[14]);
    ds.tex1 = 0x48;
    ds.r = rgb;
    ds.g = rgb;
    ds.b = rgb;
    DispSprD(&ds);
}
