#include "zero2.h"

struct SPRT_DAT
{
    char work[0x20];
};

struct DISP_SPRT
{
    unsigned int flag;
    char unk4[0x10];
    float cx;
    float cy;
    char unk1C[0x8];
    float x;
    float y;
    char unk2C[0xC];
    float rot;
    char unk3C[0x24];
    unsigned long alphareg;
    unsigned long tex1;
    char unk70[0xC];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char alpha;
    char unk80[0x10];
};

struct CWrkVariableS
{
    short val;
    short spd;

    void Init(void) { val = 0x80; spd = 0; }
};

struct CBlinkSwitchVariableC
{
    char val;
    unsigned char flags;

    void Init(char v) { val = v; flags |= 3; }
};

extern "C" {
void *memset(void *p, int c, unsigned int n);
}

void CWrkVariableS_Work(CWrkVariableS *w) __asm__("Work__t12CWrkVariable3Zsi0i_128_");
void BlinkCore1_Work(CBlinkSwitchVariableC *b) __asm__("Work__t20CBlinkSwitchVariable5Zci_90_i_118_i6i_90_");
void BlinkCore2_Work(CBlinkSwitchVariableC *b) __asm__("Work__t20CBlinkSwitchVariable5Zci_90_i_112_i_11_i_90_");
void BlinkWhole1_Work(CBlinkSwitchVariableC *b) __asm__("Work__t20CBlinkSwitchVariable5Zci_90_i_116_i_13_i_90_");
void BlinkWhole2_Work(CBlinkSwitchVariableC *b) __asm__("Work__t20CBlinkSwitchVariable5Zci_75_i_112_i_17_i_75_");

extern CBlinkSwitchVariableC mBlinkAlphaCore1;
extern CBlinkSwitchVariableC mBlinkAlphaCore2;
extern CBlinkSwitchVariableC mBlinkAlphaWhole1;
extern CBlinkSwitchVariableC mBlinkAlphaWhole2;

extern SPRT_DAT n_finder_dat[];

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

class CFilament
{
public:
    char unk0[0x14];
    CWrkVariableS wrk;
    float rate;
    int unk1C;
    int lock;
    int unk24;
    float hint;
    float autoval;
    float battle;
    unsigned int rt_mode : 1;
    char unk38[0xC];
    float rt_val;
    char unk48[0x4];

    void RTModeOn(int a, int b);
    void RTModeOff(void);
    void SetSave(MC_SAVE_DATA *s);
    void Init(void);
    void FrameReset(void);
    void DrawLock(void);
    void DrawUnlock(void);
    void FadeIn(void);
    void FadeOut(void);
    void SetBattle(float f);
    void SetHint(float f);
    void SetAuto(float f);
    void Work(void);
    void Draw(int x, int y, int alpha, int rot);
};

void CFilament::RTModeOn(int a, int b)
{
}

void CFilament::RTModeOff(void)
{
}

void CFilament::SetSave(MC_SAVE_DATA *s)
{
    s->addr = &lock;
    s->size = 4;
}

void CFilament::Init(void)
{
    memset(this, 0, 0x14);
    memset(unk38, 0, 0x14);
    lock = 0;
    wrk.Init();
    mBlinkAlphaCore1.Init(90);
    mBlinkAlphaCore2.Init(90);
    mBlinkAlphaWhole1.Init(90);
    mBlinkAlphaWhole2.Init(75);
    FrameReset();
    rt_mode = 0;
}

void CFilament::FrameReset(void)
{
    hint = autoval = battle = 0.0f;
}

void CFilament::DrawLock(void)
{
    lock++;
}

void CFilament::DrawUnlock(void)
{
    lock--;
}

void CFilament::FadeIn(void)
{
    wrk.spd = 16;
}

void CFilament::FadeOut(void)
{
    wrk.spd = -16;
}

void CFilament::SetBattle(float f)
{
    battle = f;
}

void CFilament::SetHint(float f)
{
    hint = f;
}

void CFilament::SetAuto(float f)
{
    autoval = f;
}

void CFilament::Work(void)
{
    CWrkVariableS_Work(&wrk);
    BlinkCore1_Work(&mBlinkAlphaCore1);
    BlinkCore2_Work(&mBlinkAlphaCore2);
    BlinkWhole1_Work(&mBlinkAlphaWhole1);
    BlinkWhole2_Work(&mBlinkAlphaWhole2);
}

void CFilament::Draw(int x, int y, int alpha, int rot)
{
    DISP_SPRT ds;
    SPRT_DAT *sd;
    int core = 0x7E;
    int whole = 0x7F;
    int g, b;
    float fx, fy;
    float px, py;

    if (lock)
    {
        return;
    }
    alpha = (wrk.val * alpha) / 128;
    if (rt_mode)
    {
        g = 0xFF;
        b = 0;
        rate = rt_val / 100.0f;
    }
    else
    {
        if (battle != 0.0f)
        {
            rate = battle;
        }
        else if (autoval != 0.0f)
        {
            rate = autoval;
            whole = 0x7D;
            core = 0x7C;
        }
        else if (hint != 0.0f)
        {
            rate = hint;
            whole = 0x7D;
            core = 0x7C;
        }
        else
        {
            rate = 0.0f;
        }
        g = 0x80;
        b = 0x80;
    }
    sd = &n_finder_dat[123];
    fx = x;
    fy = y;
    CopySprDToSpr(&ds, sd);
    ds.alphareg = 0x44;
    ds.tex1 = 0x10A000118;
    px = ds.x + fx;
    py = ds.y + fy;
    ds.alpha = alpha;
    ds.x = px;
    ds.y = py;
    if (rot)
    {
        ds.flag |= 2;
        ds.cx = px;
        ds.rot = -90.0f;
        ds.cy = py;
    }
    DispSprD(&ds);

    sd -= 123;
    alpha = alpha * rate;
    CopySprDToSpr(&ds, &sd[core]);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.r = 0x80;
    ds.g = g;
    ds.b = b;
    ds.alpha = ((alpha * (mBlinkAlphaCore1.val + 0x73)) / 256 * (mBlinkAlphaCore2.val + 0x73)) / 256;
    if (rot)
    {
        ds.flag |= 2;
        ds.cx = px;
        ds.rot = -90.0f;
        ds.cy = py;
    }
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[whole]);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.r = 0x80;
    ds.g = g;
    ds.b = b;
    ds.alpha = ((alpha * (mBlinkAlphaWhole1.val + 0x73)) / 256 * (mBlinkAlphaWhole2.val + 0x73)) / 256;
    if (rot)
    {
        ds.flag |= 2;
        ds.cx = px;
        ds.rot = -90.0f;
        ds.cy = py;
    }
    DispSprD(&ds);
}

/*
 * Notes: the original keeps alphareg 0x48 in a saved register and reloads
 * ds.r = 0x80 as a literal each time; it also keeps the sprite pointer and
 * subtracts 0xF60 (try &sd[core - 123]). The auto/hint branch layout still differs.
 */
