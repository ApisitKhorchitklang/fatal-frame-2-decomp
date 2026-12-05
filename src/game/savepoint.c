#include "zero2.h"

struct PLYR_WRK
{
    char unk0[0x10];
    float pos[4];
    char unk20[0xDA];
    short room_no;
};

extern PLYR_WRK plyr_wrk;

unsigned int mem_utilQueryTotalFreeSize(void);
int IsEnemyOn(void);
void *mem_utilGetMem(int size);
void mem_utilFreeMem(void *addr);
void SavePointFadeInCtrlInit(void);
void SavePointMainBackGroundLoadReq(void);
void SavePointTopBackGroundLoadReq(void);
void GameDataSaveBackGroundLoadReq(void *(*get)(int), void (*free)(void *));
void AlbumBackGroundLoadReq(void *(*get)(int), void (*free)(void *));
void SavePointMainMemFree(void);
void SavePointTopMemFree(void);
void GameDataSaveTexMemFree(void);
void AlbumEnd(void);
void PlayerMainCmn(int mode);
void SisterMain(void);
void AutoEnemyMain(void);
void map_bgmMain(void);
int GetPlyrAreaNo(void);
void MhCtlMain(int area);
void IngameCameraMain(void);
void PlayData_PlayTimeCount(void);
void EnemyMotionWork(void);
void sis_mdlMotionWork(void);
void MapFogProc(int area, int room, float *pos);
void gra3dDraw(void);
void InitEffectsEF(void);
void EffectControl(int mode);
void BrightnessAdjustmentFilterDraw(void);
void EvDispMain(void);
int Graph2dMain(void);
void SavePointFadeInMain(void);
void SavePointFadeInDispMain(void);
void SavePointFadeOutInit(void);
void SavePointFadeOutDispMain(void);

int SavePointStartReq(void)
{
    if (mem_utilQueryTotalFreeSize() > 0x2B13FF)
    {
        if (!IsEnemyOn())
        {
            return SetNextGPhase((GPHASE_ID_ENUM)0x4C);
        }
    }
}

void SavePointBackGroundLoadReq(void)
{
    SavePointFadeInCtrlInit();
    SavePointMainBackGroundLoadReq();
    SavePointTopBackGroundLoadReq();
    GameDataSaveBackGroundLoadReq(mem_utilGetMem, mem_utilFreeMem);
    AlbumBackGroundLoadReq(mem_utilGetMem, mem_utilFreeMem);
}

void SavePointEnd(void)
{
    SavePointMainMemFree();
    SavePointTopMemFree();
    GameDataSaveTexMemFree();
    AlbumEnd();
}

void init_SavePoint_FadeIn(void)
{
}

int one_SavePoint_FadeIn(GPHASE_ENUM phase)
{
    PlayerMainCmn(1);
    SisterMain();
    AutoEnemyMain();
    map_bgmMain();
    MhCtlMain(GetPlyrAreaNo());
    IngameCameraMain();
    PlayData_PlayTimeCount();
    EnemyMotionWork();
    sis_mdlMotionWork();
    MapFogProc(GetPlyrAreaNo(), plyr_wrk.room_no, plyr_wrk.pos);
    gra3dDraw();
    InitEffectsEF();
    EffectControl(5);
    BrightnessAdjustmentFilterDraw();
    EvDispMain();
    Graph2dMain();
    SavePointFadeInMain();
    SavePointFadeInDispMain();
    return 0;
}

void end_SavePoint_FadeIn(void)
{
}

void init_SavePoint_FadeOut(void)
{
    SavePointFadeOutInit();
}

int one_SavePoint_FadeOut(GPHASE_ENUM phase)
{
    PlayerMainCmn(1);
    SisterMain();
    AutoEnemyMain();
    map_bgmMain();
    MhCtlMain(GetPlyrAreaNo());
    IngameCameraMain();
    PlayData_PlayTimeCount();
    EnemyMotionWork();
    sis_mdlMotionWork();
    MapFogProc(GetPlyrAreaNo(), plyr_wrk.room_no, plyr_wrk.pos);
    gra3dDraw();
    InitEffectsEF();
    EffectControl(5);
    BrightnessAdjustmentFilterDraw();
    EvDispMain();
    Graph2dMain();
    SavePointFadeOutDispMain();
    return 0;
}

void end_SavePoint_FadeOut(void)
{
}
