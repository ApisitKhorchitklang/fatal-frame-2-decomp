#include "zero2.h"

unsigned int *g3dDmaOpenPacket(void);
void g3dDmaClosePacket(const void *p);
int g3dDmaLoadVu1MicroProgram(const unsigned int *prog, int no);

int gra3dSetVif1Code_CallMicroSubroutine2(void *buf, const unsigned int *addr)
{
    unsigned int *p = (unsigned int *)buf;

    p[0] = ((unsigned int)addr >> 3) | 0x14000000;
    p[2] = 0x11000000;
    p[1] = 0x17000000;
    p[3] = 0x17000000;
    return 1;
}

int gra3dSetVif1Code_Unpack(int *p, int addr, int num, int mode)
{
    p[2] = 0x1000404;
    p[0] = 0;
    p[1] = 0;
    p[3] = addr | (num << 16) | ((mode | 0x60) << 24);
    return 1;
}

int gra3dDmaLoadVu1MicroProgram(const unsigned int *prog, int no)
{
    return g3dDmaLoadVu1MicroProgram(prog, 0);
}

void gra3dCallMicroSubroutine1(const unsigned int *addr)
{
    unsigned int *p = g3dDmaOpenPacket();

    p[0] = 0x11000000;
    p[2] = 0x11000000;
    p[3] = 0x17000000;
    p[1] = ((unsigned int)addr >> 3) | 0x14000000;
    g3dDmaClosePacket(p + 4);
}

void gra3dCallMicroSubroutine2(const unsigned int *addr)
{
    unsigned int *p = g3dDmaOpenPacket();

    p[0] = ((unsigned int)addr >> 3) | 0x14000000;
    p[2] = 0x11000000;
    p[1] = 0x17000000;
    p[3] = 0x17000000;
    g3dDmaClosePacket(p + 4);
}

void gra3dCallMicroSubroutine3(const unsigned int *addr)
{
    unsigned int *p = g3dDmaOpenPacket();

    p[0] = ((unsigned int)addr >> 3) | 0x15000000;
    p[1] = 0x11000000;
    p[2] = 0x17000000;
    p[3] = 0x17000000;
    g3dDmaClosePacket(p + 4);
}

void gra3dCallMicroSubroutine4(const unsigned int *addr)
{
    unsigned int *p = g3dDmaOpenPacket();

    p[0] = ((unsigned int)addr >> 3) | 0x14000000;
    p[2] = 0x11000000;
    p[1] = 0x17000000;
    p[3] = 0x17000000;
    g3dDmaClosePacket(p + 4);
}
