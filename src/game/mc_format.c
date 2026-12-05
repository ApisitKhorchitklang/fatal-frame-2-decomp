#include "zero2.h"

struct MC_FORMAT_CTRL
{
    signed char step;
    signed char retry;
    int port;
    int slot;
};

extern MC_FORMAT_CTRL mc_format_ctrl;

extern "C" int sceMcFormat(int port, int slot);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardFormatReq(int port, int slot);

void MemoryCardFormatInit(int port, int slot)
{
    mc_format_ctrl.slot = slot;
    mc_format_ctrl.retry = 4;
    mc_format_ctrl.port = port;
    mc_format_ctrl.step = 0;
}

int MemoryCardFormatMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_format_ctrl.step == 0)
    {
        r = MemoryCardFormatReq(mc_format_ctrl.port, mc_format_ctrl.slot);
        if (r == 0)
        {
            mc_format_ctrl.step = 1;
        }
        else if (mc_format_ctrl.retry > 0)
        {
            if (r == -100)
            {
                MemoryCardAssert("Error! sceMcInit forgets");
            }
            else if (r == -200)
            {
                mc_format_ctrl.step = 2;
                mc_format_ctrl.retry--;
            }
            else
            {
                mc_format_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_format_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            if (result == 0)
            {
                ret = 1;
            }
            else if (result == -5)
            {
                ret = result;
            }
            else
            {
                ret = -20;
            }
        }
        else if (r == -1)
        {
            mc_format_ctrl.step = 0;
        }
    }
    if (mc_format_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_format_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardFormatReq(int port, int slot)
{
    return sceMcFormat(port, slot);
}
