#include "zero2.h"

struct MC_FILE_OPEN_CTRL
{
    signed char step;
    signed char retry;
    int port;
    int slot;
    int mode;
    char *name;
};

extern MC_FILE_OPEN_CTRL mc_file_open_ctrl;

extern "C" int sceMcOpen(int port, int slot, const char *name, int mode);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardFileOpenReq(int port, int slot, char *name, int mode);

void MemoryCardFileOpenInit(int port, int slot, char *name, int mode)
{
    mc_file_open_ctrl.step = 0;
    mc_file_open_ctrl.retry = 4;
    mc_file_open_ctrl.port = port;
    mc_file_open_ctrl.slot = slot;
    mc_file_open_ctrl.mode = mode;
    mc_file_open_ctrl.name = name;
}

int MemoryCardFileOpenMain(int *fd)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_file_open_ctrl.step == 0)
    {
        *fd = -1;
        r = MemoryCardFileOpenReq(mc_file_open_ctrl.port, mc_file_open_ctrl.slot, mc_file_open_ctrl.name,
                                  mc_file_open_ctrl.mode);
        if (r == 0)
        {
            mc_file_open_ctrl.step = 1;
        }
        else if (mc_file_open_ctrl.retry > 0)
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
                mc_file_open_ctrl.step = 2;
                mc_file_open_ctrl.retry--;
            }
            else
            {
                mc_file_open_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_file_open_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            if (result >= 0)
            {
                *fd = result;
                ret = 1;
            }
            else
            {
                switch (result)
                {
                case -7:
                case -5:
                case -4:
                case -3:
                case -2:
                    ret = result;
                    break;
                default:
                    ret = -20;
                    break;
                }
            }
        }
        else if (r == -1)
        {
            mc_file_open_ctrl.step = 0;
        }
    }
    if (mc_file_open_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_file_open_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardFileOpenReq(int port, int slot, char *name, int mode)
{
    return sceMcOpen(port, slot, name, mode);
}
