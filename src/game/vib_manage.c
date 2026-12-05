#include "zero2.h"

extern int vib1_time;
extern int vib2_time;
extern int vib2_pow;

void VibrateRequest1(unsigned short port, unsigned short on);
void VibrateRequest2(unsigned short port, unsigned short pow);

void InitVibrate(void)
{
    vib1_time = 0;
    vib2_time = 0;
    vib2_pow = 0;
}

void SetVibrate(int type, int time, int pow)
{
    if (type)
    {
        vib2_time = time;
        vib2_pow = pow;
    }
    else
    {
        vib1_time = time;
    }
}

void CallVibrate(void)
{
    if (vib1_time-- > 0)
    {
        VibrateRequest1(0, 1);
    }
    if (vib2_time-- > 0)
    {
        VibrateRequest2(0, vib2_pow);
    }
}
