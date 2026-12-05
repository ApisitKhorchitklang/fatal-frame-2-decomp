#include "zero2.h"

struct MC_MAKE_FILE_CTRL
{
    signed char step;
    int port;
    int slot;
    int size;
    int fd;
    void *buf;
    char name[0x37];
};

extern MC_MAKE_FILE_CTRL mc_make_file_ctrl;

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" char *strcpy(char *dst, const char *src);
void MemoryCardAssert(char *fmt, ...);
void MemoryCardFileOpenInit(int port, int slot, char *name, int mode);
int MemoryCardFileOpenMain(int *fd);
void MemoryCardFileWriteInit(int fd, void *buf, int size);
int MemoryCardFileWriteMain(void);
void MemoryCardFileCloseInit(int fd);
int MemoryCardFileCloseMain(void);

void MemoryCardMakeNewFileInit(int port, int slot, char *name, void *buf, int size)
{
    mc_make_file_ctrl.port = port;
    mc_make_file_ctrl.slot = slot;
    mc_make_file_ctrl.step = 0;
    mc_make_file_ctrl.size = size;
    mc_make_file_ctrl.fd = -1;
    mc_make_file_ctrl.buf = buf;
    memset(mc_make_file_ctrl.name, 0, 0x37);
    strcpy(mc_make_file_ctrl.name, name);
}

int MemoryCardMakeNewFileMain(void)
{
    int ret = 0;
    int r;

    switch (mc_make_file_ctrl.step)
    {
    case 0:
        MemoryCardFileOpenInit(mc_make_file_ctrl.port, mc_make_file_ctrl.slot, mc_make_file_ctrl.name, 0x203);
        mc_make_file_ctrl.step = 1;
    case 1:
        r = MemoryCardFileOpenMain(&mc_make_file_ctrl.fd);
        if (r == 1)
        {
            mc_make_file_ctrl.step = 2;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 2:
        MemoryCardFileWriteInit(mc_make_file_ctrl.fd, mc_make_file_ctrl.buf, mc_make_file_ctrl.size);
        mc_make_file_ctrl.step = 3;
    case 3:
        r = MemoryCardFileWriteMain();
        if (r == 1)
        {
            mc_make_file_ctrl.step = 4;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    case 4:
        MemoryCardFileCloseInit(mc_make_file_ctrl.fd);
        mc_make_file_ctrl.step = 5;
    case 5:
        r = MemoryCardFileCloseMain();
        if (r == 1)
        {
            ret = 1;
        }
        else if (r < 0)
        {
            ret = r;
        }
        break;
    default:
        MemoryCardAssert("Error! MemoryCardMakeNewFileMain");
        break;
    }
    return ret;
}
