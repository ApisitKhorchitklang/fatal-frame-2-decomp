#include "zero2.h"

struct sceMcIconSys
{
    int data[0xF1];
};

struct MC_ICON_SYS_CTRL
{
    signed char step;
    int port;
    int slot;
    int no;
    sceMcIconSys icon;
};

extern MC_ICON_SYS_CTRL mc_icon_sys_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
void MemoryCardAssert(char *fmt, ...);
sceMcIconSys MemoryCardSetIconSysData(int no);
void MemoryCardSetIconSysPath(char *path, int no);
void MemoryCardMakeNewFileInit(int port, int slot, char *name, void *buf, int size);
int MemoryCardMakeNewFileMain(void);

void MemoryCardIconSysInit(int port, int slot, int no)
{
    mc_icon_sys_ctrl.port = port;
    mc_icon_sys_ctrl.slot = slot;
    mc_icon_sys_ctrl.step = 0;
    mc_icon_sys_ctrl.no = no;
    mc_icon_sys_ctrl.icon = MemoryCardSetIconSysData(no);
}

int MemoryCardIconSysMain(void)
{
    char path[0x37];
    int ret;
    int r;

    memset(path, 0, 0x37);
    ret = 0;
    switch (mc_icon_sys_ctrl.step)
    {
    case 0:
        MemoryCardSetIconSysPath(path, mc_icon_sys_ctrl.no);
        MemoryCardMakeNewFileInit(mc_icon_sys_ctrl.port, mc_icon_sys_ctrl.slot, path, &mc_icon_sys_ctrl.icon,
                                  sizeof(sceMcIconSys));
        mc_icon_sys_ctrl.step = 1;
    case 1:
        r = MemoryCardMakeNewFileMain();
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
        MemoryCardAssert("Error! MemoryCardIconSysMain");
        break;
    }
    return ret;
}
