#include "zero2.h"

struct MC_SAVE_CTRL
{
    signed char step;
    int port;
    int slot;
    int size;
    int fd;
    void *buf;
    char name[0x37];
};

extern MC_SAVE_CTRL mc_save_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardFileOpenInit(int port, int slot, char *name, int mode);
int MemoryCardFileOpenMain(int *fd);
void MemoryCardFileWriteInit(int fd, void *buf, int size);
int MemoryCardFileWriteMain(void);
void MemoryCardFileCloseInit(int fd);
int MemoryCardFileCloseMain(void);

void MemoryCardFileSaveInit(int port, int slot, char *name, void *buf, int size)
{
    mc_save_ctrl.port = port;
    mc_save_ctrl.slot = slot;
    mc_save_ctrl.step = 0;
    mc_save_ctrl.size = size;
    mc_save_ctrl.fd = -1;
    mc_save_ctrl.buf = buf;
    memset(mc_save_ctrl.name, 0, 0x37);
    strcpy(mc_save_ctrl.name, name);
}

int MemoryCardFileSaveMain(void)
{
    int ret = 0;
    int r;

    switch (mc_save_ctrl.step)
    {
    case 0:
        MemoryCardFileOpenInit(mc_save_ctrl.port, mc_save_ctrl.slot, mc_save_ctrl.name, 3);
        mc_save_ctrl.step = 1;
    case 1:
        r = MemoryCardFileOpenMain(&mc_save_ctrl.fd);
        if (r == 1)
        {
            mc_save_ctrl.step = 2;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 2:
        MemoryCardFileWriteInit(mc_save_ctrl.fd, mc_save_ctrl.buf, mc_save_ctrl.size);
        mc_save_ctrl.step = 3;
    case 3:
        r = MemoryCardFileWriteMain();
        if (r == 1)
        {
            mc_save_ctrl.step = 4;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 4:
        MemoryCardFileCloseInit(mc_save_ctrl.fd);
        mc_save_ctrl.step = 5;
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
        MemoryCardAssert("Error! MemoryCardFileSaveMain");
        break;
    }
    return ret;
}
