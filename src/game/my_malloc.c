#include "zero2.h"

struct _MY_MALLOC
{
    _MY_MALLOC *prev;
    _MY_MALLOC *next;
    int size;
    int free;
    void *base;
};

void my_mallocInit(_MY_MALLOC *m, void *base, int size)
{
    m->base = base;
    m->free = size;
    m->next = 0;
    m->size = 0;
    m->prev = 0;
}

void *my_mallocMalloc(_MY_MALLOC *m, int size, int align)
{
    _MY_MALLOC *p;
    _MY_MALLOC *blk;
    int start;
    int gap;

    if (align < 4)
    {
        align = 4;
    }
    size += 0x10;
    p = m;
    do
    {
        if (p->free >= ((size >> align) + 1) << align)
        {
            if (p->prev == 0)
            {
                start = (int)m->base;
            }
            else
            {
                start = (int)p + p->size;
            }
            blk = (_MY_MALLOC *)((((start >> align) + 1) << align) - 0x10);
            gap = (int)blk - start;
            if (p->next != 0)
            {
                p->next->prev = blk;
            }
            blk->size = size;
            blk->next = p->next;
            blk->prev = p;
            p->next = blk;
            blk->free = p->free - gap - size;
            p->free = gap;
            return (char *)blk + 0x10;
        }
        p = p->next;
    } while (p != 0);
    return 0;
}

void my_mallocFree(_MY_MALLOC *m, void *ptr)
{
    if (ptr == 0)
    {
        return;
    }
    do
    {
        if ((char *)m + 0x10 == ptr)
        {
            if (m->next != 0)
            {
                m->next->prev = m->prev;
            }
            m->prev->next = m->next;
            m->prev->free += m->size + m->free;
            return;
        }
        m = m->next;
    } while (m != 0);
}

int my_mallocQueryTotalFreeMem(_MY_MALLOC *m)
{
    int total = 0;

    do
    {
        total += m->free;
        m = m->next;
    } while (m != 0);
    return total;
}

int my_mallocQueryMaxFreeMem(_MY_MALLOC *m)
{
    int max = 0;

    do
    {
        if (max < m->free)
        {
            max = m->free;
        }
        m = m->next;
    } while (m != 0);
    return max;
}
