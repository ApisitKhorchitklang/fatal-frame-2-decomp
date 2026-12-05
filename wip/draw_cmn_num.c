#include "zero2.h"

struct SPRT_DAT
{
    char unk0[0xC];
    unsigned short w;
    char unkE[0x12];
};

struct DISP_SPRT
{
    char unk0[0x24];
    float x;
    float y;
    unsigned int z;
    char unk30[0x48];
    unsigned int zbuf;
    char unk7C[3];
    unsigned char alpha;
    char unk80[0x10];
};

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);
void DrawCmnNumberTex_One(int no, SPRT_DAT *tex, int x, int y, unsigned char alpha, int z);

void DrawCmnNumberTex(int num, int digits, SPRT_DAT *tex, int x, int y, unsigned char alpha, int z,
                      unsigned char zero_fill)
{
    int i;
    int div = 1;
    int q;
    int d;
    int draw = zero_fill == div;
    int w = tex->w;

    for (; digits > 0; digits--, x += w, div = 1)
    {
        for (i = 0; i < digits - 1; i++)
        {
            div *= 10;
        }
        q = num / div;
        if (q != 0)
        {
            draw = 1;
        }
        if (zero_fill == 0 && num == 0 && digits == 1)
        {
            draw = 1;
        }
        if (digits == 1)
        {
            d = num % 10;
        }
        else
        {
            d = q % 10;
        }
        if (draw == 1)
        {
            DrawCmnNumberTex_One(d, tex, x, y, alpha, z);
        }
    }
}

void DrawCmnNumberTex_One(int no, SPRT_DAT *tex, int x, int y, unsigned char alpha, int z)
{
    DISP_SPRT ds;

    CopySprDToSpr(&ds, &tex[no]);
    ds.alpha = alpha;
    ds.zbuf = z;
    ds.x = x;
    ds.y = y;
    ds.z = 0xFFFFF - (z & 0xFFFFF);
    DispSprD(&ds);
}
