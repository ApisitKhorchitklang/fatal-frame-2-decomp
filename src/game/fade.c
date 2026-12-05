#include "zero2.h"

/* owns: data */

extern "C" {
void *memset(void *p, int c, unsigned int n);
}

struct FADE_CTRL
{
    unsigned char mode;
    unsigned char alpha;
    unsigned char spd;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    char pad[6];
};

struct SQAR_DAT
{
    int w;
    int h;
    int x;
    int y;
    int pri;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char alpha;
};

struct DISP_SQAR
{
    char work[0x80];
};

FADE_CTRL fade_ctrl = {0};

void CopySqrDToSqr(DISP_SQAR *ds, SQAR_DAT *sd);
void DispSqrD(DISP_SQAR *ds);

void FadeCtrlInit(void)
{
    memset(&fade_ctrl, 0, sizeof(fade_ctrl));
    fade_ctrl.alpha = 0x80;
}

void FadeMain(void)
{
    DISP_SQAR ds;
    SQAR_DAT sd = {640, 448, 0, 0, 0, fade_ctrl.r, fade_ctrl.g, fade_ctrl.b, fade_ctrl.alpha};

    CopySqrDToSqr(&ds, &sd);
    switch (fade_ctrl.mode)
    {
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    case 1:
        fade_ctrl.alpha -= fade_ctrl.spd;
        if (fade_ctrl.alpha - fade_ctrl.spd <= 0)
        {
            fade_ctrl.alpha = 0;
            fade_ctrl.mode = 0;
        }
        break;
    case 3:
        fade_ctrl.alpha += fade_ctrl.spd;
        if (fade_ctrl.alpha >= 0x80)
        {
            fade_ctrl.mode = 0;
            fade_ctrl.alpha = 0x80;
        }
        break;
    }
    if (fade_ctrl.alpha != 0)
    {
        DispSqrD(&ds);
    }
}

int GetFadeState(void)
{
    return fade_ctrl.mode == 0;
}

void FadeInReq(unsigned char r, unsigned char g, unsigned char b, unsigned int time)
{
    fade_ctrl.alpha = 0x80;
    fade_ctrl.r = r;
    fade_ctrl.g = g;
    fade_ctrl.b = b;
    fade_ctrl.mode = 1;
    if (time == 0)
    {
        fade_ctrl.mode = 0;
        fade_ctrl.spd = 0;
        fade_ctrl.alpha = 0;
        return;
    }
    if (time > 0x80)
    {
        fade_ctrl.spd = 1;
        return;
    }
    fade_ctrl.spd = 0x80 / time;
}

void FadeOutReq(unsigned char r, unsigned char g, unsigned char b, unsigned int time)
{
    fade_ctrl.mode = 3;
    fade_ctrl.r = r;
    fade_ctrl.g = g;
    fade_ctrl.b = b;
    fade_ctrl.alpha = 0;
    if (time == 0)
    {
        fade_ctrl.mode = 0;
        fade_ctrl.spd = 0;
        fade_ctrl.alpha = 0x80;
        return;
    }
    if (time > 0x80)
    {
        fade_ctrl.spd = 1;
        return;
    }
    fade_ctrl.spd = 0x80 / time;
    fade_ctrl.alpha = 0x80 % time;
}
