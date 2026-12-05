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

struct CWaitVariableS
{
    short cnt;

    void Set(short t) { if (cnt == 0) cnt = t; }
};

struct CBlinkVariableC
{
    char val;
    char spd;

    void Init(void) { val = 50; spd = 0; }
};

int CWaitVariableS_Work(CWaitVariableS *w) __asm__("Work__t13CWaitVariable1Zs");
void CBlinkVariableC_Blink(CBlinkVariableC *b, char frame) __asm__("Blink__t14CBlinkVariable3Zci_50_i_127_c");
void CBlinkVariableC_Work(CBlinkVariableC *b) __asm__("Work__t14CBlinkVariable3Zci_50_i_127_");

class CPhotoCharger
{
public:
    CWaitVariableS wait;
    CBlinkVariableC blink;
    short max;
    unsigned short ready;

    void Work(int se);
    void Reset(int max);
    int IsReady(void);
    void Draw(int x, int y, int alpha);
};

extern SPRT_DAT n_finder_dat[];

int FinderBankPlay(int no, int unk1, int unk2, int unk3, _SND_3D_SET *set, int vol, int pitch);
void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

void CPhotoCharger::Work(int se)
{
    if (se && wait.cnt == max - 3)
    {
        FinderBankPlay(10, 1, 0, 0, 0, 0x3200, 0x1000);
    }
    if (CWaitVariableS_Work(&wait))
    {
        CBlinkVariableC_Blink(&blink, 15);
        ready = 1;
    }
    CBlinkVariableC_Work(&blink);
}

void CPhotoCharger::Reset(int max)
{
    this->max = max;
    ready = 0;
    blink.Init();
    wait.Set(this->max);
}

int CPhotoCharger::IsReady(void)
{
    return ready;
}

void CPhotoCharger::Draw(int x, int y, int alpha)
{
    DISP_SPRT ds;
    int n = ((max - wait.cnt) * 16) / max;
    int a = (alpha * blink.val) / 128;

    int i;

    for (i = 0; i < n; i++)
    {
        CopySprDToSpr(&ds, &n_finder_dat[39]);
        ds.x += x - i * 5;
        ds.y += y;
        ds.tex1 = 0x10A000118;
        ds.alphareg = 0x48;
        ds.alpha = a;
        DispSprD(&ds);
    }
}
