#include "zero2.h"

struct EV_FLAG
{
    unsigned char flag;
    unsigned char pad[3];
};

struct EV_WRK
{
    int unk0;
    int unk4;
    EV_FLAG flg[0x78B];
    unsigned char unk1e34;
    unsigned char pad[3];
};

class CEventGazeWrk
{
public:
    void Init(void);

private:
    char work[0x20];
};

class CEventSisterGazeWrk : public CEventGazeWrk
{
public:
    void Work(void);
};

extern EV_WRK ev_wrk;
extern CEventSisterGazeWrk ev_sister_gaze;

void EvCtrlCenterInit(void);
void EvCondCtrlInit(void);
void EventExeInit(void);
void EvTimerCtrlInit(void);
void EvChangeCtrlInit(void);
void EvPhotoObjInit(void);
void EvTalkInit(void);
void EvDispInit(void);
void EventSetOpenCondition(int no);
void CompulsionSetEventStateMain(void);
void EvTimerMain(void);
void EventCtrlCenterMain(void);
void EventExe(void);
void EventEnd_StreamRelease(void);

void EventInit(void)
{
    int i;

    ev_wrk.unk0 = 0;
    ev_wrk.unk4 = 0;
    ev_wrk.unk1e34 = 0;
    for (i = 0; i < 0x78B; i++)
    {
        ev_wrk.flg[i].flag = 0;
    }
    EvCtrlCenterInit();
    EvCondCtrlInit();
    EventExeInit();
    EvTimerCtrlInit();
    EvChangeCtrlInit();
    EvPhotoObjInit();
    EvTalkInit();
    EvDispInit();
    ev_sister_gaze.Init();
}

void ev_gazeSisSetSave(MC_SAVE_DATA *data)
{
    data->size = sizeof(ev_sister_gaze);
    data->addr = &ev_sister_gaze;
}

void EventRootStart(void)
{
    EventSetOpenCondition(0);
}

void EventMain(void)
{
    CompulsionSetEventStateMain();
    EvTimerMain();
    EventCtrlCenterMain();
    EventExe();
    ev_sister_gaze.Work();
}

void EventEnd(void)
{
    EventEnd_StreamRelease();
}

void SetSave_EvWrk(MC_SAVE_DATA *data)
{
    data->size = sizeof(ev_wrk);
    data->addr = &ev_wrk;
}
