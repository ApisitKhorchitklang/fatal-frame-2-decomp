#include "zero2.h"

extern "C" {

struct DEF_HANDLER_WORK
{
    char pad[0x40];
    char *dec;
};

void sceIpuStopDMA(void *state);
void sceIpuRestartDMA(void *state);

int _defStopDMA(DEF_HANDLER_WORK *work)
{
    sceIpuStopDMA(work->dec + 0x68);
    return 1;
}

int _defRestartDMA(DEF_HANDLER_WORK *work)
{
    sceIpuRestartDMA(work->dec + 0x68);
    return 1;
}
}
