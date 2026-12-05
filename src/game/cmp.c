#include "zero2.h"

extern "C" {

struct CMP_INFO
{
    short type;
    unsigned short size;
};

struct CMP_HEADER
{
    int size;
    int unk4;
    int unpack_size;
    int num;
    char *data;
    CMP_INFO *info;
    int init;
};

void *memcpy(void *dst, const void *src, unsigned int n);
void *SlideDecode(void *src, void *dst, int size);

void *CMP_DecodeOne(CMP_HEADER *head, int no, void *src, void *dst)
{
    if (head->info[no].type == 1)
    {
        return SlideDecode(src, dst, head->info[no].size);
    }
    return memcpy(dst, src, head->info[no].size);
}

int CMP_Decode(CMP_HEADER *head, char *dst)
{
    int i;
    int ofs = 0;

    for (i = 0; i < head->num; i++)
    {
        CMP_DecodeOne(head, i, head->data + ofs, dst);
        dst += head->unpack_size;
        ofs += GetAlignUp(head->info[i].size, 4);
    }
    return head->size;
}

void CMP_Init(CMP_HEADER *head)
{
    if (!head->init)
    {
        head->init = 1;
        head->data = head->data + (int)head;
        head->info = (CMP_INFO *)((char *)head->info + (int)head);
    }
}
}
