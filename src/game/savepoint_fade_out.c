#include "zero2.h"

extern int save_point_fade_timer;

unsigned char Zero2Anim2D_FadeOutAnimCtrl(int *timer, short frames);
void SavePoint_BlackBgDisp(unsigned char alpha);

void SavePointFadeOutInit(void)
{
    save_point_fade_timer = 0;
}

void SavePointFadeOutDispMain(void)
{
    SavePoint_BlackBgDisp(Zero2Anim2D_FadeOutAnimCtrl(&save_point_fade_timer, 30));
    if (save_point_fade_timer >= 30)
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x10);
    }
}
