#include "zero2.h"

/* owns: data */

struct OBJ_DRAW_CTRL
{
    int plyr;
    int sis;
    int ene;
    int eff;
    int room;
    int obj;
    int sky;
    int sdw;
    int sdw_src;
};

OBJ_DRAW_CTRL obj_draw_ctrl = {0};

void SetPlyrDrawFLG(int flg);
void SetSisDrawFLG(int flg);
void SetEneDrawFLG(int flg);
void SetEffDrawFLG(int flg);
void SetRoomDrawFLG(int flg);
void SetObjDrawFLG(int flg);
void SetSkyDrawFLG(int flg);
void SetSdwDrawFLG(int flg);
void SetSdwSrcDrawFLG(int flg);

void SetDrawFLGAllON(void);

void InitDrawFLG(void)
{
    SetDrawFLGAllON();
}

void SetDrawFLGAllON(void)
{
    SetPlyrDrawFLG(1);
    SetSisDrawFLG(1);
    SetEneDrawFLG(1);
    SetEffDrawFLG(1);
    SetRoomDrawFLG(1);
    SetObjDrawFLG(1);
    SetSkyDrawFLG(1);
    SetSdwDrawFLG(1);
    SetSdwSrcDrawFLG(1);
}

void SetDrawFLGAllOFF(void)
{
    SetPlyrDrawFLG(0);
    SetSisDrawFLG(0);
    SetEneDrawFLG(0);
    SetEffDrawFLG(0);
    SetRoomDrawFLG(0);
    SetObjDrawFLG(0);
    SetSkyDrawFLG(0);
    SetSdwDrawFLG(0);
    SetSdwSrcDrawFLG(0);
}

int GetPlyrDrawFLG(void)
{
    return obj_draw_ctrl.plyr;
}

void SetPlyrDrawFLG(int flg)
{
    obj_draw_ctrl.plyr = flg % 2;
}

int GetSisDrawFLG(void)
{
    return obj_draw_ctrl.sis;
}

void SetSisDrawFLG(int flg)
{
    obj_draw_ctrl.sis = flg % 2;
}

int GetEneDrawFLG(void)
{
    return obj_draw_ctrl.ene;
}

void SetEneDrawFLG(int flg)
{
    obj_draw_ctrl.ene = flg % 2;
}

int GetEffDrawFLG(void)
{
    return obj_draw_ctrl.eff;
}

void SetEffDrawFLG(int flg)
{
    obj_draw_ctrl.eff = flg % 2;
}

int GetRoomDrawFLG(void)
{
    return obj_draw_ctrl.room;
}

void SetRoomDrawFLG(int flg)
{
    obj_draw_ctrl.room = flg % 2;
}

int GetObjDrawFLG(void)
{
    return obj_draw_ctrl.obj;
}

void SetObjDrawFLG(int flg)
{
    obj_draw_ctrl.obj = flg % 2;
}

int GetSkyDrawFLG(void)
{
    return obj_draw_ctrl.sky;
}

void SetSkyDrawFLG(int flg)
{
    obj_draw_ctrl.sky = flg % 2;
}

int GetSdwDrawFLG(void)
{
    return obj_draw_ctrl.sdw;
}

void SetSdwDrawFLG(int flg)
{
    obj_draw_ctrl.sdw = flg % 2;
}

int GetSdwSrcDrawFLG(void)
{
    return obj_draw_ctrl.sdw_src;
}

void SetSdwSrcDrawFLG(int flg)
{
    obj_draw_ctrl.sdw_src = flg % 2;
}

void SetDrawFLG_PL_GameOver(void)
{
    SetPlyrDrawFLG(1);
    SetSisDrawFLG(0);
    SetEneDrawFLG(0);
    SetEffDrawFLG(0);
    SetRoomDrawFLG(0);
    SetObjDrawFLG(0);
    SetSkyDrawFLG(0);
    SetSdwDrawFLG(0);
    SetSdwSrcDrawFLG(0);
}

void SetDrawFLG_SI_GameOver(void)
{
    SetPlyrDrawFLG(0);
    SetSisDrawFLG(1);
    SetEneDrawFLG(0);
    SetEffDrawFLG(0);
    SetRoomDrawFLG(0);
    SetObjDrawFLG(0);
    SetSkyDrawFLG(0);
    SetSdwDrawFLG(0);
    SetSdwSrcDrawFLG(0);
}
