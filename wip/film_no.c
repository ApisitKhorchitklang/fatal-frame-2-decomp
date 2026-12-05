#include "zero2.h"

struct SPRT_DAT
{
    char work[0x20];
};

struct DISP_SPRT
{
    char unk0[0x24];
    float x;
    float y;
    char unk2C[0x3C];
    unsigned long tex1;
    char unk70[0xF];
    unsigned char alpha;
    char unk80[0x10];
};

class CFilmNo
{
public:
    char val;
    unsigned char blink : 1;
    unsigned char sw : 1;

    void Work(void);
    void Init(void);
    void BlinkOn(void);
    void BlinkOff(void);
    void Draw(int num, int mode, int x, int y, int unk);
};

void CBlinkSwitchVariable_Work(CFilmNo *p) __asm__("Work__t20CBlinkSwitchVariable5Zci_70_i_90_i_15_i_40_");

extern SPRT_DAT n_finder_dat[];
extern const float D_00340134;

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);
void SetNumerousDisp(SPRT_DAT *sd, int num, int alpha, int digits, int x, int y, float scale, int unk7, int unk8);

void CFilmNo::Work(void)
{
    CBlinkSwitchVariable_Work(this);
}

void CFilmNo::Init(void)
{
    val = 40;
    blink = 0;
    sw = 1;
}

void CFilmNo::BlinkOn(void)
{
    blink = 1;
}

void CFilmNo::BlinkOff(void)
{
    blink = 0;
}

void CFilmNo::Draw(int num, int mode, int x, int y, int unk)
{
    DISP_SPRT ds;
    DISP_SPRT ds2;
    DISP_SPRT ds3;
    SPRT_DAT *sd;
    int alpha;

    if (num >= 100)
    {
        num = 99;
    }
    alpha = (val * 128) / 100;
    if (mode == 7)
    {
        CopySprDToSpr(&ds, &n_finder_dat[121]);
        ds.x += x;
        ds.y += y;
        ds.tex1 = 0x10A000118;
        ds.alpha = alpha;
        DispSprD(&ds);
        ds.x += 13.0f;
        ds.y += 0.0f;
        DispSprD(&ds);
    }
    else
    {
        SetNumerousDisp(&n_finder_dat[41], num, alpha, 13, x + 0x244, y + 0x1D, 1.0f, 0, 0);
    }
    sd = &n_finder_dat[40];
    CopySprDToSpr(&ds2, sd);
    ds2.x += x;
    ds2.y += y;
    ds2.tex1 = 0x10A000118;
    ds2.alpha = alpha;
    DispSprD(&ds2);
    if (mode == 0)
    {
        CopySprDToSpr(&ds3, &sd[80]);
        ds3.x += x;
        ds3.y += y;
        ds3.tex1 = 0x10A000118;
        ds3.alpha = alpha;
        DispSprD(&ds3);
    }
    else
    {
        SetNumerousDisp(&sd[1], mode, alpha, 6, x + 0x220, y + 0x22, D_00340134, 2, 0);
    }
}
