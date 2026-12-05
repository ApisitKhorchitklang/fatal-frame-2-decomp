#include "zero2.h"

struct MC_LOAD_CTRL
{
    signed char step;
    int port;
    int slot;
    int size;
    int fd;
    void *buf;
    char name[0x37];
};

extern MC_LOAD_CTRL mc_load_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardFileOpenInit(int port, int slot, char *name, int mode);
int MemoryCardFileOpenMain(int *fd);
void MemoryCardFileReadInit(int fd, void *buf, int size);
int MemoryCardFileReadMain(void);
void MemoryCardFileCloseInit(int fd);
int MemoryCardFileCloseMain(void);

void MemoryCardFileLoadInit(int port, int slot, char *name, void *buf, int size)
{
    mc_load_ctrl.port = port;
    mc_load_ctrl.slot = slot;
    mc_load_ctrl.step = 0;
    mc_load_ctrl.size = size;
    mc_load_ctrl.fd = -1;
    mc_load_ctrl.buf = buf;
    memset(mc_load_ctrl.name, 0, 0x37);
    strcpy(mc_load_ctrl.name, name);
}

int MemoryCardFileLoadMain(void)
{
    int ret = 0;
    int r;

    switch (mc_load_ctrl.step)
    {
    case 0:
        MemoryCardFileOpenInit(mc_load_ctrl.port, mc_load_ctrl.slot, mc_load_ctrl.name, 1);
        mc_load_ctrl.step = 1;
    case 1:
        r = MemoryCardFileOpenMain(&mc_load_ctrl.fd);
        if (r == 1)
        {
            mc_load_ctrl.step = 2;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 2:
        MemoryCardFileReadInit(mc_load_ctrl.fd, mc_load_ctrl.buf, mc_load_ctrl.size);
        mc_load_ctrl.step = 3;
    case 3:
        r = MemoryCardFileReadMain();
        if (r == 1)
        {
            mc_load_ctrl.step = 4;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 4:
        MemoryCardFileCloseInit(mc_load_ctrl.fd);
        mc_load_ctrl.step = 5;
    case 5:
        r = MemoryCardFileCloseMain();
        if (r == 1)
        {
            ret = 1;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    default:
        MemoryCardAssert("Error! MemoryCardFileLoadMain");
        break;
    }
    return ret;
}
