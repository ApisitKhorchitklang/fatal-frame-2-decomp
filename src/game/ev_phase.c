#include "zero2.h"

struct PLYR_WRK
{
    char unk0[0x10];
    float pos[4];
    char unk20[0xDA];
    short room_no;
};

class CNPlyrCamera
{
  public:
    char work[0x100];

    void Main(void);
};

extern PLYR_WRK plyr_wrk;
extern CNPlyrCamera m_plyr_camera;

void photo_datObjMain(void);
void PlayerMainCmn(int mode);
void PlyrMotionMovement(void);
void SisterMain(void);
void AutoEnemyMain(void);
void map_bgmMain(void);
int GetPlyrAreaNo(void);
void MhCtlMain(int area);
void IngameCameraMain(void);
void PlayData_PlayTimeCount(void);
void EnemyMotionWork(void);
void plyr_mdlMotionWork(void);
void sis_mdlMotionWork(void);
void MapFogProc(int area, int room, float *pos);
void gra3dDraw(void);
void InitEffectsEF(void);
void EffectControl(int mode);
void BrightnessAdjustmentFilterDraw(void);
int Graph2dMain(void);
void EvDispMain(void);
void EventMain(void);
void SubTitleMain(int mode);
void ScreenSaverDraw(void);
GPHASE_ID_ENUM IngameDecideNextPhase(void);

void init_EventMsg_Disp(void)
{
}

void end_EventMsg_Disp(void)
{
}

int one_EventMsg_Disp(GPHASE_ENUM phase)
{
    photo_datObjMain();
    PlayerMainCmn(0);
    PlyrMotionMovement();
    SisterMain();
    AutoEnemyMain();
    map_bgmMain();
    MhCtlMain(GetPlyrAreaNo());
    IngameCameraMain();
    m_plyr_camera.Main();
    PlayData_PlayTimeCount();
    EnemyMotionWork();
    plyr_mdlMotionWork();
    sis_mdlMotionWork();
    MapFogProc(GetPlyrAreaNo(), plyr_wrk.room_no, plyr_wrk.pos);
    gra3dDraw();
    InitEffectsEF();
    EffectControl(5);
    BrightnessAdjustmentFilterDraw();
    Graph2dMain();
    EvDispMain();
    EventMain();
    SubTitleMain(1);
    ScreenSaverDraw();
    SetNextGPhase(IngameDecideNextPhase());
    return 0;
}

void init_EventFile_Disp(void)
{
}

void end_EventFile_Disp(void)
{
}

int one_EventFile_Disp(GPHASE_ENUM phase)
{
    photo_datObjMain();
    PlayerMainCmn(1);
    SisterMain();
    AutoEnemyMain();
    map_bgmMain();
    MhCtlMain(GetPlyrAreaNo());
    IngameCameraMain();
    m_plyr_camera.Main();
    PlayData_PlayTimeCount();
    EnemyMotionWork();
    plyr_mdlMotionWork();
    sis_mdlMotionWork();
    MapFogProc(GetPlyrAreaNo(), plyr_wrk.room_no, plyr_wrk.pos);
    gra3dDraw();
    InitEffectsEF();
    EffectControl(5);
    BrightnessAdjustmentFilterDraw();
    Graph2dMain();
    EvDispMain();
    EventMain();
    SubTitleMain(1);
    ScreenSaverDraw();
    return 0;
}
