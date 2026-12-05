#include "zero2.h"

/* owns: sbss */

extern int ev_se_reg_files[66][5];
extern int sb_ids[2][5];
int ev_se_toggle __attribute__((section(".sbss")));

extern "C" {
void SndBankRelease(int id);
int SndBankGetFileNo(int id, int *no);
int SndBankNew(int file, int no, int unk);
int SndBankIsReady(int id);
}

void ev_seInit(void)
{
    int i, j;

    for (i = 0; i < 66; i++)
    {
        for (j = 0; j < 5; j++)
        {
            ev_se_reg_files[i][j] = -1;
        }
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 5; j++)
        {
            sb_ids[i][j] = -1;
        }
    }
    ev_se_toggle = 0;
}

void ev_seSetSave(MC_SAVE_DATA *s)
{
    s->size = sizeof(ev_se_reg_files);
    s->addr = ev_se_reg_files;
}

void ev_seRelease(void)
{
    int i, j;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 5; j++)
        {
            if (sb_ids[i][j] >= 0)
            {
                SndBankRelease(sb_ids[i][j]);
                sb_ids[i][j] = -1;
            }
        }
    }
    ev_se_toggle = 0;
}

void ev_seRegisterFile(int room, int file)
{
    int j;

    for (j = 0; j < 5; j++)
    {
        if (ev_se_reg_files[room][j] == -1)
        {
            ev_se_reg_files[room][j] = file;
            return;
        }
    }
}

void ev_seDeleteFile(int room, int file)
{
    int j;

    for (j = 0; j < 5; j++)
    {
        if (ev_se_reg_files[room][j] == file)
        {
            for (; j < 4; j++)
            {
                ev_se_reg_files[room][j] = ev_se_reg_files[room][j + 1];
            }
            ev_se_reg_files[room][j] = -1;
            return;
        }
    }
}

int ev_seGetBankID(int file)
{
    int i, j;
    int id;
    int no;

    for (j = 0; j < 5; j++)
    {
        for (i = 0; i < 2; i++)
        {
            id = sb_ids[i][j];
            if (id >= 0 && SndBankGetFileNo(id, &no) == 4 && no == file)
            {
                return id;
            }
        }
    }
    return -1;
}

void ev_seChangeRoom(int room)
{
    int j;
    int f;

    for (j = 0; j < 5; j++)
    {
        if (sb_ids[ev_se_toggle][j] >= 0)
        {
            SndBankRelease(sb_ids[ev_se_toggle][j]);
            sb_ids[ev_se_toggle][j] = -1;
        }
    }
    for (j = 0; j < 5; j++)
    {
        f = ev_se_reg_files[room][j];
        if (f >= 0)
        {
            sb_ids[ev_se_toggle][j] = SndBankNew(f, f - 1, -1);
        }
    }
    ev_se_toggle ^= 1;
}

int ev_seIsReady(void)
{
    int j;
    int ret = 1;
    int id;

    for (j = 0; j < 5; j++)
    {
        id = sb_ids[ev_se_toggle ^ 1][j];
        if (id >= 0)
        {
            ret &= SndBankIsReady(id);
        }
    }
    return ret;
}
