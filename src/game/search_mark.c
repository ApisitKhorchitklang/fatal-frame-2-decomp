#include "zero2.h"

struct SPRT_DAT
{
    char work[0x20];
};

struct DISP_SPRT
{
    char unk0[0x14];
    float cx;
    float cy;
    float sx;
    float sy;
    float x;
    float y;
    char unk2C[0x4];
    float scw;
    float sch;
    float rot;
    char unk3C[0x24];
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

    void Init(void) { val = 0; spd = 0; }
};

void CWrkVariableS_Work(CWrkVariableS *w) __asm__("Work__t12CWrkVariable3Zsi0i_128_");

extern SPRT_DAT n_finder_dat[];

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

class CSearchMark
{
public:
    float rot;
    CWrkVariableS wrk;

    void Init(void);
    void Release(void);
    void Work(void);
    void FadeIn(void);
    void FadeOut(void);
    void SetRot(float r);
    void Draw(int x, int y, int alpha, float scale);
};

void CSearchMark::Init(void)
{
    wrk.Init();
}

void CSearchMark::Release(void)
{
}

void CSearchMark::Work(void)
{
    CWrkVariableS_Work(&wrk);
}

void CSearchMark::FadeIn(void)
{
    wrk.spd = 20;
}

void CSearchMark::FadeOut(void)
{
    wrk.spd = -20;
}

void CSearchMark::SetRot(float r)
{
    rot = r;
}

void CSearchMark::Draw(int x, int y, int alpha, float scale)
{
    DISP_SPRT ds;
    int max = 128;

    alpha = (alpha * wrk.val) / max;
    CopySprDToSpr(&ds, &n_finder_dat[96]);
    ds.scw = scale;
    ds.sch = scale;
    ds.alpha = alpha;
    ds.tex1 = 0x10A000118;
    ds.alphareg = 0x48;
    ds.x += x;
    ds.y += y;
    ds.rot = rot;
    ds.sx = ds.cx = x + 319;
    ds.sy = ds.cy = y + 225;
    DispSprD(&ds);
}
