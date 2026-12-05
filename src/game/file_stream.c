#include "zero2.h"

/* owns: sbss bss */

struct sceSifClientData
{
    char unk0[0x24];
    void *serve;
};

extern "C" {
int sceSifBindRpc(sceSifClientData *cd, unsigned int request, unsigned int mode);
int sceSifCallRpc(sceSifClientData *cd, unsigned int fno, unsigned int mode, void *send, int ssize, void *receive, int rsize, void (*end_func)(void *), void *end_para);
int sceSifCheckStatRpc(sceSifClientData *cd);
void FlushCache(int op);
int GetFileStartSector(int file);
int GetFileSize(int file);

void FileStreamInit(void);
int FileStreamStart(int file, int addr, int sector);
int FileStreamRead(int addr, int size, int wait);
int FileStreamIsAct(void);
int FileStreamStop(void);
}

unsigned int iop_file_stm_ret[16] __attribute__((section(".bss"), aligned(64)));
unsigned int iop_file_stm_arg[16] __attribute__((section(".bss"), aligned(64)));
sceSifClientData sif_cli_data_s __attribute__((section(".bss")));
int file_stream_lock __attribute__((section(".sbss")));

void FileStreamInit(void)
{
    int i;

    while (1)
    {
        if (sceSifBindRpc(&sif_cli_data_s, 4, 0) < 0)
        {
            while (1)
            {
            }
        }
        i = 10000;
        while (i--)
        {
        }
        if (sif_cli_data_s.serve != 0)
        {
            break;
        }
    }
    file_stream_lock = 0;
}

int FileStreamStart(int file, int addr, int sector)
{
    iop_file_stm_arg[2] = GetFileStartSector(file);
    iop_file_stm_arg[1] = addr;
    iop_file_stm_arg[0] = sector << 11;
    iop_file_stm_arg[3] = GetFileSize(file);
    sceSifCallRpc(&sif_cli_data_s, 0, 0, iop_file_stm_arg, 64, iop_file_stm_ret, 64, 0, 0);
    file_stream_lock = 1;
    return 1;
}

int FileStreamRead(int addr, int size, int wait)
{
    iop_file_stm_arg[1] = addr;
    iop_file_stm_arg[0] = size;
    FlushCache(0);
    if (wait)
    {
        sceSifCallRpc(&sif_cli_data_s, 1, 0, iop_file_stm_arg, 64, iop_file_stm_ret, 64, 0, 0);
    }
    else
    {
        sceSifCallRpc(&sif_cli_data_s, 1, 1, iop_file_stm_arg, 64, iop_file_stm_ret, 64, 0, 0);
    }
    return iop_file_stm_ret[0];
}

int FileStreamIsAct(void)
{
    return sceSifCheckStatRpc(&sif_cli_data_s) != 0;
}

int FileStreamStop(void)
{
    while (sceSifCheckStatRpc(&sif_cli_data_s))
    {
    }
    sceSifCallRpc(&sif_cli_data_s, 2, 0, iop_file_stm_arg, 64, iop_file_stm_ret, 64, 0, 0);
    file_stream_lock = 0;
    return 1;
}
