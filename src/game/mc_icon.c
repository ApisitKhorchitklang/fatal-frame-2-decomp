#include "zero2.h"

/* owns: sdata */

struct MC_ICON_CTRL
{
    signed char step;
    int port;
    int slot;
    int type;
    int no;
};

extern MC_ICON_CTRL mc_icon_ctrl;
void *icon_data_addr = 0;

extern "C" void *memset(void *dst, int c, unsigned int n);
void MemoryCardAssert(char *fmt, ...);
int GetIconDataSize(int type, int no);
void *GetDataMemoryArea(int size);
void LiberateDataMemoryArea(void *addr);
int GetIconDataLabel(int type, int no);
void MemoryCardDataLoadReq(void *addr, int label);
int MemoryCardDataLoadWait(void);
void MemoryCardSetIconFilePath(char *path, int type, int no);
void MemoryCardMakeNewFileInit(int port, int slot, char *path, void *buf, int size);
int MemoryCardMakeNewFileMain(void);
void LiberateMemoryCardIconDataMem(void);

void MemoryCardIconInit(int port, int slot, int type, int no)
{
    mc_icon_ctrl.port = port;
    mc_icon_ctrl.slot = slot;
    mc_icon_ctrl.type = type;
    mc_icon_ctrl.step = 0;
    mc_icon_ctrl.no = no;
    LiberateMemoryCardIconDataMem();
}

int MemoryCardIconMain(void)
{
    char path[0x37];
    int ret;
    int r;

    memset(path, 0, 0x37);
    ret = 0;
    switch (mc_icon_ctrl.step)
    {
    case 0:
        icon_data_addr = GetDataMemoryArea(GetIconDataSize(mc_icon_ctrl.type, mc_icon_ctrl.no));
        MemoryCardDataLoadReq(icon_data_addr, GetIconDataLabel(mc_icon_ctrl.type, mc_icon_ctrl.no));
        mc_icon_ctrl.step = 1;
    case 1:
        if (MemoryCardDataLoadWait() != 0)
        {
            mc_icon_ctrl.step = 2;
        }
        break;
    case 2:
        MemoryCardSetIconFilePath(path, mc_icon_ctrl.type, mc_icon_ctrl.no);
        MemoryCardMakeNewFileInit(mc_icon_ctrl.port, mc_icon_ctrl.slot, path, icon_data_addr,
                                  GetIconDataSize(mc_icon_ctrl.type, mc_icon_ctrl.no));
        mc_icon_ctrl.step = 3;
    case 3:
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
        MemoryCardAssert("Error! MemoryCardIconMain");
        break;
    }
    if (ret != 0)
    {
        LiberateMemoryCardIconDataMem();
    }
    return ret;
}

void LiberateMemoryCardIconDataMem(void)
{
    if (icon_data_addr != 0)
    {
        LiberateDataMemoryArea(icon_data_addr);
        icon_data_addr = 0;
    }
}
