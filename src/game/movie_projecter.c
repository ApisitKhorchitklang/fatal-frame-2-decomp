#include "zero2.h"

/* owns: sbss */

class CMovieRoom
{
public:
    void Release(void);
    void PreLoad(int film, const float (*pos)[4]);
    int PlayFilm(void);
    int Work(void);
    void Draw(void);

private:
    char work[0x100];
};

extern CMovieRoom movie_room;
extern float ScreenPosition[2][4][4];
extern int InitFilmNo[2];

int SetFilmNo[2] __attribute__((section(".sbss")));
int now_state __attribute__((section(".sbss")));

int GetPlyrRoomID(void);
int movie_projecterGetIndex(void);
void movie_projecterStop(void);

void movie_projecterInit(void)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        SetFilmNo[i] = InitFilmNo[i];
    }
    now_state = 0;
}

void movie_projecterRelease(void)
{
    movie_projecterStop();
}

int movie_projecterGetIndex(void)
{
    int room = GetPlyrRoomID();

    if (room == 0xBF)
    {
        return 0;
    }
    if (room == 0x92)
    {
        return 1;
    }
    return -1;
}

void movie_projecterSetSave(MC_SAVE_DATA *data)
{
    data->addr = SetFilmNo;
    data->size = sizeof(SetFilmNo);
}

void movie_projecterSetFilmNo(int film)
{
    int i = movie_projecterGetIndex();

    if (i >= 0)
    {
        SetFilmNo[i] = film;
    }
}

int movie_projecterGetFilmNo(void)
{
    int i = movie_projecterGetIndex();

    if (i < 0)
    {
        return -1;
    }
    return SetFilmNo[i];
}

int movie_projecterTakeFilm(void)
{
    int i = movie_projecterGetIndex();
    int *p = &SetFilmNo[i];
    int film;

    if (i < 0)
    {
        return -1;
    }
    film = *p;
    *p = -1;
    movie_projecterStop();
    return film;
}

void movie_projecterStop(void)
{
    movie_room.Release();
    now_state = 0;
}

int movie_projecterIsReq(void)
{
    int i = movie_projecterGetIndex();

    if (i >= 0 && SetFilmNo[i] >= 0)
    {
        return 1;
    }
    return 0;
}

int movie_projecterPlay(void)
{
    if (movie_projecterGetIndex() < 0)
    {
        return 0;
    }
    if (now_state == 0)
    {
        now_state = 1;
    }
    return 1;
}

int movie_projecterWork(void)
{
    int i;
    int ret = 1;

    switch (now_state)
    {
    case 1:
        i = movie_projecterGetIndex();
        movie_room.PreLoad(SetFilmNo[i], ScreenPosition[i]);
        if (!movie_room.PlayFilm())
        {
            break;
        }
        now_state = 2;
    case 2:
        if (movie_room.Work())
        {
            movie_room.Release();
            now_state = 0;
        }
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

void movie_projecterDraw(void)
{
    if (now_state == 2)
    {
        movie_room.Draw();
    }
}
