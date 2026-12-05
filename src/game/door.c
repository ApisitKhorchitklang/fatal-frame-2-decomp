#include "zero2.h"

/* owns: bss */

struct PAD_DAT
{
    unsigned short *btn[8];
};

struct LOCK_INFO
{
    int msg;
    int se;
};

struct PLYR_WRK
{
    char unk0[0x10];
    float pos[4];
    char unk20[0xDA];
    short room_no;
};

struct DOOR_DAT_LIST
{
    int label;
};

extern "C" {
int snd_utilAutoBDPlay(int no, int bank, int unk2, int unk3, int vol, int pitch, int unk6, int unk7);
}

extern PAD_DAT *paddat;
extern PLYR_WRK plyr_wrk;
extern LOCK_INFO door_lock_info[];
extern LOCK_INFO lock_state_ctrl;
extern unsigned char lock_exe_step;

unsigned char door_ctrl[208] __attribute__((section(".bss")));

int MapLoadUpdatRoomDat(int door);
int InDamageState(void);
void MapDoorSetAnimID(int door);
void SetIngameDoorMode(int mode);
int MapLoadCheckLoadNow(void);
int DoorMotionIsEnd(void);
int DoorSEIsReady(void);
int MapDoorCheckLoad(void);
void MapDoorAnimOpen(void);
int MhCtlGetRoomNo(int room, float *pos);
void SetPlyrAreaNo(int area);
int GetPlyrAreaNo(void);
void ev_seChangeRoom(int room);
void ev_sisChangeRoom(int room);
void ev_eneChangeRoom(int room);
void MapDoorAnimClose(int door);
void playerUseDoorLight(int on);
void EnemyEffectPosUpdate(void);
void PrintMsgDef_W(int type, int msg);
int MesStatusCheck(void);
void MesSetNextPage(void);
DOOR_DAT_LIST *MapDoorGetDatListPtr(int no);

void DoorCtrlInit(void)
{
    int i;

    for (i = 0; i < 208; i++)
    {
        door_ctrl[i] = 0;
    }
    lock_exe_step = 0;
}

int DoorOpenInit(int door)
{
    if (MapLoadUpdatRoomDat(door) < 0)
    {
        return -1;
    }
    if (InDamageState())
    {
        return -1;
    }
    MapDoorSetAnimID(door);
    SetIngameDoorMode(1);
    return 0;
}

int DoorOpen(int door)
{
    if (MapLoadCheckLoadNow())
    {
        return 0;
    }
    if (!DoorMotionIsEnd())
    {
        return 0;
    }
    if (!DoorSEIsReady())
    {
        return 0;
    }
    if (!MapDoorCheckLoad())
    {
        return 0;
    }
    MapDoorAnimOpen();
    return 1;
}

void DoorClose(int door)
{
    int room = MhCtlGetRoomNo(plyr_wrk.room_no, plyr_wrk.pos);

    if (room >= 0)
    {
        SetPlyrAreaNo(room);
    }
    else
    {
        room = GetPlyrAreaNo();
    }
    ev_seChangeRoom(room);
    ev_sisChangeRoom(room);
    ev_eneChangeRoom(room);
    MapDoorAnimClose(door);
    playerUseDoorLight(0);
}

void DoorLock(int door, unsigned char state)
{
    door_ctrl[door] = state;
}

void DoorUnlock(int door)
{
    door_ctrl[door] = 0;
}

void DoorLockStateExeInit(int door)
{
    lock_state_ctrl.msg = door_lock_info[door_ctrl[door]].msg;
    lock_state_ctrl.se = door_lock_info[door_ctrl[door]].se;
}

int DoorLockStateExe(int door)
{
    int msg;
    int ret;
    int st;

    if ((unsigned int)door >= 208)
    {
        return 1;
    }
    if (door_ctrl[door] >= 7)
    {
        return 1;
    }
    ret = 0;
    msg = lock_state_ctrl.msg;
    if (lock_exe_step == 0)
    {
        snd_utilAutoBDPlay(lock_state_ctrl.se, lock_state_ctrl.se - 1, 1, 0, 0x3200, 0x1000, 0, 0);
        lock_exe_step = 1;
        EnemyEffectPosUpdate();
    }
    PrintMsgDef_W(11, msg);
    st = MesStatusCheck();
    if (st == 0)
    {
        lock_exe_step = 0;
        ret = 1;
    }
    else if (st == 1 && *paddat->btn[3] == 1)
    {
        MesSetNextPage();
    }
    return ret;
}

unsigned char *GetDoorInfo(int door)
{
    return &door_ctrl[door];
}

unsigned char GetDoorLockState(int door)
{
    return door_ctrl[door];
}

int GetDoorDataLabelToDoorLabel(int no)
{
    return MapDoorGetDatListPtr(no)->label;
}

void SetSave_DoorCtrl(MC_SAVE_DATA *data)
{
    data->size = sizeof(door_ctrl);
    data->addr = door_ctrl;
}
