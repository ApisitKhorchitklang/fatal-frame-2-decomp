#include "zero2.h"

extern "C" {
void *memset(void *p, int c, unsigned int n);
}

struct ALBUM_MEM_CTRL
{
    unsigned int size;
    signed char step;
    void *addr;
    int pad[2];
};

extern ALBUM_MEM_CTRL album_mem_ctrl;

int dmaVif1Resize(int size);
int dmaVif1IsResizeOK(void);

void AlbumMemInit(unsigned int size, const char *file, int line)
{
    album_mem_ctrl.size = size;
    album_mem_ctrl.step = 0;
    album_mem_ctrl.addr = 0;
}

int AlbumMemMain(void)
{
    int ret = 0;
    unsigned int qwc = (0x3D8600 - album_mem_ctrl.size) >> 5;

    if (album_mem_ctrl.step == 0)
    {
        if (dmaVif1Resize(qwc))
        {
            album_mem_ctrl.addr = (void *)(0x1E79B00 - album_mem_ctrl.size);
            album_mem_ctrl.step = 1;
        }
    }
    else if (album_mem_ctrl.step == 1)
    {
        if (dmaVif1IsResizeOK())
        {
            memset(album_mem_ctrl.addr, 0, album_mem_ctrl.size);
            album_mem_ctrl.step = 2;
        }
    }
    else
    {
        ret = 1;
    }
    return ret;
}

void *GetAlbumMemAddr(void)
{
    return album_mem_ctrl.addr;
}

void AlbumMemFree(const char *file, int line)
{
    album_mem_ctrl.step = 0;
    album_mem_ctrl.size = 0;
    album_mem_ctrl.addr = 0;
}
