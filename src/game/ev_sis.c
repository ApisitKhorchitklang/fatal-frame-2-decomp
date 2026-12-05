#include "zero2.h"

/* owns: bss */

struct SIS_FLG
{
    int flg[3];

    SIS_FLG() { Clear(); }
    void Clear(void)
    {
        int i;
        for (i = 0; i < 3; i++)
        {
            flg[i] = 0;
        }
    }
};

SIS_FLG area_sis_flg __attribute__((section(".bss")));

void ReleaseSisMdl(void);
int SetupSisMdl(void);
int ev_sisIsRegistered(int no);

void ev_sisSetSave(MC_SAVE_DATA *data)
{
    data->size = sizeof(area_sis_flg);
    data->addr = &area_sis_flg;
}

void ev_sisInit(void)
{
    area_sis_flg.Clear();
}

void ev_sisRegister(int no, int unk1, int unk2)
{
    area_sis_flg.flg[no >> 5] |= 1 << no;
}

int ev_sisIsRegistered(int no)
{
    return area_sis_flg.flg[no >> 5] & (1 << no);
}

void ev_sisDelete(int no)
{
    area_sis_flg.flg[no >> 5] &= ~(1 << no);
}

void ev_sisRelease(void)
{
    ReleaseSisMdl();
}

void ev_sisChangeRoom(int no)
{
    if (ev_sisIsRegistered(no))
    {
        SetupSisMdl();
        return;
    }
    ReleaseSisMdl();
}
