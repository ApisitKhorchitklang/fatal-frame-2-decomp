#include "zero2.h"

/* owns: bss */

struct REGIST_TIMER
{
    int ev;
    unsigned int fill;
    int state;
    unsigned char flag;
};

struct EV_TIMER_CTRL
{
    unsigned int timer;
    REGIST_TIMER reg[30];
};

EV_TIMER_CTRL ev_timer_ctrl __attribute__((section(".bss")));

int GetEvWrkWaitFlg(void);
void Req_CompulsionSetEventState(int ev, int state, unsigned char flag);
void RegistTimerInit(REGIST_TIMER *rt);
void EvTimerCount(void);
void EvTimerExe(void);
int GetEmptyRegistTimer(void);
unsigned int CalTimerFill(unsigned int time);

void EvTimerCtrlInit(void)
{
    int i;

    ev_timer_ctrl.timer = 0;
    for (i = 0; i < 30; i++)
    {
        RegistTimerInit(&ev_timer_ctrl.reg[i]);
    }
}

void RegistTimerInit(REGIST_TIMER *rt)
{
    rt->flag = 0;
    rt->ev = -1;
    rt->fill = 0;
    rt->state = -1;
}

void EvTimerMain(void)
{
    if (GetEvWrkWaitFlg() == 0)
    {
        EvTimerCount();
    }
    EvTimerExe();
}

void EvTimerCount(void)
{
    ev_timer_ctrl.timer++;
    if (ev_timer_ctrl.timer > 399999999)
    {
        ev_timer_ctrl.timer = 0;
    }
}

void EvTimerExe(void)
{
    int i;

    for (i = 0; i < 30; i++)
    {
        REGIST_TIMER *rt = &ev_timer_ctrl.reg[i];

        if (rt->ev != -1 && rt->fill == ev_timer_ctrl.timer)
        {
            Req_CompulsionSetEventState(rt->ev, rt->state, rt->flag);
            RegistTimerInit(rt);
        }
    }
}

void EvTimerRegist(int ev, unsigned int time, int state, unsigned char flag)
{
    int n = GetEmptyRegistTimer();
    REGIST_TIMER *rt = &ev_timer_ctrl.reg[n];

    if (n != -1)
    {
        rt->ev = ev;
        rt->fill = CalTimerFill(time);
        rt->state = state;
        rt->flag = flag;
    }
}

int GetEmptyRegistTimer(void)
{
    int i;
    int ret = -1;

    for (i = 0; i < 30; i++)
    {
        if (ev_timer_ctrl.reg[i].ev == -1)
        {
            ret = i;
            break;
        }
    }
    return ret;
}

unsigned int CalTimerFill(unsigned int time)
{
    unsigned int fill = ev_timer_ctrl.timer + time;

    if (fill > 399999999)
    {
        fill -= 400000000;
    }
    return fill;
}

void EvTimerRelease(int ev)
{
    int i;

    for (i = 0; i < 30; i++)
    {
        if (ev_timer_ctrl.reg[i].ev == ev)
        {
            RegistTimerInit(&ev_timer_ctrl.reg[i]);
        }
    }
}

void SetSave_EvTimerCtrl(MC_SAVE_DATA *data)
{
    data->size = sizeof(ev_timer_ctrl);
    data->addr = &ev_timer_ctrl;
}
