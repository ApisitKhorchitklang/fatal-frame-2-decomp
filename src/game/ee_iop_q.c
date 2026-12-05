#include "zero2.h"

/* owns: sbss */

struct SemaParam
{
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct sceSifClientData
{
    char unk0[0x24];
    void *serve;
};

extern "C" {
int CreateSema(SemaParam *p);
int WaitSema(int id);
int SignalSema(int id);
void FlushCache(int op);
int sceSifBindRpc(sceSifClientData *cd, unsigned int num, unsigned int mode);
int sceSifCallRpc(sceSifClientData *cd, unsigned int fno, unsigned int mode, void *send, int ssize, void *recv, int rsize, void (*end)(void *), void *end_param);
void ee_iopQueryInit(void);
void QueryFileSize(void);
int ReqQueryLoadCancel(void);
int ReqQuerySPUTransCoreGet(int *out);
int ReqQuerySPUTransCoreRelease(int core);
}

static int query_sema_id __attribute__((section(".sbss")));
extern unsigned int iop_query_buffer[0x80];
extern unsigned int iop_query_arg[0x80];
extern sceSifClientData sif_cli_data_q;

void ee_iopQueryInit(void)
{
    SemaParam sp;
    int i;

    sp.initCount = 1;
    sp.maxCount = 1;
    query_sema_id = CreateSema(&sp);
    while (1)
    {
        if (sceSifBindRpc(&sif_cli_data_q, 2, 0) < 0)
        {
            while (1)
            {
            }
        }
        i = 10000;
        while (i--)
        {
        }
        if (sif_cli_data_q.serve != 0)
        {
            break;
        }
    }
}

void QueryFileSize(void)
{
}

int ReqQueryLoadCancel(void)
{
    WaitSema(query_sema_id);
    FlushCache(0);
    sceSifCallRpc(&sif_cli_data_q, 1, 0, 0, 0, 0, 0, 0, 0);
    return SignalSema(query_sema_id);
}

int ReqQuerySPUTransCoreGet(int *out)
{
    WaitSema(query_sema_id);
    FlushCache(0);
    sceSifCallRpc(&sif_cli_data_q, 2, 0, 0, 0, iop_query_buffer, 0x200, 0, 0);
    *out = iop_query_buffer[0];
    return SignalSema(query_sema_id);
}

int ReqQuerySPUTransCoreRelease(int core)
{
    WaitSema(query_sema_id);
    FlushCache(0);
    iop_query_arg[0] = core;
    sceSifCallRpc(&sif_cli_data_q, 3, 0, iop_query_arg, 0x200, 0, 0, 0, 0);
    return SignalSema(query_sema_id);
}
