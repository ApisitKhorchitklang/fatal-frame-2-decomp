#include "zero2.h"

/* owns: sbss bss */

struct PLAY_TIME
{
    int hour;
    int min;
    int sec;
};

struct PLAY_DATA
{
    PLAY_TIME time;
    int score;
    int total_score;
    int photo_num;
    int buster_num;
    int max_score;
};

struct DATE_INFO
{
    int year;
    int month;
    int day;
    int hour;
    int min;
    int sec;
};

struct sceCdCLOCK
{
    char stat;
    char second;
    char minute;
    char hour;
    char pad;
    char day;
    char month;
    char year;
};

extern "C" {
void *memset(void *p, int c, unsigned int n);
int sceCdReadClock(sceCdCLOCK *c);
}

unsigned char play_timer __attribute__((section(".sbss")));
PLAY_DATA play_data __attribute__((section(".bss")));

void PlayData_TotalScoreCount(int n);
int Bcd2Int(char c);
void SetDateInfoType(DATE_INFO *d, sceCdCLOCK *c);

void PlayData_Init(void)
{
    play_timer = 0;
    memset(&play_data, 0, sizeof(PLAY_DATA));
}

void PlayData_PlayTimeInit(void)
{
    memset(&play_data, 0, sizeof(PLAY_TIME));
    play_timer = 0;
    play_data.total_score = 0;
}

void PlayData_PlayTimeCount(void)
{
    int t = play_timer + 1;
    if (play_data.time.hour == 999 && play_data.time.min == 59 && play_data.time.sec == 59)
    {
        play_timer = 0;
    }
    else if ((unsigned char)t < 30)
    {
        play_timer = t;
    }
    else
    {
        play_timer = 0;
        if (++play_data.time.sec >= 60)
        {
            play_data.time.sec = 0;
            if (++play_data.time.min >= 60)
            {
                play_data.time.min = 0;
                if (++play_data.time.hour >= 1000)
                {
                    play_data.time.hour = 0;
                }
            }
        }
    }
}

void PlayData_ScoreCount(int n)
{
    play_data.score += n;
    if (play_data.score > 999998)
    {
        play_data.score = 999999;
    }
    if (n > 0)
    {
        PlayData_TotalScoreCount(n);
    }
}

void PlayData_TotalScoreCount(int n)
{
    if (n > 0)
    {
        play_data.total_score += n;
        if (play_data.total_score > 999998)
        {
            play_data.total_score = 999999;
        }
    }
}

void SetPlayData_Score(int n)
{
    play_data.score = n;
    if (n > 999998)
    {
        play_data.score = 999999;
    }
    if (play_data.score < 0)
    {
        play_data.score = 0;
    }
}

void PlayData_PhotoNumCount(void)
{
    play_data.photo_num++;
    if (play_data.photo_num > 99999)
    {
        play_data.photo_num = 99999;
    }
}

void PlayData_BusterNumCount(void)
{
    play_data.buster_num++;
    if (play_data.buster_num >= 10000)
    {
        play_data.buster_num = 9999;
    }
}

void PlayData_MaxScoreUpdate(int n)
{
    if (play_data.max_score < n)
    {
        play_data.max_score = n;
        if (n > 99999)
        {
            play_data.max_score = 99999;
        }
    }
}

PLAY_TIME GetPlayTime(void)
{
    return play_data.time;
}

int GetPlayData_Score(void)
{
    return play_data.score;
}

int GetPlayData_TotalScore(void)
{
    return play_data.total_score;
}

int GetPhotoNum(void)
{
    return play_data.photo_num;
}

int GetBusterGhostNum(void)
{
    return play_data.buster_num;
}

int GetMaxScore(void)
{
    return play_data.max_score;
}

void GetSystemTime(DATE_INFO *d)
{
    sceCdCLOCK c;

    sceCdReadClock(&c);
    SetDateInfoType(d, &c);
}

void SetDateInfoType(DATE_INFO *d, sceCdCLOCK *c)
{
    d->year = Bcd2Int(c->year);
    d->month = Bcd2Int(c->month);
    d->day = Bcd2Int(c->day);
    d->hour = Bcd2Int(c->hour);
    d->min = Bcd2Int(c->minute);
    d->sec = Bcd2Int(c->second);
}

int Bcd2Int(char c)
{
    return ((unsigned char)c >> 4) * 10 + (c & 0xF);
}

void SetSave_PlayData(MC_SAVE_DATA *s)
{
    s->size = sizeof(PLAY_DATA);
    s->addr = &play_data;
}

void SetSave_PlayTimer(MC_SAVE_DATA *s)
{
    s->addr = &play_timer;
    s->size = 1;
}
