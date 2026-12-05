#include "zero2.h"

struct SPRT_DAT
{
    char work[0x20];
};

struct DISP_SPRT
{
    char unk0[0x1C];
    float crx;
    float cry;
    float x;
    float y;
    char unk2C[4];
    float scw;
    float sch;
    char unk38[0x28];
    unsigned long alphareg;
    unsigned long tex1;
    char unk70[0xF];
    unsigned char alpha;
    char unk80[0x10];
};

struct CWrkVariableS
{
    short val;
    short spd;
};

struct CWaitVariableS
{
    short cnt;
};

int CWaitVariableS_Work(CWaitVariableS *w) __asm__("Work__t13CWaitVariable1Zs");
void CWrkVariableS_Work(CWrkVariableS *w) __asm__("Work__t12CWrkVariable3Zsi0i_128_");

class CHpBar
{
public:
    CWrkVariableS wrk;
    CWaitVariableS wait;

    void Draw(int x, int y, int alpha);
    void Work(void);
};

extern float disp_hp_per;
extern float D_003402A0;
extern float D_003402A4;
extern float D_003402A8;
extern float D_003402AC;
extern SPRT_DAT n_finder_dat[];

float PlayerGetNowHPPercentage(void);
void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

void SyncHpBar(void)
{
    disp_hp_per = PlayerGetNowHPPercentage();
}

void CHpBar::Draw(int x, int y, int alpha)
{
    DISP_SPRT ds;
    SPRT_DAT *sd;
    float now;
    float disp;
    float step;
    float v;
    float fx;
    float fy;
    float bx;
    float w;
    int a = (alpha * wrk.val) / 128;

    now = PlayerGetNowHPPercentage();
    disp = disp_hp_per;
    if (now != disp)
    {
        step = __builtin_fabsf(now - disp);
        step = (D_003402A0 < step) ? D_003402A0 : step;
        v = (disp < now) ? disp + step : disp - step;
        if (1.0f < v)
        {
            disp_hp_per = 1.0f;
        }
        else
        {
            disp_hp_per = (v < 0.0f) ? 0.0f : v;
        }
    }

    sd = &n_finder_dat[131];
    fx = x;
    fy = y;

    CopySprDToSpr(&ds, sd);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x44;
    ds.alpha = a;
    DispSprD(&ds);

    bx = fx + D_003402A4;
    CopySprDToSpr(&ds, &sd[1]);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x44;
    ds.alpha = a;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[-3]);
    fy += D_003402A8;
    ds.alphareg = 0x44;
    ds.tex1 = 0x10A000118;
    ds.alpha = a;
    ds.x = bx;
    ds.y = fy;
    ds.scw = 1.0f;
    ds.crx = bx;
    ds.cry = fy;
    ds.sch = -18.0f;
    DispSprD(&ds);

    w = disp_hp_per * 18.0f;
    CopySprDToSpr(&ds, &sd[-2]);
    fx += D_003402AC;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.alpha = a;
    ds.y = fy;
    ds.scw = 1.0f;
    ds.crx = fx;
    ds.x = fx;
    ds.sch = -w;
    ds.cry = fy;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[-1]);
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.alpha = a;
    ds.scw = 1.0f;
    ds.sch = -w;
    ds.crx = bx;
    ds.cry = fy;
    ds.x = bx;
    ds.y = fy;
    DispSprD(&ds);
}

void CHpBar::Work(void)
{
    if (CWaitVariableS_Work(&wait))
    {
        wrk.spd = -5;
    }
    CWrkVariableS_Work(&wrk);
}
