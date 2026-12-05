#include "zero2.h"

extern signed char plyr_level_gem;

void PlyrLevelGemInit(void)
{
    plyr_level_gem = 0;
}

void GetLevelGem(void)
{
    plyr_level_gem++;
    if (plyr_level_gem >= 100)
    {
        plyr_level_gem = 99;
    }
}

void LostLevelGem(void)
{
    plyr_level_gem--;
    if (plyr_level_gem < 0)
    {
        plyr_level_gem = 0;
    }
}

int GetPlyrLevelGemNum(void)
{
    return plyr_level_gem;
}

void SetSave_PlyrLevelGem(MC_SAVE_DATA *data)
{
    data->addr = &plyr_level_gem;
    data->size = 1;
}
