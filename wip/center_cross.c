#include "zero2.h"

struct SPRT_DAT
{
    int w;
    int h;
    char work[0x18];
};

struct ENE_WRK
{
    char unk0[0x300];
    unsigned long sta;
    char unk308[0xC4];
    unsigned int tr_flg;
    char unk3D0[0x7E];
    short scr_x;
    short scr_y;
    char unk452[0x2E];
};

struct PLYR_WRK
{
    char unk0[0x120];
    short scr_x;
    short scr_y;
};

struct CROSS_DAT
{
    int cnt;
    short x;
    short y;
    unsigned char alpha;
};

class CCenterCross
{
public:
    CROSS_DAT dat[10];

    void Work(void);
    void Draw(int x, int y, int alpha);
};

extern ENE_WRK ene_wrk[];
extern PLYR_WRK plyr_wrk;
extern SPRT_DAT n_finder_dat[];

int IsActEnemy(int no);
void DispChara(int no, unsigned char type, float x, float y, unsigned char unk4, unsigned char alpha, unsigned char unk6, unsigned char unk7);

void CCenterCross::Work(void)
{
    PLYR_WRK *pw = &plyr_wrk;
    ENE_WRK *ew = ene_wrk;
    CROSS_DAT *cd = dat;
    int i;

    for (i = 0; i < 10; i++, ew++, cd++)
    {
        if ((ew->sta & 0x80) && !(ew->tr_flg & 0x40))
        {
            int cnt;

            cd->x = ew->scr_x;
            cnt = cd->cnt + 1;
            if (cnt >= 10)
            {
                cnt = 10;
            }
            cd->cnt = cnt;
            cd->y = ew->scr_y;
        }
        else
        {
            int cnt = cd->cnt - 1;

            if (cnt < 0)
            {
                cnt = 0;
            }
            cd->cnt = cnt;
            if (cd->cnt <= 0)
            {
                cd->x = pw->scr_x;
                cd->y = pw->scr_y;
            }
        }
    }
}

void CCenterCross::Draw(int x, int y, int alpha)
{
    int i;
    int num = 0;
    int div = 10;

    for (i = 0; i < 10; i++)
    {
        float fx;
        float fy;
        int a;

        if (ene_wrk[i].tr_flg & 0x40)
        {
            continue;
        }
        fx = (float)(((dat[i].x - plyr_wrk.scr_x) * dat[i].cnt) / div + plyr_wrk.scr_x)
            - (float)(plyr_wrk.scr_x - n_finder_dat[56].w) + (float)x;
        fy = (float)(((dat[i].y - plyr_wrk.scr_y) * dat[i].cnt) / div + plyr_wrk.scr_y)
            - (float)(plyr_wrk.scr_y - n_finder_dat[56].h) + (float)y;
        if (IsActEnemy(i))
        {
            a = dat[i].alpha + 8;
            if (a >= alpha)
            {
                a = alpha;
            }
        }
        else
        {
            a = dat[i].alpha - 8;
            if (a < 0)
            {
                a = 0;
            }
        }
        dat[i].alpha = a;
        if (dat[i].alpha)
        {
            DispChara(0x38, 3, fx, fy, 6, dat[i].alpha, 0, 4);
            num++;
        }
    }
    if (num == 0)
    {
        DispChara(0x38, 2, x, y, 6, alpha, 0, 4);
    }
}
