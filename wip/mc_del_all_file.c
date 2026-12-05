#include "zero2.h"

struct MC_DEL_ALL_FILE_CTRL
{
    signed char step;
    int port;
    int slot;
    int no;
    int idx;
};

extern MC_DEL_ALL_FILE_CTRL mc_del_all_file_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
extern "C" char *strcat(char *dst, const char *src);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardMakeSearchDirPath(char *path, int no);
void MemoryCardGetDirInfoInit(int port, int slot, char *path);
int MemoryCardGetDirInfoMain(void);
void MemoryCardFileDelInit(int port, int slot, char *path);
int MemoryCardFileDelMain(void);
int GetMemoryCardCheckDirFileNum(void);
void MemoryCardSetDirName(char *name, int no);
void GetMemoryCardCheckDirEntryName(char *name, int idx);
void SetMemoryCardDelFilePath(char *dst, int no, int idx);

void MemoryCardAllFileDelInit(int port, int slot, int no)
{
    mc_del_all_file_ctrl.port = port;
    mc_del_all_file_ctrl.slot = slot;
    mc_del_all_file_ctrl.no = no;
    mc_del_all_file_ctrl.step = 0;
    mc_del_all_file_ctrl.idx = 2;
}

int MemoryCardAllFileDelMain(void)
{
    char path[0x37];
    int ret;
    int r;

    memset(path, 0, 0x37);
    ret = 0;
    switch (mc_del_all_file_ctrl.step)
    {
    case 0:
        MemoryCardMakeSearchDirPath(path, mc_del_all_file_ctrl.no);
        MemoryCardGetDirInfoInit(mc_del_all_file_ctrl.port, mc_del_all_file_ctrl.slot, path);
        mc_del_all_file_ctrl.step = 1;
    case 1:
        r = MemoryCardGetDirInfoMain();
        if (r == 1)
        {
            goto next;
        }
        goto err;
    case 2:
        SetMemoryCardDelFilePath(path, mc_del_all_file_ctrl.no, mc_del_all_file_ctrl.idx);
        MemoryCardFileDelInit(mc_del_all_file_ctrl.port, mc_del_all_file_ctrl.slot, path);
        mc_del_all_file_ctrl.step = 3;
    case 3:
        r = MemoryCardFileDelMain();
        if (r == 1)
        {
            mc_del_all_file_ctrl.idx++;
        next:
            if (mc_del_all_file_ctrl.idx >= GetMemoryCardCheckDirFileNum())
            {
                ret = 1;
            }
            else
            {
                mc_del_all_file_ctrl.step = 2;
            }
            break;
        }
    err:
        if (r < 0)
        {
            ret = r;
        }
        break;
    default:
        MemoryCardAssert("Error! MemoryCardAllFileDelMain");
        break;
    }
    return ret;
}

void SetMemoryCardDelFilePath(char *dst, int no, int idx)
{
    char path[0x37] = "/";
    char entry[0x37];
    char dir[0x15];

    memset(entry, 0, 0x37);
    memset(dir, 0, 0x15);
    memset(entry, 0, 0x37);
    memset(dst, 0, 0x37);
    MemoryCardSetDirName(dir, no);
    GetMemoryCardCheckDirEntryName(entry, idx);
    strcat(path, dir);
    strcat(path, "/");
    strcat(path, entry);
    strcpy(dst, path);
}
