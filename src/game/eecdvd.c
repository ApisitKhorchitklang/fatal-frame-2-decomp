#include "zero2.h"

extern "C" {
int GetFileSize(int no);
int FileLoadReqEE(int no, unsigned int addr, int mode, int unk3, int unk4);
int AllFileLoadIsEnd(void);
int FileLoadIsEnd(int id);
}

int LoadReq(int no, unsigned int addr)
{
    if (GetFileSize(no) != 0)
    {
        return FileLoadReqEE(no, addr, 6, 0, 0);
    }
    return -1;
}

unsigned int LoadReqGetAddr(int no, unsigned int addr, int *id)
{
    int size = GetAlignUp(GetFileSize(no), 6);
    int ret = -1;

    if (size)
    {
        ret = FileLoadReqEE(no, addr, 6, 0, 0);
    }
    if (id)
    {
        *id = ret;
    }
    return size + addr;
}

int LoadReqSe(int no, unsigned char type)
{
    return 0;
}

int IsLoadEndAll(void)
{
    return AllFileLoadIsEnd();
}

int IsLoadEnd(int id)
{
    return FileLoadIsEnd(id);
}
