#include "zero2.h"

struct MC_MAKE_DIR_CTRL
{
    signed char step;
    signed char retry;
    int port;
    int slot;
    char name[0x15];
};

extern MC_MAKE_DIR_CTRL mc_make_dir_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
extern "C" int sceMcMkdir(int port, int slot, const char *name);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardMakeNewDirReq(int port, int slot, char *name);

void MemoryCardMakeNewDirInit(int port, int slot, char *name)
{
    mc_make_dir_ctrl.port = port;
    mc_make_dir_ctrl.slot = slot;
    mc_make_dir_ctrl.step = 0;
    mc_make_dir_ctrl.retry = 4;
    memset(mc_make_dir_ctrl.name, 0, 0x15);
    strcpy(mc_make_dir_ctrl.name, name);
}

int MemoryCardMakeNewDirMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_make_dir_ctrl.step == 0)
    {
        r = MemoryCardMakeNewDirReq(mc_make_dir_ctrl.port, mc_make_dir_ctrl.slot, mc_make_dir_ctrl.name);
        if (r == 0)
        {
            mc_make_dir_ctrl.step = 1;
        }
        else if (mc_make_dir_ctrl.retry > 0)
        {
            if (r == -100)
            {
                MemoryCardAssert("Error! sceMcInit forgets");
            }
            else if (r == -210)
            {
                MemoryCardAssert("Error! Directory Name Error!");
            }
            else if (r == -200)
            {
                mc_make_dir_ctrl.step = 2;
                mc_make_dir_ctrl.retry--;
            }
            else
            {
                mc_make_dir_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_make_dir_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            ret = 1;
            if (result != 0)
            {
                ret = -20;
            }
        }
        else if (r == -1)
        {
            mc_make_dir_ctrl.step = 0;
        }
    }
    if (mc_make_dir_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_make_dir_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardMakeNewDirReq(int port, int slot, char *name)
{
    return sceMcMkdir(port, slot, name);
}
