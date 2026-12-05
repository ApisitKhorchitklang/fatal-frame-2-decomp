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

struct CWaitVariableS
{
    short cnt;

    void Set(short t) { if (cnt == 0) cnt = t; }
};

struct CBlinkVariableC
{
    char val;
    char spd;

    void Init(void) { val = 0; spd = 0; }
};

int CWaitVariableS_Work(CWaitVariableS *w) __asm__("Work__t13CWaitVariable1Zs");
void CBlinkVariableC_Blink(CBlinkVariableC *b, char frame) __asm__("Blink__t14CBlinkVariable3Zci0i_127_c");
void CBlinkVariableC_Work(CBlinkVariableC *b) __asm__("Work__t14CBlinkVariable3Zci0i_127_");

class CDamageDisp
{
public:
    CWaitVariableS wait;
    CBlinkVariableC blink;
    short num;
    int type;

    void Init(void);
    void Work(void);
    void Req(int num, int type, int time);
    void Draw(int x, int y, int alpha);
};

extern SPRT_DAT n_finder_dat[];

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);
void SetNumerousDisp(SPRT_DAT *sd, int num, int alpha, int digits, int x, int y, float scale, int unk7, int unk8);

void CDamageDisp::Init(void)
{
    wait.cnt = 0;
    blink.Init();
}

void CDamageDisp::Work(void)
{
    if (CWaitVariableS_Work(&wait))
    {
        CBlinkVariableC_Blink(&blink, 8);
    }
    CBlinkVariableC_Work(&blink);
}

void CDamageDisp::Req(int num, int type, int time)
{
    wait.Set(time);
    this->num = num;
    this->type = type;
}

void CDamageDisp::Draw(int x, int y, int alpha)
{
    DISP_SPRT ds;
    SPRT_DAT *sd = &n_finder_dat[75];
    int a = (alpha * blink.val) / 127;

    CopySprDToSpr(&ds, sd);
    ds.x += x;
    ds.y += y;
    ds.alpha = a;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    DispSprD(&ds);
    SetNumerousDisp(&sd[10], num, a, 11, x, y, 1.0f, 0, 1);
}
