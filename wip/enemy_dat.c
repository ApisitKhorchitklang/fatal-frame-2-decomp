#include "zero2.h"

/* owns: bss */

enum _ENE_RELASE_TYPE
{
    ENE_RELASE_TYPE_NONE
};

struct ENE_DAT
{
    int unk0;
    float pos[3];
    char unk10[0xC];
    short rot;
    char unk1E[0x56];
};

extern ENE_DAT jene_dat[];

signed char jene_dat_save[312] __attribute__((section(".bss")));
signed char aene_dat_save[205] __attribute__((section(".bss")));

static inline void SetVec(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void SetBattleEneDatPos(int no, float *pos)
{
    ENE_DAT *ed = jene_dat + no; ed->pos[0] = pos[0]; ed->pos[1] = pos[1]; ed->pos[2] = pos[2];
}

void SetBattleEneDatRot(int no, int rot)
{
    jene_dat[no].rot = rot;
}

void release_typeSetSaveJ(MC_SAVE_DATA *data)
{
    data->size = sizeof(jene_dat_save);
    data->addr = jene_dat_save;
}

void release_typeSetSaveA(MC_SAVE_DATA *data)
{
    data->size = sizeof(aene_dat_save);
    data->addr = aene_dat_save;
}

void release_typeClear(void)
{
}

void release_typeInit(void)
{
    int i;

    for (i = 0; i < 312; i++)
    {
        jene_dat_save[i] = 0;
    }
    for (i = 0; i < 205; i++)
    {
        aene_dat_save[i] = 0;
    }
}

void release_typeRegister(int type, int no, _ENE_RELASE_TYPE rt)
{
    switch (type)
    {
    case 0:
        jene_dat_save[no] = rt;
        break;
    case 2:
        aene_dat_save[no] = rt;
        break;
    }
}

int release_typeGetReleaseType(int type, int no)
{
    switch (type)
    {
    case 0:
        return jene_dat_save[no];
    case 2:
        return aene_dat_save[no];
    }
    return 0;
}
