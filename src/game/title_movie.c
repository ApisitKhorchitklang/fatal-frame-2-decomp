#include "zero2.h"

struct TITLE_MOVIE_WRK
{
    short timer;
    signed char mode;
    signed char idx;
    signed char lock;
};

extern TITLE_MOVIE_WRK title_movie_wrk;

extern "C" {
int StreamAutoPlay(int a, int b, int c, int d, int e, int vol, int f, int g);
int StreamAutoIsPlaying(int id);
void StreamAutoFadeOut(int id, int time);
void *memset(void *dst, int c, unsigned int n);
}

int GetTitleStreamID(void);
void SetTitleStreamID(int id);
int CheckIngameMission(void);
void InitMovieWithTitle(int movie, int title);
int PlayMovieWithTitle(void);
void EndMovieWithTitle(void);
void MoveTitleMovieTimerRestart(void);

void TitleMovieInit(void)
{
    title_movie_wrk.mode = 0;
    title_movie_wrk.idx = 0;
    title_movie_wrk.timer = 0;
    title_movie_wrk.lock = 0;
}

int CheckMoveTitleMovie(void)
{
    int ret = 0;

    if (title_movie_wrk.lock == 0)
    {
        title_movie_wrk.timer++;
        if (!StreamAutoIsPlaying(GetTitleStreamID()))
        {
            if (title_movie_wrk.timer >= 0x76C)
            {
                ret = 1;
            }
            else
            {
                SetTitleStreamID(StreamAutoPlay(0x84D, 0x84C, 0xC, 0, 0, 0x3200, 0, 0));
            }
        }
    }
    else if (CheckIngameMission())
    {
        if (!StreamAutoIsPlaying(GetTitleStreamID()))
        {
            SetTitleStreamID(StreamAutoPlay(0x962, 0x961, 0x15, 0, 0, 0x3200, 0, 0));
        }
    }
    else if (!StreamAutoIsPlaying(GetTitleStreamID()))
    {
        SetTitleStreamID(StreamAutoPlay(0x84D, 0x84C, 0xC, 0, 0, 0x3200, 0, 0));
    }
    return ret;
}

void MoveTitleMovieTimerRestart(void)
{
    title_movie_wrk.timer = 0;
}

void LockMoveTitleMovie(void)
{
    title_movie_wrk.lock = 1;
    MoveTitleMovieTimerRestart();
}

void UnlockMoveTitleMovie(void)
{
    title_movie_wrk.lock = 0;
}

void init_Title_Movie_Mode(void)
{
    int tbl[3];

    memset(tbl, 0, sizeof(tbl));
    StreamAutoFadeOut(GetTitleStreamID(), 0);
    if (title_movie_wrk.mode == 0)
    {
        InitMovieWithTitle(0x43, 1);
    }
    else if (title_movie_wrk.mode == 1)
    {
        InitMovieWithTitle(tbl[title_movie_wrk.idx], 1);
        title_movie_wrk.idx = (title_movie_wrk.idx + 1) % 3;
    }
    title_movie_wrk.mode ^= 1;
}

int one_Title_Movie_Mode(GPHASE_ENUM phase)
{
    if (PlayMovieWithTitle())
    {
        SetNextGPhase((GPHASE_ID_ENUM)0xD);
    }
    return 0;
}

void end_Title_Movie_Mode(void)
{
    EndMovieWithTitle();
    MoveTitleMovieTimerRestart();
}
