#include "zero2.h"

/* owns: data */

struct SgCAMERA
{
    float fov;
    char unk4[0x30];
    float unk34;
    char unk38[0x19C];
    float unk1D4;
};

struct FREQ_CAM_WRK
{
    int mode;
    int cnt;
    int fov_mode;
    int fov_cnt;
    float fov;
};

extern FREQ_CAM_WRK freq_cam_wrk;
float freqcam[14] = {
    14.0f, -48.0f, 42.0f, -34.0f, 27.0f, -21.0f, 15.0f, -10.0f,
    -6.0f, 3.4f, -1.6f, -0.5f, 0.1f, 0.0f,
};
float fovcam[3] = {-0.3f, 0.15f, 0.0f};

SgCAMERA *gra3dGetCamera(void);

void FreqCameraInit(void)
{
    freq_cam_wrk.mode = 0;
}

void ReqFreqCamera(void)
{
    FREQ_CAM_WRK *w = &freq_cam_wrk;

    if (w->mode == 0 && w->fov_mode == 0)
    {
        w->mode = 1;
        w->fov_mode = 1;
        w->fov = gra3dGetCamera()->fov;
    }
}

void FreqCamera(void)
{
    FREQ_CAM_WRK *w = &freq_cam_wrk;

    switch (w->mode)
    {
    case 0:
        break;
    case 1:
        w->cnt = 0;
        w->mode = 2;
    case 2:
        gra3dGetCamera()->unk1D4 += freqcam[w->cnt / 3];
        gra3dGetCamera()->unk34 += freqcam[w->cnt / 3];
        if (freqcam[w->cnt / 3] != 0.0f)
        {
            w->cnt++;
        }
        else
        {
            w->mode = 0;
        }
        break;
    }
    switch (w->fov_mode)
    {
    case 0:
        break;
    case 1:
        w->fov_cnt = 0;
        w->fov_mode = 2;
    case 2:
        gra3dGetCamera()->fov = w->fov + fovcam[w->fov_cnt / 5];
        if (fovcam[w->fov_cnt / 5] != 0.0f)
        {
            w->fov_cnt++;
        }
        else
        {
            gra3dGetCamera()->fov = w->fov;
            w->fov_mode = 0;
        }
        break;
    }
}

float GetFreqCamera(void)
{
    FREQ_CAM_WRK *w = &freq_cam_wrk;

    if (w->mode)
    {
        if (w->cnt > 0)
        {
            return freqcam[(w->cnt - 1) / 3];
        }
        return freqcam[w->cnt / 3];
    }
    return 0.0f;
}
