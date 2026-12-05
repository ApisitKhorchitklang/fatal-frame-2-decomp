#include "zero2.h"
/* lit4: D_003402A0 D_003402A4 D_003402A8 D_003402AC */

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
extern SPRT_DAT n_finder_dat[];

float PlayerGetNowHPPercentage(void);
void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

static inline float StepTo(float cur, float target, float max)
{
    float d = __builtin_fabsf(target - cur);

    if (max < d)
    {
        d = max;
    }
    return (cur < target) ? cur + d : cur - d;
}

static inline float ClampF(float v, float a, float b)
{
    if (a < v)
    {
        return a;
    }
    if (v < b)
    {
        return b;
    }
    return v;
}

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
    float h;
    int a = (alpha * wrk.val) / 128;

    now = PlayerGetNowHPPercentage();
    if (now != disp_hp_per)
    {
        disp = disp_hp_per;
        step = __builtin_fabsf(now - disp);
        step = (0.009999999776482582f < step) ? 0.009999999776482582f : step;
        v = (disp < now) ? disp + step : disp - step;
        disp_hp_per = ClampF(v, 1.0f, 0.0f);
    }

    sd = &n_finder_dat[131];
    h = 18.0f;
    fx = x;
    fy = y;

    CopySprDToSpr(&ds, sd);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x44;
    ds.alpha = a;
    DispSprD(&ds);

    bx = fx + 579.0f;
    CopySprDToSpr(&ds, &sd[1]);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x44;
    ds.alpha = a;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[-3]);
    fy += 389.0f;
    ds.alphareg = 0x44;
    ds.tex1 = 0x10A000118;
    ds.alpha = a;
    ds.x = bx;
    ds.y = fy;
    ds.scw = 1.0f;
    ds.crx = bx;
    ds.cry = fy;
    ds.sch = -h;
    DispSprD(&ds);

    h = disp_hp_per * h;
    CopySprDToSpr(&ds, &sd[-2]);
    fx += 581.0f;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.alpha = a;
    ds.y = fy;
    ds.scw = 1.0f;
    ds.crx = fx;
    ds.x = fx;
    ds.sch = -h;
    ds.cry = fy;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[-1]);
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.alpha = a;
    ds.scw = 1.0f;
    ds.sch = -h;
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
