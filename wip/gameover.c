#include "zero2.h"
/* owns: sbss */

struct ALPHA_ANIM_TBL
{
    short frame;
    short alpha;
};

struct SQAR_DAT
{
    int w;
    int h;
    int x;
    int y;
    int pri;
    unsigned int rgba;
};

struct DISP_SQAR
{
    char unk0[0x34];
    unsigned int z;
    char unk38[0x30];
    unsigned int zbuf;
    unsigned char r[4];
    unsigned char g[4];
    unsigned char b[4];
    unsigned char alpha;
    char unk79[7];
};

struct PLYR_WRK
{
    char unk0[0x10];
    float pos[4];
    char unk20[0xDA];
    short room_no;
};

extern PLYR_WRK plyr_wrk;
struct GAMEOVER_FADE { short cnt; short pad; int pad2; };
GAMEOVER_FADE gameover_fade_ctrl __attribute__((section(".sbss")));

extern "C" void StreamAutoAllStop(void);
unsigned char Anim2D_CalcNowAlpha(const ALPHA_ANIM_TBL *tbl, int frame);
void CopySqrDToSqr(DISP_SQAR *ds, SQAR_DAT *sd);
void DispSqrD(DISP_SQAR *ds);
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
int Graph2dMain(void);
void InitMovieWithTitle(int movie, int title);
int PlayMovieWithTitle(void);
void EndMovieWithTitle(void);
unsigned char GameOverFadeAnimCtrl(short frame);
void GameOverScreenBgDisp(unsigned char alpha, unsigned char r, unsigned char g, unsigned char b, unsigned int z);
void GameOverFadeCtrlInit(void);
void GameOverFadeMain(void);
void GameOverFadeDispMain(void);

void GameOverFadeCtrlInit(void)
{
    gameover_fade_ctrl.cnt = 0;
}

void GameOverFadeMain(void)
{
    GAMEOVER_FADE *p = &gameover_fade_ctrl; p->cnt++; if (p->cnt >= 30)
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x3F);
    }
}

void GameOverFadeDispMain(void)
{
    GameOverScreenBgDisp(GameOverFadeAnimCtrl(gameover_fade_ctrl.cnt), 0, 0, 0, 0xA0);
}

unsigned char GameOverFadeAnimCtrl(short frame)
{
    static const ALPHA_ANIM_TBL fade_alpha_tbl[] = {
        {0, 0x80},
        {0, 0x1E},
        {-1, -1},
        {-1, -1},
    };
    unsigned char alpha = 0x80;

    if (frame < 30)
    {
        alpha = Anim2D_CalcNowAlpha(fade_alpha_tbl, frame);
    }
    return alpha;
}

void GameOverScreenBgDisp(unsigned char alpha, unsigned char r, unsigned char g, unsigned char b, unsigned int z)
{
    DISP_SQAR ds;
    SQAR_DAT sd = {640, 448, 0, 0, 0xA0, 0xFFFFFF};
    int i;

    CopySqrDToSqr(&ds, &sd);
    ds.alpha = alpha;
    for (i = 0; i < 4; i++)
    {
        ds.r[i] = r;
        ds.g[i] = g;
        ds.b[i] = b;
    }
    ds.zbuf = z;
    ds.z = 0xFFFFF - (z & 0xFFFFF);
    DispSqrD(&ds);
}

void init_Story_GameOver_Eff(void)
{
}

int one_Story_GameOver_Eff(GPHASE_ENUM phase)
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
    Graph2dMain();
    SetNextGPhase((GPHASE_ID_ENUM)0x3E);
    return 0;
}

void end_Story_GameOver_Eff(void)
{
}

void init_Story_GameOver_Fade(void)
{
    GameOverFadeCtrlInit();
}

int one_Story_GameOver_Fade(GPHASE_ENUM phase)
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
    Graph2dMain();
    GameOverFadeMain();
    GameOverFadeDispMain();
    return 0;
}

void end_Story_GameOver_Fade(void)
{
}

void init_Story_GameOver_Movie(void)
{
    StreamAutoAllStop();
    InitMovieWithTitle(0x45, 1);
}

int one_Story_GameOver_Movie(GPHASE_ENUM phase)
{
    if (PlayMovieWithTitle())
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x27);
    }
    return 0;
}

void end_Story_GameOver_Movie(void)
{
    EndMovieWithTitle();
}
