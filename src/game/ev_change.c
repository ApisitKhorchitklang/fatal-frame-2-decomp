#include "zero2.h"

struct EV_CHANGE_CTRL
{
    int id;
    int target;
    unsigned char state;
};

struct EV_ST
{
    unsigned char state;
    char pad[3];
};

struct EV_WRK
{
    int unk0;
    int unk4;
    EV_ST ev[0x78B];
    unsigned char wait_flg;
    unsigned char pad[3];
};

extern EV_WRK ev_wrk;
extern EV_CHANGE_CTRL ev_change_ctrl[30];

unsigned char GetEvState(int no);
int EvGetParentID(int no);
int CheckEventExeEntry(int no);
void EventDelCondition(int no);
void EventExeRelease(int no);
int EventSetOpenCondition(int no);
int SetEventInitStatus(int no);
int EvGetSubId(int no, int *sub);

int SetEventState(int no, unsigned char st);
void CompulsionSetEventState(int no, unsigned char st);
int CompulsionSet_ForcedEndState(int no);
void Req_CompulsionSetEventState(int no, int target, unsigned char st);
void Del_CompulsionSetEventState(int target);
int GetEmpty_EvChangeCtrl(int target);

void EvChangeCtrlInit(void)
{
    int i;

    for (i = 0; i < 30; i++)
    {
        ev_change_ctrl[i].id = -1;
        ev_change_ctrl[i].target = -1;
        ev_change_ctrl[i].state = 0;
    }
}

int SetEventState(int no, unsigned char st)
{
    EV_WRK *w = (EV_WRK *)((char *)&ev_wrk + no * 4);

    if (w->ev[0].state != 6)
    {
        w->ev[0].state = st;
    }
}

void SetEventWaitFlg(unsigned char flg)
{
    ev_wrk.wait_flg = flg;
}

void CompulsionSetEventStateMain(void)
{
    int i;
    unsigned char st;

    for (i = 0; i < 30; i++)
    {
        if (ev_change_ctrl[i].target != -1)
        {
            st = GetEvState(ev_change_ctrl[i].target);
            if (st == 0 || st == 5)
            {
                if (CheckEventExeEntry(ev_change_ctrl[i].target) == -1)
                {
                    CompulsionSetEventState(ev_change_ctrl[i].target, ev_change_ctrl[i].state);
                    Del_CompulsionSetEventState(ev_change_ctrl[i].target);
                }
            }
        }
    }
}

void CompulsionSetEventState(int no, unsigned char st)
{
    unsigned char parent = GetEvState(EvGetParentID(no));

    if (GetEvState(no) == 6)
    {
        return;
    }
    SetEventState(no, st);
    EventDelCondition(no);
    EventExeRelease(no);
    switch (st)
    {
    case 0:
        if (parent)
        {
            EventSetOpenCondition(no);
            return;
        }
        break;
    case 1:
        SetEventInitStatus(no);
            return;
    case 2:
    case 3:
    case 5:
        break;
    case 4:
        if ((unsigned char)(parent - 5) < 2)
        {
            SetEventState(no, 4);
            return;
        }
        SetEventState(no, 4);
        EventSetOpenCondition(no);
            return;
    case 6:
        CompulsionSet_ForcedEndState(no);
            return;
    }
}

int CompulsionSet_ForcedEndState(int no)
{
    int sub[50];
    int i;

    EvGetSubId(no, sub);
    for (i = 0; i < 50; i++)
    {
        if (sub[i] == -1)
        {
            continue;
        }
        switch (GetEvState(sub[i]))
        {
        case 0:
            EventDelCondition(sub[i]);
        case 4:
            SetEventState(sub[i], 6);
        case 1:
        case 2:
        case 3:
            Req_CompulsionSetEventState(no, sub[i], 6);
        case 5:
            CompulsionSet_ForcedEndState(sub[i]);
        case 6:
            break;
        }
    }
}

void Req_CompulsionSetEventState(int no, int target, unsigned char st)
{
    int i = GetEmpty_EvChangeCtrl(target);

    if (i != -1)
    {
        ev_change_ctrl[i].id = no;
        ev_change_ctrl[i].target = target;
        ev_change_ctrl[i].state = st;
    }
}

void Del_CompulsionSetEventState(int target)
{
    int i;

    for (i = 0; i < 30; i++)
    {
        if (ev_change_ctrl[i].target == target)
        {
            ev_change_ctrl[i].id = -1;
            ev_change_ctrl[i].target = -1;
            ev_change_ctrl[i].state = 0;
        }
    }
}

int GetEmpty_EvChangeCtrl(int target)
{
    int found = 0;
    int idx = -1;
    int i;

    for (i = 0; i < 30; i++)
    {
        if (!found && ev_change_ctrl[i].target == -1)
        {
            found = 1;
            idx = i;
        }
        if (ev_change_ctrl[i].target == target)
        {
            idx = i;
            break;
        }
    }
    return idx;
}

void SetSave_EvChangeCtrl(MC_SAVE_DATA *s)
{
    s->size = sizeof(ev_change_ctrl);
    s->addr = ev_change_ctrl;
}

void EvDbg_EventStatePrint(void)
{
    int i;

    for (i = 0; i < 0x78B; i++)
    {
    }
}

void EvDbg_CompulsionSetPrint(void)
{
}
