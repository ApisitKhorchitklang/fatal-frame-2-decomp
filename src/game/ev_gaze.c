#include "zero2.h"
/* lit4: D_00340104 D_00340108 D_0034010C */

struct LOOK_AT_PARAM
{
    float pos[4];
    float x;
    float y;
    float z;
};

enum LOOK_TARGET_PRIORITY_MAYU
{
    LOOK_TARGET_PRIORITY_MAYU_0,
    LOOK_TARGET_PRIORITY_MAYU_1,
    LOOK_TARGET_PRIORITY_MAYU_2,
};

class CEventGazeWrk
{
  public:
    unsigned long active : 1;
    unsigned long use_obj : 1;
    unsigned char obj_type;
    int obj_id;
    float pos[4] __attribute__((aligned(16)));

    void Init(void);
    void SetObjType(int type, int id);
    void SetPoint(float *p);
};

class CEventSisterGazeWrk : public CEventGazeWrk
{
  public:
    void Work(void);
};

/* float constants from the shared literal pool */
extern float D_003415C4[];

extern "C" void sceVu0CopyVector(float *dst, float *src);
void GetObjectPos(float *pos, unsigned char type, int id);
void SisNeckRegisterTarget(LOOK_AT_PARAM *param, LOOK_TARGET_PRIORITY_MAYU pri, float rate);

void CEventGazeWrk::Init(void)
{
    active = 0;
}

void CEventGazeWrk::SetObjType(int type, int id)
{
    use_obj = 1;
    active = 1;
    obj_type = type;
    obj_id = id;
}

void CEventGazeWrk::SetPoint(float *p)
{
    use_obj = 0;
    active = 1;
    sceVu0CopyVector(pos, p);
}

void CEventSisterGazeWrk::Work(void)
{
    LOOK_AT_PARAM param;

    if (active)
    {
        if (use_obj)
        {
            GetObjectPos(pos, obj_type, obj_id);
        }
        param.x = 0.19999998807907104f;
        param.y = 0.09999999403953552f;
        param.z = 0.04999999701976776f;
        sceVu0CopyVector(param.pos, pos);
        SisNeckRegisterTarget(&param, LOOK_TARGET_PRIORITY_MAYU_2, D_003415C4[0]);
    }
}
