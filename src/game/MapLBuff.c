#include "zero2.h"

struct MAP_LBUFF
{
    int file;
    int cnt;
    int unk8;
};

extern MAP_LBUFF MapLBuffList[66][16];

int FileStGetType(int file);
MAP_LBUFF *MapLBuffGetSpace(int no, int file);

int MapLBuffRegist(int no)
{
    MAP_LBUFF *p = MapLBuffList[no];
    int i;

    for (i = 0; i < 16; i++, p++)
    {
        if (p->file != -1)
        {
            int type = FileStGetType(p->file);

            switch (type)
            {
            case 0:
            case 1:
            case 2:
                break;
            default:
                return -1;
            }
        }
    }
    return 0;
}

int MapLBuffLoad(int no)
{
    MAP_LBUFF *p = MapLBuffList[no];
    int i;

    for (i = 0; i < 16; i++, p++)
    {
        if (p->file != -1)
        {
            int type = FileStGetType(p->file);

            switch (type)
            {
            case 0:
            case 1:
            case 2:
                break;
            default:
                return -1;
            }
        }
    }
    return 0;
}

MAP_LBUFF *MapLBuffGetSpace(int no, int file)
{
    MAP_LBUFF *p = MapLBuffList[no];
    MAP_LBUFF *empty = 0;
    int i;

    for (i = 0; i < 16; i++, p++)
    {
        if (p->file == file)
        {
            return p;
        }
        if (empty == 0 && p->file == -1)
        {
            empty = p;
        }
    }
    if (empty)
    {
        empty->cnt = 0;
        empty->unk8 = 0;
    }
    return empty;
}

int MapLBuffDeleteFile(int no, int file)
{
    MAP_LBUFF *p = MapLBuffGetSpace(no, file);

    if (p == 0)
    {
        return -1;
    }
    if (p->file == -1)
    {
        return -1;
    }
    p->cnt--;
    if (p->cnt <= 0)
    {
        p->file = -1;
    }
    return 0;
}

int MapLBuffSetLoadFile(int no, int file)
{
    MAP_LBUFF *p = MapLBuffGetSpace(no, file);

    if (p == 0)
    {
        return -1;
    }
    p->file = file;
    p->cnt++;
    return 0;
}

void MapLBuffInit(void)
{
    int i;
    int j;

    for (i = 0; i < 66; i++)
    {
        for (j = 0; j < 16; j++)
        {
            MapLBuffList[i][j].file = -1;
            MapLBuffList[i][j].cnt = 0;
            MapLBuffList[i][j].unk8 = 0;
        }
    }
}
