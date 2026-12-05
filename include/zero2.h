#ifndef ZERO2_H
#define ZERO2_H

/* Shared declarations for Fatal Frame II. Names come from the game's debug info. */

enum GPHASE_ENUM { GPHASE_DUMMY_ENUM };
enum GPHASE_ID_ENUM { GPHASE_ID_DUMMY };

extern "C" {
int GetAlignUp(int value, int align);
}

void SetNextGPhase(GPHASE_ID_ENUM id);

struct MC_SAVE_DATA
{
    void *addr;
    int size;
};

#endif
