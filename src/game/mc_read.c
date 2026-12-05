#include "zero2.h"

struct MC_FILE_READ_CTRL
{
    signed char step;
    signed char retry;
    int fd;
    int size;
    int ret;
    void *buf;
};

extern MC_FILE_READ_CTRL mc_file_read_ctrl;

extern "C" int sceMcRead(int fd, void *buf, int size);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
void MemoryCardFileCloseInit(int fd);
int MemoryCardFileCloseMain(void);
int MemoryCardFileReadReq(int fd, void *buf, int size);

void MemoryCardFileReadInit(int fd, void *buf, int size)
{
    mc_file_read_ctrl.step = 0;
    mc_file_read_ctrl.ret = 0;
    mc_file_read_ctrl.retry = 4;
    mc_file_read_ctrl.fd = fd;
    mc_file_read_ctrl.size = size;
    mc_file_read_ctrl.buf = buf;
}

int MemoryCardFileReadMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_file_read_ctrl.step == 0)
    {
        r = MemoryCardFileReadReq(mc_file_read_ctrl.fd, mc_file_read_ctrl.buf, mc_file_read_ctrl.size);
        if (r == 0)
        {
            mc_file_read_ctrl.step = 1;
        }
        else if (mc_file_read_ctrl.retry > 0)
        {
            if (r == -100)
            {
                MemoryCardAssert("Error! sceMcInit forgets");
            }
            else if (r == -200)
            {
                mc_file_read_ctrl.step = 3;
            }
            else
            {
                mc_file_read_ctrl.retry--;
            }
        }
        else
        {
            mc_file_read_ctrl.ret = 1;
            MemoryCardFileCloseInit(mc_file_read_ctrl.fd);
            mc_file_read_ctrl.step = 2;
        }
    }
    if (mc_file_read_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            if (result >= 0)
            {
                if (mc_file_read_ctrl.size == result)
                {
                    ret = 1;
                }
                else
                {
                    mc_file_read_ctrl.ret = -3;
                    MemoryCardFileCloseInit(mc_file_read_ctrl.fd);
                    mc_file_read_ctrl.step = 2;
                }
            }
            else
            {
                switch (result)
                {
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
            mc_file_read_ctrl.step = 0;
        }
    }
    if (mc_file_read_ctrl.step == 2)
    {
        if (MemoryCardFileCloseMain() != 0)
        {
            ret = mc_file_read_ctrl.ret;
        }
    }
    if (mc_file_read_ctrl.step == 3)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_file_read_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardFileReadReq(int fd, void *buf, int size)
{
    return sceMcRead(fd, buf, size);
}
