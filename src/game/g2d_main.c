#include "zero2.h"

struct G2D_WRK
{
    int unk0;
    int unk4;
};

class CNPlyrCamera
{
public:
    void Draw(void);

private:
    char work[0x100];
};

extern G2D_WRK g2d_wrk;
extern CNPlyrCamera m_plyr_camera;

void InitPK2Dbuf(void);
void InitMessage(void);
void FadeCtrlInit(void);
void InitMessageEF(void);
void InitHeatHaze(void);
void EffectControl(int no);
void FadeMain(void);
/* Declared int here: Graph2dMain tail-calls it, which gcc 2.96 only does for a returned value. */
int CallVibrate(void);

void InitGraph2dON(void)
{
}

void InitGraph2dBoot(void)
{
    g2d_wrk.unk4 = 0;
    InitPK2Dbuf();
    InitMessage();
    FadeCtrlInit();
}

void InitGraph2dEFrame(void)
{
    InitMessageEF();
    InitHeatHaze();
}

int Graph2dMain(void)
{
    m_plyr_camera.Draw();
    EffectControl(7);
    EffectControl(8);
    FadeMain();
    return CallVibrate();
}
