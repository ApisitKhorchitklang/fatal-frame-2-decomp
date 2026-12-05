#include "zero2.h"

struct SAVE_POINT_FADE_CTRL
{
    signed char step;
    int timer;
};

struct PAD_DAT
{
    unsigned short *btn[8];
};

struct DISP_STR
{
    int unk0;
    int x;
    int y;
    char unkC[0x34];
};

struct MSG_WIN_DAT
{
    float x;
    float y;
    float w;
    float h;
};

struct _SND_3D_SET;

extern SAVE_POINT_FADE_CTRL save_point_fade_ctrl;
extern PAD_DAT *paddat;

void SystemBankPlay(int bank, int no, int unk2, int unk3, _SND_3D_SET *set, int vol, int pitch);
unsigned char Zero2Anim2D_FadeInAnimCtrl(int *timer, short frames);
void SavePoint_BlackBgDisp(unsigned char alpha);
void SetMsgDefData(DISP_STR *ds, int no);
void SetMsgWinDefData(MSG_WIN_DAT *win, int no);
void DrawCmnWindow(unsigned int type, float x, float y, float w, float h, unsigned char alpha, unsigned char unk);
void PrintMsg(int no, int unk1, int x, int y, int unk4, int alpha, int unk6);
int SavePointFadeInMsgDispPad(void);
void SavePointFadeInMsgWinDisp(int x, int y, unsigned char alpha);

void SavePointFadeInCtrlInit(void)
{
    save_point_fade_ctrl.step = 0;
    save_point_fade_ctrl.timer = 0;
}

void SavePointFadeInMain(void)
{
    switch (save_point_fade_ctrl.step)
    {
    case 0:
        SavePointFadeInMsgDispPad();
        break;
    case 1:
        if (save_point_fade_ctrl.timer >= 30)
        {
            SetNextGPhase((GPHASE_ID_ENUM)0x51);
        }
        break;
    }
}

int SavePointFadeInMsgDispPad(void)
{
    if (*paddat->btn[3] == 1)
    {
        SystemBankPlay(3, 1, 0, 0, 0, 0x3200, 0x1000);
        save_point_fade_ctrl.step = 1;
        save_point_fade_ctrl.timer = 0;
    }
}

void SavePointFadeInDispMain(void)
{
    SavePointFadeInMsgWinDisp(0, 0, 0x80);
    if (save_point_fade_ctrl.step == 1)
    {
        SavePoint_BlackBgDisp(Zero2Anim2D_FadeInAnimCtrl(&save_point_fade_ctrl.timer, 30));
    }
}

void SavePointFadeInMsgWinDisp(int x, int y, unsigned char alpha)
{
    DISP_STR ds;
    MSG_WIN_DAT win;

    SetMsgDefData(&ds, 0x4B);
    SetMsgWinDefData(&win, 0x4B);
    DrawCmnWindow(0, win.x, win.y, win.w, win.h, alpha, 0x80);
    PrintMsg(0x4B, 6, ds.x, ds.y, 1, alpha, 0);
}
