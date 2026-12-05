#include "zero2.h"

extern "C" {
void *memset(void *p, int c, unsigned int n);
}

struct GHOST_SEAL_DOOR_DATA
{
    int ghost;
    int unk4;
    int unk8;
};

extern unsigned char ghost_seal_door_state[9];
extern GHOST_SEAL_DOOR_DATA ghost_seal_door_data[9];

void GhostSealDoorInit(void)
{
    memset(ghost_seal_door_state, 0, 9);
}

void GhostSealDoorMain(int ghost)
{
    int i;

    for (i = 0; i < 9; i++)
    {
        if (ghost_seal_door_state[i] == 2 && ghost_seal_door_data[i].ghost == ghost)
        {
            ghost_seal_door_state[i] = 3;
        }
    }
}

void GhostSealDoorAppear(int no)
{
    if (ghost_seal_door_state[no] == 0)
    {
        ghost_seal_door_state[no] = 1;
    }
}

void GhostSealDoorRelease(int no)
{
    if (ghost_seal_door_state[no] == 1)
    {
        ghost_seal_door_state[no] = 2;
    }
}

unsigned char GetGhostSealDoorState(int no)
{
    return ghost_seal_door_state[no];
}

void SetSave_GhostSealDoor(MC_SAVE_DATA *data)
{
    data->size = 9;
    data->addr = ghost_seal_door_state;
}
