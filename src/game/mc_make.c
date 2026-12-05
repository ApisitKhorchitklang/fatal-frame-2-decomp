#include "zero2.h"

struct MC_NEW_MAKE_CTRL
{
    signed char step;
    int port;
    int slot;
    int no;
    void *buf;
    int size;
};

extern MC_NEW_MAKE_CTRL mc_new_make_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardSetDirName(char *name, int no);
void MemoryCardMakeNewDirInit(int port, int slot, char *name);
int MemoryCardMakeNewDirMain(void);
void MemoryCardAllFileMakeInit(int port, int slot, int no, void *buf, int size);
int MemoryCardAllFileMakeMain(void);

void MemoryCardNewMakeInit(int port, int slot, int no, void *buf, int size)
{
    mc_new_make_ctrl.port = port;
    mc_new_make_ctrl.slot = slot;
    mc_new_make_ctrl.no = no;
    mc_new_make_ctrl.step = 0;
    mc_new_make_ctrl.buf = buf;
    mc_new_make_ctrl.size = size;
    if (buf == 0)
    {
        MemoryCardAssert("Error! %s Buff Addr NULL!!", __FUNCTION__);
    }
}

int MemoryCardNewMakeMain(void)
{
    char name[0x15];
    int ret;
    int r;

    memset(name, 0, 0x15);
    ret = 0;
    switch (mc_new_make_ctrl.step)
    {
    case 0:
        MemoryCardSetDirName(name, mc_new_make_ctrl.no);
        MemoryCardMakeNewDirInit(mc_new_make_ctrl.port, mc_new_make_ctrl.slot, name);
        mc_new_make_ctrl.step = 1;
    case 1:
        r = MemoryCardMakeNewDirMain();
        if (r == 1)
        {
            mc_new_make_ctrl.step = 2;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 2:
        MemoryCardAllFileMakeInit(mc_new_make_ctrl.port, mc_new_make_ctrl.slot, mc_new_make_ctrl.no,
                                  mc_new_make_ctrl.buf, mc_new_make_ctrl.size);
        mc_new_make_ctrl.step = 3;
    case 3:
        r = MemoryCardAllFileMakeMain();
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
        MemoryCardAssert("Error! MemoryCardNewMakeMain");
        break;
    }
    return ret;
}
