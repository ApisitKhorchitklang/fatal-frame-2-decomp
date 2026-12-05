#include "zero2.h"

struct HEAP_WRK
{
    char work[0x40];
};

typedef void (*MEM_DRAW_FUNC)(int, int, int, int, int);

extern "C" {
void heapCtrlInit(HEAP_WRK *wrk, void *addr, int size);
void heapCtrlReset(HEAP_WRK *wrk, void *addr, int size);
void *SAFE_MALLOC(HEAP_WRK *wrk, int flag, int size);
void heapCtrlFree(HEAP_WRK *wrk, void *p);
void heapCtrlDrawMemory(HEAP_WRK *wrk, MEM_DRAW_FUNC f0, MEM_DRAW_FUNC f1, int x, int y, int w, int h);
int heapCtrlQueryMaxOneSize(HEAP_WRK *wrk);
int heapCtrlMemSize(HEAP_WRK *wrk, int free);
}

extern HEAP_WRK mem_util_heap_wrk;

void mem_utilInit(void *addr, int size)
{
    heapCtrlInit(&mem_util_heap_wrk, addr, size);
}

void mem_utilReset(void *addr, int size)
{
    heapCtrlReset(&mem_util_heap_wrk, addr, size);
}

void *mem_utilGetMem(int size)
{
    return SAFE_MALLOC(&mem_util_heap_wrk, 0, size);
}

void mem_utilFreeMem(void *p)
{
    if (p)
    {
        heapCtrlFree(&mem_util_heap_wrk, p);
    }
}

void mem_utiDrawMemory(MEM_DRAW_FUNC f0, MEM_DRAW_FUNC f1, int x, int y, int w, int h)
{
    heapCtrlDrawMemory(&mem_util_heap_wrk, f0, f1, x, y, w, h);
}

int mem_utilQueryMaxFreeSize(void)
{
    return heapCtrlQueryMaxOneSize(&mem_util_heap_wrk);
}

int mem_utilQueryTotalFreeSize(void)
{
    return heapCtrlMemSize(&mem_util_heap_wrk, 1);
}
