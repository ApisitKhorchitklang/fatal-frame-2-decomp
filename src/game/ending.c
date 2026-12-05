#include "zero2.h"

void ClearFlgEndingNormalExe(void);
void ClearFlgEndingHardExe(void);
void InitMovieWithTitle(int movie, int title);
int PlayMovieWithTitle(void);
void EndMovieWithTitle(void);
void SendIngameEndingNormal(int unk);
void SendIngameEndingHard(int unk);

void init_Ending_Movie(void)
{
}

int pre_Ending_Movie(GPHASE_ENUM phase)
{
    return 0;
}

int after_Ending_Movie(GPHASE_ENUM phase)
{
    return 0;
}

void end_Ending_Movie(void)
{
}

void init_Ending_Normal1(void)
{
    ClearFlgEndingNormalExe();
    InitMovieWithTitle(0x33, 1);
}

int one_Ending_Normal1(GPHASE_ENUM phase)
{
    if (PlayMovieWithTitle())
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x2B);
    }
    return 0;
}

void end_Ending_Normal1(void)
{
    EndMovieWithTitle();
    SendIngameEndingNormal(0);
}

void init_Ending_Normal2(void)
{
    InitMovieWithTitle(0x35, 1);
}

int one_Ending_Normal2(GPHASE_ENUM phase)
{
    if (PlayMovieWithTitle())
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x2D);
    }
    return 0;
}

void end_Ending_Normal2(void)
{
    EndMovieWithTitle();
}

void init_Ending_Hard(void)
{
    ClearFlgEndingHardExe();
    InitMovieWithTitle(0x34, 1);
}

int one_Ending_Hard(GPHASE_ENUM phase)
{
    if (PlayMovieWithTitle())
    {
        SetNextGPhase((GPHASE_ID_ENUM)0x2D);
    }
    return 0;
}

void end_Ending_Hard(void)
{
    EndMovieWithTitle();
    SendIngameEndingHard(0);
}
