#include "zero2.h"

struct MC_FILE_DEL_CTRL
{
    signed char step;
    signed char retry;
    int port;
    int slot;
    char name[0x37];
};

extern MC_FILE_DEL_CTRL mc_file_del_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
extern "C" int sceMcDelete(int port, int slot, const char *name);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardWarning(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardFileDelReq(int port, int slot, char *name);

void MemoryCardFileDelInit(int port, int slot, char *name)
{
    mc_file_del_ctrl.port = port;
    mc_file_del_ctrl.slot = slot;
    mc_file_del_ctrl.step = 0;
    mc_file_del_ctrl.retry = 4;
    memset(mc_file_del_ctrl.name, 0, 0x37);
    strcpy(mc_file_del_ctrl.name, name);
}

int MemoryCardFileDelMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_file_del_ctrl.step == 0)
    {
        r = MemoryCardFileDelReq(mc_file_del_ctrl.port, mc_file_del_ctrl.slot, mc_file_del_ctrl.name);
        if (r == 0)
        {
            mc_file_del_ctrl.step = 1;
        }
        else if (mc_file_del_ctrl.retry > 0)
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
                mc_file_del_ctrl.step = 2;
            }
            else
            {
                mc_file_del_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_file_del_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            ret = 1;
            if (result != 0)
            {
                if (result == -4)
                {
                    MemoryCardWarning("Warning! MemoryCardFileDelMain");
                }
                else
                {
                    switch (result)
                    {
                    case -6:
                    case -5:
                    case -2:
                        ret = result;
                        break;
                    default:
                        ret = -20;
                        break;
                    }
                }
            }
        }
        else if (r == -1)
        {
            mc_file_del_ctrl.step = 0;
        }
    }
    if (mc_file_del_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_file_del_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardFileDelReq(int port, int slot, char *name)
{
    return sceMcDelete(port, slot, name);
}
