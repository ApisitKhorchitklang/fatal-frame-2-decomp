#include "zero2.h"

struct DRAW_PRI
{
    unsigned int pri;
    unsigned int pkt;
};

extern int ndpri;
extern int ndpkt;
extern DRAW_PRI draw_pri[];

void Reserve2DPacket(unsigned int pri)
{
}

void Reserve2DPacket_Load(void)
{
}

void SortEffectPacket(void)
{
    int i;
    int j;
    unsigned int tmp;

    if (ndpri >= 0x1000 || ndpkt >= 0x2000)
    {
        ndpri = 0;
        ndpkt = 0;
        return;
    }
    for (i = 0; i < ndpri - 1; i++)
    {
        for (j = i + 1; j < ndpri; j++)
        {
            if (draw_pri[i].pri < draw_pri[j].pri)
            {
                tmp = draw_pri[j].pri;
                draw_pri[j].pri = draw_pri[i].pri;
                draw_pri[i].pri = tmp;
                tmp = draw_pri[j].pkt;
                draw_pri[j].pkt = draw_pri[i].pkt;
                draw_pri[i].pkt = tmp;
            }
        }
    }
}
