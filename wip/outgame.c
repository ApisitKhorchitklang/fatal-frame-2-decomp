#include "zero2.h"

class CNPlyrCamera
{
  public:
    char work[0x100];

    void SetUp(void);
};

extern CNPlyrCamera m_plyr_camera;
extern int mFlgOnce;

extern "C" {
void StreamAutoAllStop(void);
void SndBufAllStopLoopSnd(void);
void SndSetEffect(int a, int b, int c);
void FileLoadCancelAll(void);
}

void *ol_loadGetHeap(int size);
void ol_loadFreeHeap(void *addr);
void ReleaseLoadingTexMem(void);
void ol_loadHeapReset(void *addr, unsigned int size);
void TitleMovieInit(void);
void GetTecmoLogoTexMem(void);
void GetProjectLogoTexMem(void);
void TecmoLogoTexLoadReq(void);
void ProjectLogoTexLoadReq(void);
void TitleTexBackGroundLoadReq(void);
void GetLoadGameTexMem(void);
void LoadGameDataLoadReq(void);
void SetupBackGroundLoadReq(void);
void OptionBackGroundLoadReq(void);
void GalleryBackGroundLoadReq(void);
void GameDataSaveBackGroundLoadReq(void *(*get)(int), void (*free)(void *));
void AlbumBackGroundLoadReq(void *(*get)(int), void (*free)(void *));
void MenuCamMainBackGroundLoadReq(void *(*get)(int), void (*free)(void *));
void SetTitleLoadFlg(char flg);
void BackGroundLoadReq(void);
void TitleMemFree(void);
void ReleaseLoadGameTexMem(void);
void SetupMemFree(void);
void OptionMemFree(void);
void GalleryMemFree(void);
void GameDataSaveTexMemFree(void);
void AlbumEnd(void);
void MenuCamMainMemFree(void);
void ReleaseTecmoLogoTexMem(void);
void ReleaseProjectLogoTexMem(void);
void InitLogoCtrl(void);
void SoftResetLock(void);
void SoftResetUnlock(void);
int LogoMain(int no, int in, int wait, int out);
void GetLoadingTexMem(void);
void LoadingTexLoadReq(void);
void LoadReq(int no, unsigned int addr);
void IngameLoadOnce(void);

void init_OutGame_Main(void)
{
    StreamAutoAllStop();
    SndBufAllStopLoopSnd();
    SndSetEffect(0, 0x2FFF, 3);
    FileLoadCancelAll();
    ReleaseLoadingTexMem();
    ol_loadHeapReset((void *)0x5A6C00, 0x7A8000);
    TitleMovieInit();
    GetTecmoLogoTexMem();
    GetProjectLogoTexMem();
    TecmoLogoTexLoadReq();
    ProjectLogoTexLoadReq();
    TitleTexBackGroundLoadReq();
    GetLoadGameTexMem();
    LoadGameDataLoadReq();
    SetupBackGroundLoadReq();
    OptionBackGroundLoadReq();
    GalleryBackGroundLoadReq();
    GameDataSaveBackGroundLoadReq(ol_loadGetHeap, ol_loadFreeHeap);
    AlbumBackGroundLoadReq(ol_loadGetHeap, ol_loadFreeHeap);
    MenuCamMainBackGroundLoadReq(ol_loadGetHeap, ol_loadFreeHeap);
    SetTitleLoadFlg(1);
    BackGroundLoadReq();
}

int pre_OutGame_Main(GPHASE_ENUM phase)
{
    return 0;
}

int after_OutGame_Main(GPHASE_ENUM phase)
{
    return 0;
}

void end_OutGame_Main(void)
{
    TitleMemFree();
    ReleaseLoadGameTexMem();
    SetupMemFree();
    OptionMemFree();
    GalleryMemFree();
    GameDataSaveTexMemFree();
    AlbumEnd();
    MenuCamMainMemFree();
    ReleaseTecmoLogoTexMem();
    ReleaseProjectLogoTexMem();
}

void init_Tecmo_Mode(void)
{
    InitLogoCtrl();
    SoftResetLock();
}

int one_Tecmo_Mode(GPHASE_ENUM phase)
{
    if (LogoMain(0, 30, 90, 30))
    {
        SetNextGPhase((GPHASE_ID_ENUM)0xC);
    }
    return 0;
}

void end_Tecmo_Mode(void)
{
    SoftResetUnlock();
}

void init_Project_Mode(void)
{
    InitLogoCtrl();
    SoftResetLock();
}

int one_Project_Mode(GPHASE_ENUM phase)
{
    if (LogoMain(1, 30, 90, 30))
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x31);
    }
    return 0;
}

void end_Project_Mode(void)
{
    SoftResetUnlock();
}

void BackGroundLoadReq(void)
{
    GetLoadingTexMem();
    LoadingTexLoadReq();
    LoadReq(0xCC4, 0xD4EC00);
    if (mFlgOnce == 0)
    {
        IngameLoadOnce();
        mFlgOnce = 1;
    }
}

void IngameLoadOnce(void)
{
    LoadReq(0x12, 0x19368C0);
    LoadReq(0x15, 0x1950EC0);
    LoadReq(0x13, 0x1973CC0);
    LoadReq(0x14, 0x19981C0);
    m_plyr_camera.SetUp();
    LoadReq(0xDA4, 0x59EC00);
}
