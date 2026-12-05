#include "zero2.h"

struct MC_CHECK_CTRL
{
    signed char step;
    int port;
    int slot;
    char dir[0x37];
};

extern MC_CHECK_CTRL mc_check_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardGetCardInfoInit(int port, int slot);
int MemoryCardGetCardInfoMain(void);
void MemoryCardGetDirInfoInit(int port, int slot, char *dir);
int MemoryCardGetDirInfoMain(void);

void MemoryCardCheckInit(int port, int slot, char *dir)
{
    mc_check_ctrl.port = port;
    mc_check_ctrl.slot = slot;
    mc_check_ctrl.step = 0;
    memset(mc_check_ctrl.dir, 0, 0x37);
    strcpy(mc_check_ctrl.dir, dir);
}

int MemoryCardCheckMain(void)
{
    int ret = 0;
    int r;

    switch (mc_check_ctrl.step)
    {
    case 0:
        MemoryCardGetCardInfoInit(mc_check_ctrl.port, mc_check_ctrl.slot);
        mc_check_ctrl.step = 1;
    case 1:
        r = MemoryCardGetCardInfoMain();
        if (r == 1)
        {
            mc_check_ctrl.step = 2;
        }
        else if (r < 0)
        {
            if (r == -1)
            {
                mc_check_ctrl.step = 2;
            }
            else
            {
                ret = r;
            }
        }
        break;
    case 2:
        MemoryCardGetDirInfoInit(mc_check_ctrl.port, mc_check_ctrl.slot, mc_check_ctrl.dir);
        mc_check_ctrl.step = 3;
    case 3:
        r = MemoryCardGetDirInfoMain();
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
        MemoryCardAssert("Error! MemoryCardCheckMain");
        break;
    }
    return ret;
}
