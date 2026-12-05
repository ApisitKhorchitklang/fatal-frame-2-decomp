#include "zero2.h"

struct SPRT_DAT
{
    char unk0[0xC];
    unsigned short w;
    unsigned short h;
    char unk10[0x10];
};

struct DISP_SPRT
{
    char unk0[0x1C];
    float crx;
    float cry;
    float x;
    float y;
    unsigned int z;
    float scw;
    float sch;
    char unk38[0x40];
    unsigned int zbuf;
    char unk7C[3];
    unsigned char alpha;
    char unk80[0x10];
};

extern SPRT_DAT msg_box_tex[];

void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);
int DrawCmnLineTate(float x, float y, float len, unsigned char alpha, unsigned int z);
int DrawCmnLineYoko(float x, float y, float len, unsigned char alpha, unsigned int z);

int DrawCmnLine(float x, float y, float len, unsigned char type, unsigned char alpha, unsigned int z)
{
    if (type == 0)
    {
        return DrawCmnLineTate(x, y, len, alpha, z);
    }
    if (type == 1)
    {
        return DrawCmnLineYoko(x, y, len, alpha, z);
    }
}

int DrawCmnLineTate(float x, float y, float len, unsigned char alpha, unsigned int z)
{
    DISP_SPRT ds;
    SPRT_DAT *sd;
    float l = len - 90.0f;
    float sc = 1.0f;
    float ofs;
    unsigned int zz;

    if (l < 0.0f)
    {
        l = 0.0f;
    }
    else
    {
        sc = l / msg_box_tex[9].h;
    }
    sd = msg_box_tex;
    ofs = 45.0f;
    CopySprDToSpr(&ds, sd);
    ds.zbuf = z;
    zz = 0xFFFFF - (z & 0xFFFFF);
    ds.alpha = alpha;
    ds.z = zz;
    ds.x = x;
    ds.y = y;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[2]);
    ds.zbuf = z;
    ds.z = zz;
    ds.alpha = alpha;
    ds.x = x;
    ds.y = y + l + ofs;
    DispSprD(&ds);

    if (0.0f < l)
    {
        CopySprDToSpr(&ds, &sd[9]);
        ds.zbuf = z;
        ds.z = zz;
        ds.alpha = alpha;
        ds.scw = 1.0f;
        ds.sch = sc;
        ds.x = x;
        ds.y = y + ofs;
        ds.crx = x;
        ds.cry = y + ofs;
        DispSprD(&ds);
    }
}

int DrawCmnLineYoko(float x, float y, float len, unsigned char alpha, unsigned int z)
{
    DISP_SPRT ds;
    SPRT_DAT *sd;
    float l = len - 92.0f;
    float sc = 1.0f;
    float ofs;
    unsigned int zz;

    if (l < 0.0f)
    {
        l = 0.0f;
    }
    else
    {
        sc = l / msg_box_tex[8].w;
    }
    sd = &msg_box_tex[4];
    ofs = 46.0f;
    CopySprDToSpr(&ds, sd);
    ds.zbuf = z;
    zz = 0xFFFFF - (z & 0xFFFFF);
    ds.alpha = alpha;
    ds.z = zz;
    ds.x = x;
    ds.y = y;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &sd[1]);
    ds.zbuf = z;
    ds.z = zz;
    ds.alpha = alpha;
    ds.y = y;
    ds.x = x + l + ofs;
    DispSprD(&ds);

    if (0.0f < l)
    {
        CopySprDToSpr(&ds, &sd[4]);
        ds.zbuf = z;
        ds.z = zz;
        ds.alpha = alpha;
        ds.scw = sc;
        ds.sch = 1.0f;
        ds.x = x + ofs;
        ds.y = y;
        ds.crx = x + ofs;
        ds.cry = y;
        DispSprD(&ds);
    }
}
