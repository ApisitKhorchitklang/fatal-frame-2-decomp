#include "zero2.h"

struct MC_FILE_CLOSE_CTRL
{
    signed char step;
    signed char retry;
    int fd;
};

extern MC_FILE_CLOSE_CTRL mc_file_close_ctrl;

extern "C" int sceMcClose(int fd);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardFileCloseReq(int fd);

void MemoryCardFileCloseInit(int fd)
{
    mc_file_close_ctrl.step = 0;
    mc_file_close_ctrl.retry = 4;
    mc_file_close_ctrl.fd = fd;
}

int MemoryCardFileCloseMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_file_close_ctrl.step == 0)
    {
        r = MemoryCardFileCloseReq(mc_file_close_ctrl.fd);
        if (r == 0)
        {
            mc_file_close_ctrl.step = 1;
        }
        else if (mc_file_close_ctrl.retry > 0)
        {
            if (r == -100)
            {
                MemoryCardAssert("Error! sceMcInit forgets");
            }
            else if (r == -200)
            {
                mc_file_close_ctrl.retry--;
                mc_file_close_ctrl.step = 2;
            }
            else
            {
                mc_file_close_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_file_close_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            if (result == 0)
            {
                ret = 1;
            }
            else
            {
                switch (result)
                {
                case -5:
                case -4:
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
            mc_file_close_ctrl.step = 0;
        }
    }
    if (mc_file_close_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_file_close_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardFileCloseReq(int fd)
{
    return sceMcClose(fd);
}
