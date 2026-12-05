#include "zero2.h"

/* owns: data */

extern "C" {
void *memset(void *p, int c, unsigned int n);
}

extern signed char plyr_crystal[40];
extern int crystal_title_dat[];

int crystal_stream[41] = {
    0x9DA, 0x9DC, 0x9D0, 0x9D4, 0x9DE, 0x9E0, 0x9D6, 0x9E4,
    0x9D2, 0x9D8, 0x9E2, 0x8FE, 0x8FC, 0x900, 0x9E6, 0x906,
    0x9EA, 0x9E8, 0x9EC, 0x9EE, 0x8F0, 0x9F0, 0x8F2, 0x8F4,
    0xB8A, 0xB8C, 0x8F6, 0x904, 0x8F8, 0x8FA, 0xB8E, 0xB90,
    0xB92, 0x9F8, 0x9FA, 0x9FC, 0x9FE, 0x9F2, 0x9F4, 0x9F6,
    0x7FD,
};

int GetPlyrCrystalState(int no);

void PlyrCrystalInit(void)
{
    memset(plyr_crystal, 0, sizeof(plyr_crystal));
}

void GetCrystal(int no)
{
    if (GetPlyrCrystalState(no) == 0)
    {
        plyr_crystal[no] = 1;
    }
}

void LostCrystal(int no)
{
    plyr_crystal[no] = 0;
}

void HearCrystal(int no)
{
    if (GetPlyrCrystalState(no))
    {
        plyr_crystal[no] = 2;
    }
}

int GetPlyrCrystalState(int no)
{
    return plyr_crystal[no];
}

int GetCrystalStreamID(int no)
{
    return crystal_stream[no];
}

int GetCrystalTitleDat(int no)
{
    return crystal_title_dat[no];
}

int GetPlyrHaveCrystalNum(void)
{
    int i;
    int num = 0;

    for (i = 0; i < 40; i++)
    {
        if (plyr_crystal[i])
        {
            num++;
        }
    }
    return num;
}

void SetSave_PlyrCrystal(MC_SAVE_DATA *data)
{
    data->size = sizeof(plyr_crystal);
    data->addr = plyr_crystal;
}
