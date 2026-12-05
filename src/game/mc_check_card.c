#include "zero2.h"

struct MC_INFO
{
    int port;
    int slot;
    int type;
    int free;
    int format;
};

struct MC_CHECK_CARD_CTRL
{
    signed char step;
    signed char retry;
    signed char unformat;
    int port;
    int slot;
};

struct MC_CHECK_CARD_EVERY_FRAME
{
    int port;
    int slot;
};

extern MC_INFO mc_info;
extern MC_CHECK_CARD_CTRL mc_check_card_ctrl;
extern MC_CHECK_CARD_EVERY_FRAME mc_check_card_every_frame;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardGetCardInfoReq(int port, int slot);
int GetAccessMemoryCardType(void);
int GetAccessMemoryCardFormat(void);
void MemoryCardGetCardInfoInit(int port, int slot);
int MemoryCardGetCardInfoMain(void);

void MemoryCardInfoCtrlInit(void)
{
    memset(&mc_info, 0, sizeof(mc_info));
    mc_info.port = -1;
    mc_info.slot = -1;
}

void MemoryCardGetCardInfoInit(int port, int slot)
{
    mc_check_card_ctrl.slot = slot;
    mc_check_card_ctrl.retry = 4;
    mc_check_card_ctrl.port = port;
    mc_check_card_ctrl.unformat = 0;
    mc_check_card_ctrl.step = 0;
}

void MemoryCardCheckEveryFrameInit(int port, int slot)
{
    mc_check_card_every_frame.port = port;
    mc_check_card_every_frame.slot = slot;
    MemoryCardGetCardInfoInit(port, slot);
}

int MemoryCardGetCardInfoMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_check_card_ctrl.step == 0)
    {
        r = MemoryCardGetCardInfoReq(mc_check_card_ctrl.port, mc_check_card_ctrl.slot);
        if (r == 0)
        {
            mc_check_card_ctrl.step = 1;
        }
        else if (mc_check_card_ctrl.retry > 0)
        {
            if (r == -100)
            {
                MemoryCardAssert("Error! sceMcInit forgets");
            }
            else if (r == -210)
            {
                MemoryCardAssert("PATH Error! MemoryCardGetCardInfoMain");
            }
            else if (r == -200)
            {
                mc_check_card_ctrl.step = 2;
            }
            else
            {
                mc_check_card_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_check_card_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            if (GetAccessMemoryCardType() == 2)
            {
                if (GetAccessMemoryCardFormat() == 1)
                {
                    if (result == 0)
                    {
                        ret = 1;
                    }
                    else switch (result)
                    {
                    case -2:
                        if (mc_check_card_ctrl.unformat > 0)
                        {
                            ret = -2;
                        }
                        else
                        {
                            mc_check_card_ctrl.unformat = 1;
                            mc_check_card_ctrl.step = 0;
                        }
                        break;
                    case -1:
                    case -5:
                        ret = result;
                        break;
                    default:
                        ret = -20;
                        break;
                    }
                }
                else if (mc_check_card_ctrl.unformat > 0)
                {
                    ret = -2;
                }
                else
                {
                    mc_check_card_ctrl.unformat = 1;
                    mc_check_card_ctrl.step = 0;
                }
            }
            else
            {
                ret = -20;
            }
        }
        else if (r == -1)
        {
            mc_check_card_ctrl.step = 0;
        }
    }
    if (mc_check_card_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_check_card_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardGetCardInfoReq(int port, int slot)
{
    mc_info.port = port;
    mc_info.slot = slot;
    return sceMcGetInfo(port, slot, &mc_info.type, &mc_info.free, &mc_info.format);
}

int MemoryCardCheckEveryFrameMain(void)
{
    int ret = 0;
    int r = MemoryCardGetCardInfoMain();

    if (r == 1)
    {
        MemoryCardGetCardInfoInit(mc_check_card_every_frame.port, mc_check_card_every_frame.slot);
        ret = 1;
    }
    else if (r < 0)
    {
        ret = r;
    }
    return ret;
}

int GetAccessMemoryCardPort(void)
{
    if ((unsigned int)mc_info.port < 2)
    {
        return mc_info.port;
    }
    return -1;
}

int GetAccessMemoryCardSlot(void)
{
    if ((unsigned int)mc_info.slot < 2)
    {
        return mc_info.slot;
    }
    return -1;
}

int GetAccessMemoryCardType(void)
{
    return mc_info.type;
}

int GetAccessMemoryCardFreeCluster(void)
{
    return mc_info.free;
}

int GetAccessMemoryCardFormat(void)
{
    return mc_info.format;
}
