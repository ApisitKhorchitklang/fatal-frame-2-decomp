#include "zero2.h"

extern "C" {

extern int core_voices[2];

void InitSPUVoice(void)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        core_voices[i] = 0;
    }
}

void InitSPUVoiceCore(int core)
{
    core_voices[core] = 0;
}

int GetSPUVoiceCore(int core)
{
    int i;

    for (i = 0; i < 24; i++)
    {
        if (((core_voices[core] >> i) & 1) == 0)
        {
            core_voices[core] |= 1 << i;
            return i;
        }
    }
    return -1;
}

void FreeSPUVoiceCore(int core, int voice)
{
    if (voice != -1)
    {
        core_voices[core] &= ~(1 << voice);
    }
}
}
