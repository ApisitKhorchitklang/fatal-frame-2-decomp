#include "zero2.h"

/* owns: sbss */

struct AUTO_BD_WRK
{
    int state;
    int unk4;
    int unk8;
    int bank_id;
    int buf_id;
    short unk14;
    short unk16;
    int unk18;
    int unk1C;
    float pos[4];
    float vec1[4];
    float vec2[4];
    long vol : 32;
    unsigned int use_pos : 1;
    unsigned int flg1 : 1;
    unsigned int flg2 : 1;
    int unk58;
    int unk5C;
};

struct SND_3D_PTR
{
    float *pos;
    float *vec1;
    float *vec2;
};

extern "C" {
void *memset(void *p, int c, unsigned int n);
void sceVu0CopyVector(float *dst, float *src);
int SndBankNew(int file, int no, int unk);
int SndBankIsReady(int id);
int SndBankIsLoopSnd(int id, int no);
int SndBankPlay(int id, int no, int flg1, int flg2, short a, short b, int vol, SND_3D_PTR *p);
int SndBufIsPlaying(int id);
void SndBankRelease(int id);

int snd_utilGetOneWrkSize(void);
void *snd_utilAutoBDInit(void *wrk, int max);
int snd_utilAutoRelease(int buf, int bank);
int snd_utilAutoBDPlay(int file, int no, unsigned int flg1, unsigned int flg2, int a, int b, int vol, SND_3D_PTR *p);
void snd_utilAutoBDMain(void);
int GetVacantAutoBDWrk(void);
}

AUTO_BD_WRK *auto_bd_wrk __attribute__((section(".sbss")));
int auto_bd_wrk_max __attribute__((section(".sbss")));

static inline int GetVacant(void)
{
    int i;

    for (i = 0; i < auto_bd_wrk_max; i++)
    {
        if (auto_bd_wrk[i].state == 0)
        {
            return i;
        }
    }
    return -1;
}

int snd_utilGetOneWrkSize(void)
{
    return sizeof(AUTO_BD_WRK);
}

void *snd_utilAutoBDInit(void *wrk, int max)
{
    int i;
    void *end;

    auto_bd_wrk_max = max;
    auto_bd_wrk = (AUTO_BD_WRK *)wrk;
    end = (char *)wrk + snd_utilGetOneWrkSize() * max;
    for (i = 0; i < auto_bd_wrk_max; i++)
    {
        auto_bd_wrk[i].state = 0;
    }
    return end;
}

int snd_utilAutoRelease(int buf, int bank)
{
    int i = GetVacant();

    if (i < 0)
    {
        return 1;
    }
    auto_bd_wrk[i].bank_id = bank;
    auto_bd_wrk[i].state = 3;
    auto_bd_wrk[i].buf_id = buf;
    return 0;
}

int snd_utilAutoBDPlay(int file, int no, unsigned int flg1, unsigned int flg2, int a, int b, int vol, SND_3D_PTR *p)
{
    int i = GetVacant();
    AUTO_BD_WRK *w;

    if (i < 0)
    {
        return 1;
    }
    w = &auto_bd_wrk[i];
    w->flg1 = flg1;
    w->flg2 = flg2;
    w->unk16 = a;
    w->unk14 = b;
    w->vol = vol;
    if (p)
    {
        w->use_pos = 1;
        sceVu0CopyVector(w->pos, p->pos);
        if (p->vec1)
        {
            sceVu0CopyVector(auto_bd_wrk[i].vec1, p->vec1);
        }
        if (p->vec2)
        {
            sceVu0CopyVector(auto_bd_wrk[i].vec2, p->vec2);
        }
    }
    else
    {
        w->use_pos = 0;
    }
    auto_bd_wrk[i].bank_id = SndBankNew(file, no, -1);
    auto_bd_wrk[i].state = 2;
    return 0;
}

void snd_utilAutoBDMain(void)
{
    int i;
    SND_3D_PTR ptr;
    SND_3D_PTR *pp;

    for (i = 0; i < auto_bd_wrk_max; i++)
    {
        switch (auto_bd_wrk[i].state)
        {
        case 2:
            if (SndBankIsReady(auto_bd_wrk[i].bank_id))
            {
                pp = 0;
                if (auto_bd_wrk[i].use_pos)
                {
                    memset(&ptr, 0, sizeof(ptr));
                    pp = &ptr;
                    ptr.pos = auto_bd_wrk[i].pos;
                    ptr.vec1 = auto_bd_wrk[i].vec1;
                    ptr.vec2 = auto_bd_wrk[i].vec2;
                }
                if (SndBankIsLoopSnd(auto_bd_wrk[i].bank_id, 0))
                {
                    goto release;
                }
                auto_bd_wrk[i].buf_id = SndBankPlay(auto_bd_wrk[i].bank_id, 0, auto_bd_wrk[i].flg1, auto_bd_wrk[i].flg2,
                                                    auto_bd_wrk[i].unk16, auto_bd_wrk[i].unk14, auto_bd_wrk[i].vol, pp);
                auto_bd_wrk[i].state = 3;
            }
            break;
        case 3:
            if (SndBufIsPlaying(auto_bd_wrk[i].buf_id) == 0)
            {
            release:
                SndBankRelease(auto_bd_wrk[i].bank_id);
                auto_bd_wrk[i].state = 0;
            }
            break;
        }
    }
}

int GetVacantAutoBDWrk(void)
{
    return GetVacant();
}
