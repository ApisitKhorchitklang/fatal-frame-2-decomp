#include "zero2.h"

struct sceMcStDateTime
{
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
};

struct sceMcTblGetDir
{
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify;
    unsigned int FileSizeByte;
    unsigned short AttrFile;
    unsigned short Reserve1;
    unsigned int Reserve2;
    unsigned int PdaAplNo;
    unsigned char EntryName[32];
};

struct MC_DIR_INFO
{
    sceMcTblGetDir tbl[0x12];
    short num;
    char pad[0x3E];
};

struct MC_CHECK_DIR_CTRL
{
    signed char step;
    signed char retry;
    int port;
    int slot;
    char dir[0x37];
};

extern MC_CHECK_DIR_CTRL mc_check_dir_ctrl;
extern MC_DIR_INFO mc_dir_info;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
extern "C" int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);
void MemoryCardAssert(char *fmt, ...);
int MemoryCardExeEndSync(int *result);
int MemoryCardGetDirInfoReq(int port, int slot, char *name);
int GetMemoryCardCheckDirFileNum(void);

void MemoryCardDirInfoCtrlInit(void)
{
    memset(&mc_dir_info, 0, sizeof(mc_dir_info));
}

void MemoryCardGetDirInfoInit(int port, int slot, char *dir)
{
    mc_check_dir_ctrl.port = port;
    mc_check_dir_ctrl.slot = slot;
    mc_check_dir_ctrl.step = 0;
    mc_check_dir_ctrl.retry = 4;
    memset(mc_check_dir_ctrl.dir, 0, 0x37);
    strcpy(mc_check_dir_ctrl.dir, dir);
}

int MemoryCardGetDirInfoMain(void)
{
    int result = 0;
    int ret = 0;
    int r;

    if (mc_check_dir_ctrl.step == 0)
    {
        r = MemoryCardGetDirInfoReq(mc_check_dir_ctrl.port, mc_check_dir_ctrl.slot, mc_check_dir_ctrl.dir);
        if (r == 0)
        {
            mc_check_dir_ctrl.step = 1;
        }
        else if (mc_check_dir_ctrl.retry > 0)
        {
            if (r == -100)
            {
                MemoryCardAssert("Error! sceMcInit forgets");
            }
            else if (r == -210)
            {
                MemoryCardAssert("PATH Error! MemoryCardGetDirInfoMain");
            }
            else if (r == -200)
            {
                mc_check_dir_ctrl.step = 2;
            }
            else
            {
                mc_check_dir_ctrl.retry--;
            }
        }
        else
        {
            ret = -10;
        }
    }
    if (mc_check_dir_ctrl.step == 1)
    {
        r = MemoryCardExeEndSync(&result);
        if (r == 1)
        {
            if (result >= 0)
            {
                mc_dir_info.num = result;
                ret = 1;
            }
            else
            {
                switch (result)
                {
                case -6:
                case -5:
                case -4:
                case -2:
                    ret = result;
                    break;
                default:
                    ret = -20;
                    break;
                }
            }
        }
        else if (r == -1)
        {
            mc_check_dir_ctrl.step = 0;
        }
    }
    if (mc_check_dir_ctrl.step == 2)
    {
        if (MemoryCardExeEndSync(&result) != 0)
        {
            mc_check_dir_ctrl.step = 0;
        }
    }
    return ret;
}

int MemoryCardGetDirInfoReq(int port, int slot, char *name)
{
    return sceMcGetDir(port, slot, name, 0, 0x12, mc_dir_info.tbl);
}

int GetMemoryCardCheckDirFileNum(void)
{
    return mc_dir_info.num;
}

void GetMemoryCardCheckDirEntryName(char *name, int idx)
{
    if (idx >= GetMemoryCardCheckDirFileNum())
    {
        MemoryCardAssert("Error! GetMemoryCardCheckDirEntryName");
    }
    memset(name, 0, 0x37);
    strcpy(name, (char *)mc_dir_info.tbl[idx].EntryName);
}

int GetMemoryCardCheckDirSize(void)
{
    int i;
    int size = 0;

    for (i = 2; i < mc_dir_info.num; i++)
    {
        size += (mc_dir_info.tbl[i].FileSizeByte + 0x3FF) / 0x400;
    }
    size += (mc_dir_info.num - 1) / 2;
    return size + 2;
}
