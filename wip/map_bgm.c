#include "zero2.h"

struct MAP_BGM_SAVE
{
    int tbl[240];
    int fade_cnt;
};

extern "C" {
int StreamAutoPlayNonReset(int file, int no, int type, int unk3, int unk4, int vol, int unk6, int fade, int unk8, int sector);
void StreamAutoFadeOut(int id, int time);
void StreamAutoFade(int id, int vol, int time);
int StreamAutoGetNowSector(int id);
}

extern MAP_BGM_SAVE map_bgmSave;
extern int map_bgm_tbl[240];
extern int bgm_act_flg;
extern int bgm_room_id_save;
extern int bgm_play_id;
extern int now_str_file;
extern int bgm_now_sector;

int GetPlyrRoomID(void);
int map_bgmPlaySub(void);
int map_bgmPlayIn(int room, int fade);

void map_bgmInit(void)
{
    MAP_BGM_SAVE *save = &map_bgmSave;
    int i;

    bgm_play_id = -1;
    bgm_act_flg = 1;
    bgm_room_id_save = -1;
    now_str_file = -1;
    save->fade_cnt = 0;
    bgm_now_sector = 0;
    for (i = 0; i < 240; i++)
    {
        save->tbl[i] = map_bgm_tbl[i];
    }
}

void map_bgmChangeTbl(int room, int file)
{
    if (file < 0x778)
    {
        map_bgmSave.tbl[room] = -1;
    }
    else if (file >= 0xB9D)
    {
        map_bgmSave.tbl[room] = map_bgm_tbl[room];
    }
    else
    {
        map_bgmSave.tbl[room] = file;
    }
}

int map_bgmPlayIn(int room, int fade)
{
    int file = map_bgmSave.tbl[room];

    if ((unsigned int)(file - 0x778) < 0x425)
    {
        return StreamAutoPlayNonReset(file, file - 1, 0x15, 0, 1, 0x3200, fade, 0x14, 0, bgm_now_sector);
    }
    return -1;
}

int map_bgmPlaySub(void)
{
    int room = GetPlyrRoomID();
    int *p = &map_bgmSave.tbl[room];

    if ((unsigned int)room >= 240)
    {
        return 1;
    }
    if (now_str_file == *p)
    {
        return 0;
    }
    StreamAutoFadeOut(bgm_play_id, 0x3C);
    bgm_now_sector = 0;
    bgm_play_id = map_bgmPlayIn(room, 0x14);
    bgm_room_id_save = room;
    now_str_file = *p;
    return 1;
}

void map_bgmMain(void)
{
    if (bgm_act_flg && map_bgmSave.fade_cnt == 0)
    {
        map_bgmPlaySub();
    }
}

void map_bgmFadeOut(int time, int vol)
{
    if (bgm_act_flg)
    {
        map_bgmSave.fade_cnt++;
        if (vol)
        {
            StreamAutoFade(bgm_play_id, vol, time);
        }
        else if (bgm_play_id != -1)
        {
            bgm_now_sector = StreamAutoGetNowSector(bgm_play_id);
            StreamAutoFadeOut(bgm_play_id, time);
            bgm_play_id = -1;
        }
    }
}

void map_bgmRelease(int time)
{
    StreamAutoFadeOut(bgm_play_id, time);
    bgm_act_flg = 0;
}

void map_bgmFadeIn(int time)
{
    if (bgm_act_flg)
    {
        if (map_bgmSave.fade_cnt > 0)
        {
            map_bgmSave.fade_cnt--;
            if (map_bgmSave.fade_cnt > 0)
            {
                return;
            }
        }
        if (bgm_play_id == -1)
        {
            if (map_bgmPlaySub() == 0 && (unsigned int)bgm_room_id_save < 240)
            {
                bgm_play_id = map_bgmPlayIn(bgm_room_id_save, time);
            }
        }
        else
        {
            StreamAutoFade(bgm_play_id, 0x3200, time);
        }
    }
}

void map_bgmSetSave(MC_SAVE_DATA *data)
{
    data->size = sizeof(map_bgmSave);
    data->addr = &map_bgmSave;
}
