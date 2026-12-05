#include "zero2.h"

struct MENU_WRK
{
    unsigned char unk0;
    unsigned char unk1;
    unsigned char step;
    unsigned char work[0x40];
};

extern MENU_WRK menu_wrk;

void MenuCamMainInit(char mode);
int MenuCamMain(void);
void MenuCamMainDisp(void);
void SetNextMenuStep(int step);

void MenuCam(void)
{
    if (menu_wrk.step == 0)
    {
        MenuCamMainInit(0);
        menu_wrk.step = 1;
    }
    if (menu_wrk.step == 1)
    {
        if (MenuCamMain())
        {
            menu_wrk.step = 2;
        }
    }
    if (menu_wrk.step == 2)
    {
        SetNextMenuStep(8);
    }
}

void MenuCamDisp(void)
{
    if (menu_wrk.step == 1)
    {
        MenuCamMainDisp();
    }
}
