#include "zero2.h"

void AlbumInit(int mode);
int AlbumMain(void);
void AlbumDispMain(void);

void TitleAlbumInit(void)
{
    AlbumInit(1);
}

void TitleAlbumMain(void)
{
    if (AlbumMain())
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x32);
    }
}

void TitleAlbumDispMain(void)
{
    AlbumDispMain();
}
