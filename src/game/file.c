#include "zero2.h"

/* owns: data bss */

struct PLYR_FILE
{
    signed char pocketbook[42];
    signed char scrap[42];
    signed char oldbook[40];
    signed char photograph[26];
    signed char map[10];
};

struct FILE_DAT
{
    int tex_id;
};

extern FILE_DAT file_pocketbook[];
extern FILE_DAT file_scrap[];
extern FILE_DAT file_oldbook[];
extern FILE_DAT file_photograph[];
extern FILE_DAT file_map[];

PLYR_FILE plyr_file __attribute__((section(".bss"), aligned(16)));

signed char *plyr_file_tbl[6] = {
    plyr_file.pocketbook,
    plyr_file.scrap,
    plyr_file.oldbook,
    plyr_file.photograph,
    plyr_file.map,
    0,
};

FILE_DAT *file_dat_tbl[6] = {
    file_pocketbook,
    file_scrap,
    file_oldbook,
    file_photograph,
    file_map,
    0,
};

void PlyrFileInit(int type, int no);
int GetFileTypeMaxNum(int type);
signed char GetPlyrFileState(int type, int no);
int SetPlyrFileState(int type, int no, signed char state);

void AllPlyrFileInit(void)
{
    int type;
    int no;

    for (type = 0; type < 5; type++)
    {
        for (no = 0; no < GetFileTypeMaxNum(type); no++)
        {
            PlyrFileInit(type, no);
        }
    }
}

void PlyrFileInit(int type, int no)
{
    SetPlyrFileState(type, no, 0);
}

int FileGet(int type, int no)
{
    if (GetPlyrFileState(type, no) == 0)
    {
        return SetPlyrFileState(type, no, 1);
    }
}

int FileLost(int type, int no)
{
    if (GetPlyrFileState(type, no) != 0)
    {
        return SetPlyrFileState(type, no, 0);
    }
}

int FileRead(int type, int no)
{
    int ret = 1;

    if (GetPlyrFileState(type, no) == ret)
    {
        SetPlyrFileState(type, no, 2);
    }
    return ret;
}

FILE_DAT *GetFileData(int type, int no)
{
    return &file_dat_tbl[type][no];
}

int GetFileTexId(int type, int no)
{
    return GetFileData(type, no)->tex_id;
}

signed char *GetPlyrFileData(int type, int no)
{
    return &plyr_file_tbl[type][no];
}

signed char GetPlyrFileState(int type, int no)
{
    return *GetPlyrFileData(type, no);
}

int GetPlyrFileTotalNum(int type)
{
    int no;
    int num = 0;

    for (no = 0; no < GetFileTypeMaxNum(type); no++)
    {
        if (GetPlyrFileState(type, no))
        {
            num++;
        }
    }
    return num;
}

int GetFileTypeMaxNum(int type)
{
    static const int file_id_max[] = {42, 42, 40, 26, 10};

    return file_id_max[type];
}

int SetPlyrFileState(int type, int no, signed char state)
{
    *GetPlyrFileData(type, no) = state;
}

void SetSave_PlyrFile(MC_SAVE_DATA *data)
{
    data->size = sizeof(plyr_file);
    data->addr = &plyr_file;
}
