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
    unsigned int z;
    char unk30[0x48];
    unsigned int zbuf;
    char unk7C[3];
    unsigned char alpha;
    char unk80[0x10];
};

extern SPRT_DAT caption_tex[];

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

void DrawCmnCaption(unsigned char no, float x, float y, unsigned char alpha, unsigned int z)
{
    DISP_SPRT ds;

    if (no == 0)
    {
        CopySprDToSpr(&ds, &caption_tex[3]);
        ds.x = x;
        ds.y = y;
        ds.alpha = alpha;
        ds.z = 0xFFFFF - (z & 0xFFFFF);
        ds.zbuf = z;
        DispSprD(&ds);
    }
    else
    {
        CopySprDToSpr(&ds, &caption_tex[no]);
        ds.zbuf = z;
        ds.alpha = alpha;
        ds.x = x;
        ds.y = y;
        ds.z = 0xFFFFF - (z & 0xFFFFF);
        DispSprD(&ds);
    }
}
