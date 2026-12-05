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
    char unk2C[0x34];
    unsigned long alphareg;
    unsigned long tex1;
    char unk70[0xF];
    unsigned char alpha;
    char unk80[0x10];
};

struct _SND_3D_SET;
int FinderBankPlay(int no, int unk1, int unk2, int unk3, _SND_3D_SET *set, int vol, int pitch);

struct CWrkVariableS
{
    short val;
    short spd;

    void Init(void) { val = 0; spd = 0; }
    void SetSpd(short s) { spd = s; }
};

struct CBlinkSwitchVariableS
{
    short val;
    unsigned short sw : 1;
    unsigned short flg : 1;

    void Init(void) { val = 0; sw = 0; flg = 1; }
    void On(void) { sw = 1; }
    void Off(void) { sw = 0; }
};

extern "C" {
void SndBufFadeStop(int id, int time);
}

void CBlinkSwitchVariableS_Work(CBlinkSwitchVariableS *b) __asm__("Work__t20CBlinkSwitchVariable5Zsi0i_128_i1i0");
void CWrkVariableS_Work(CWrkVariableS *w) __asm__("Work__t12CWrkVariable3Zsi0i_128_");

class CSPChance
{
public:
    unsigned int se_on : 1;
    unsigned int active : 1;
    struct
    {
        int id;
        void Play(void)
        {
            if (id == 0x300000)
            {
                id = FinderBankPlay(13, 1, 1, 0, 0, 0x3200, 0x1000);
            }
        }
        void Stop(int time)
        {
            SndBufFadeStop(id, time);
            id = 0x300000;
        }
    } se;
    CWrkVariableS wrk;
    CBlinkSwitchVariableS blink;

    void Init(void);
    void Release(void);
    void Set(int on);
    void SEEnable(void);
    void SEDisable(void);
    void Work(int flg);
    void Draw(int x, int y, int alpha);

};

extern SPRT_DAT n_finder_dat[];

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);


void CSPChance::Init(void)
{
    blink.Init();
    wrk.Init();
    active = 0;
    se_on = 1;
}

void CSPChance::Release(void)
{
    se.Stop(1);
}

void CSPChance::Set(int on)
{
    active = on;
    if (!on)
    {
        se.Stop(1);
    }
}

void CSPChance::SEEnable(void)
{
    se_on = 1;
}

void CSPChance::SEDisable(void)
{
    se_on = 0;
    se.Stop(1);
}

void CSPChance::Work(int flg)
{
    if (active)
    {
        if (flg && se_on)
        {
            se.Play();
        }
        else
        {
            se.Stop(1);
        }
        blink.On();
        wrk.SetSpd(0x80);
    }
    else
    {
        se.Stop(15);
        blink.Off();
        wrk.SetSpd(-8);
    }
    CBlinkSwitchVariableS_Work(&blink);
    CWrkVariableS_Work(&wrk);
}

void CSPChance::Draw(int x, int y, int alpha)
{
    DISP_SPRT ds;
    SPRT_DAT *sd = &n_finder_dat[31];
    float fx = x;
    float fy = y;
    int a;

    CopySprDToSpr(&ds, sd);
    ds.x += fx;
    ds.y += fy;
    ds.alphareg = 0x44;
    ds.tex1 = 0x10A000118;
    ds.alpha = alpha;
    DispSprD(&ds);

    a = (alpha * wrk.val) / 128;
    CopySprDToSpr(&ds, &sd[2]);
    ds.x += fx;
    ds.y += fy;
    ds.alpha = a;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    DispSprD(&ds);

    a = (alpha * blink.val) / 128;
    CopySprDToSpr(&ds, &sd[1]);
    ds.x += fx;
    ds.y += fy;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.alpha = a;
    DispSprD(&ds);
}
