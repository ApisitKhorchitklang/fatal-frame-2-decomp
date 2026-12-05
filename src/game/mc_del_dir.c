#include "zero2.h"

struct MC_DIR_DEL_CTRL
{
    signed char step;
    int port;
    int slot;
    int no;
};

extern MC_DIR_DEL_CTRL mc_dir_del_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardAllFileDelInit(int port, int slot, int no);
int MemoryCardAllFileDelMain(void);
void MemoryCardSetDirName(char *name, int no);
void MemoryCardFileDelInit(int port, int slot, char *name);
int MemoryCardFileDelMain(void);

void MemoryCardDirDelInit(int port, int slot, int no)
{
    mc_dir_del_ctrl.no = no;
    mc_dir_del_ctrl.port = port;
    mc_dir_del_ctrl.slot = slot;
    mc_dir_del_ctrl.step = 0;
}

int MemoryCardDirDelMain(void)
{
    char name[0x15];
    int ret;
    int r;

    memset(name, 0, 0x15);
    ret = 0;
    switch (mc_dir_del_ctrl.step)
    {
    case 0:
        MemoryCardAllFileDelInit(mc_dir_del_ctrl.port, mc_dir_del_ctrl.slot, mc_dir_del_ctrl.no);
        mc_dir_del_ctrl.step = 1;
    case 1:
        r = MemoryCardAllFileDelMain();
        if (r == 1)
        {
            mc_dir_del_ctrl.step = 2;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 2:
        MemoryCardSetDirName(name, mc_dir_del_ctrl.no);
        MemoryCardFileDelInit(mc_dir_del_ctrl.port, mc_dir_del_ctrl.slot, name);
        mc_dir_del_ctrl.step = 3;
    case 3:
        r = MemoryCardFileDelMain();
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
        MemoryCardAssert("Error! MemoryCardDirDelMain");
        break;
    }
    return ret;
}
