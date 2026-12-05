#include "zero2.h"

struct PLYR_MEMO
{
    int state;
    int msg_step;
};

extern PLYR_MEMO plyr_memo[20];

void PlyrMemoInit(void)
{
    int i;

    for (i = 0; i < 20; i++)
    {
        plyr_memo[i].state = 0;
        plyr_memo[i].msg_step = 0;
    }
}

void UpdateMemo(int no, unsigned char step)
{
    if (plyr_memo[no].state == 0)
    {
        plyr_memo[no].msg_step = step;
        plyr_memo[no].state = 1;
    }
    else if (plyr_memo[no].msg_step < step)
    {
        plyr_memo[no].msg_step = step;
        plyr_memo[no].state = 1;
    }
}

void ReadMemo(int no)
{
    if (plyr_memo[no].state)
    {
        plyr_memo[no].state = 2;
    }
}

int GetMemoState(int no)
{
    return plyr_memo[no].state;
}

int GetMemoMsgStep(int no)
{
    return plyr_memo[no].msg_step;
}

int GetMemoHaveNum(void)
{
    int i;
    int num = 0;

    for (i = 0; i < 20; i++)
    {
        if (plyr_memo[i].state)
        {
            num++;
        }
    }
    return num;
}

void SetSave_PlyrMemo(MC_SAVE_DATA *data)
{
    data->size = sizeof(plyr_memo);
    data->addr = plyr_memo;
}
