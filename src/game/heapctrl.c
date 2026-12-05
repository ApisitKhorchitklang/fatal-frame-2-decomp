#include "zero2.h"

struct _MY_MALLOC
{
    _MY_MALLOC *prev;
    _MY_MALLOC *next;
    int size;
    int free;
    void *base;
};

struct SemaParam
{
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct HEAP_CTRL
{
    _MY_MALLOC m;
    int sema;
};

void my_mallocInit(_MY_MALLOC *m, void *base, int size);
void *my_mallocMalloc(_MY_MALLOC *m, int size, int align);
void my_mallocFree(_MY_MALLOC *m, void *ptr);
int my_mallocQueryTotalFreeMem(_MY_MALLOC *m);
int my_mallocQueryMaxFreeMem(_MY_MALLOC *m);

extern "C" {

int CreateSema(SemaParam *param);
int WaitSema(int sema);
int SignalSema(int sema);

void heapCtrlReset(HEAP_CTRL *h, void *base, int size)
{
    WaitSema(h->sema);
    my_mallocInit(&h->m, base, size);
    SignalSema(h->sema);
}

void heapCtrlInit(HEAP_CTRL *h, void *base, int size)
{
    SemaParam param;

    param.initCount = 1;
    param.maxCount = 1;
    h->sema = CreateSema(&param);
    heapCtrlReset(h, base, size);
}

void *heapCtrlMalloc(HEAP_CTRL *h, int size)
{
    void *p;

    WaitSema(h->sema);
    p = my_mallocMalloc(&h->m, size, 6);
    SignalSema(h->sema);
    return p;
}

void heapCtrlFree(HEAP_CTRL *h, void *ptr)
{
    WaitSema(h->sema);
    my_mallocFree(&h->m, ptr);
    SignalSema(h->sema);
}

int heapCtrlMemSize(HEAP_CTRL *h)
{
    int size;

    WaitSema(h->sema);
    size = my_mallocQueryTotalFreeMem(&h->m);
    SignalSema(h->sema);
    return size;
}

int heapCtrlQueryMaxOneSize(HEAP_CTRL *h)
{
    int size;

    WaitSema(h->sema);
    size = my_mallocQueryMaxFreeMem(&h->m);
    SignalSema(h->sema);
    return size;
}

void *SAFE_MALLOC(HEAP_CTRL *h, int fail, int size)
{
    if (fail != 0)
    {
        while (1)
        {
        }
    }
    return heapCtrlMalloc(h, size);
}

void heapCtrlDrawMemory(void)
{
}

}
