#include "zero2.h"

extern "C" {
void SndSetEffect(int core, int type, int depth);
}

extern int rev_room_id_save;
extern short map_reverb_tbl[];

unsigned int GetPlyrAreaNo(void);

void map_reverbInit(void)
{
    rev_room_id_save = -1;
}

void map_reverbAfterMCLoadInit(void)
{
    SndSetEffect(0, map_reverb_tbl[rev_room_id_save], 3);
}

void map_reverbMain(void)
{
    unsigned int area = GetPlyrAreaNo();

    if (area < 66 && area != rev_room_id_save)
    {
        SndSetEffect(0, map_reverb_tbl[area], 3);
        rev_room_id_save = area;
    }
}
