#include "zero2.h"

/* owns: sbss */

struct SPRT_DAT
{
    char unk0[0xC];
    unsigned short w;
    unsigned short h;
    char unk10[0x10];
};

struct DISP_SPRT
{
    char unk0[0x1C];
    float sx;
    float sy;
    float x;
    float y;
    unsigned int z;
    float scw;
    float sch;
    char unk38[0x40];
    unsigned int col;
    char unk7C[0x3];
    unsigned char alpha;
    char unk80[0x10];
};

struct MOVIE_TITLE_DAT
{
    int msg;
    int start;
    int end;
};

struct OPT_WRK
{
    char unk0[0xC];
    unsigned char subtitle;
};

extern MOVIE_TITLE_DAT *movie_title_dat[];
extern OPT_WRK opt_wrk;
extern int every_disp_subtitles[];
extern SPRT_DAT movie_title_base_tex[];

int movie_title_ctrl __attribute__((section(".sbss")));

unsigned char *GetMsgDataAddr(int a, int msg);
int GetMsgLineLength(unsigned char *p, unsigned char **next);
void PrintMsg_ArrangeOneLine(unsigned char *p, int x, int y, int a, int b, int c, int d, int e, int f);
void CopySprDToSpr(DISP_SPRT *ds, SPRT_DAT *sd);
void DispSprD(DISP_SPRT *ds);

MOVIE_TITLE_DAT *GetMovieTitleDat(int no);
int GetMovieTitleDatTblPos(MOVIE_TITLE_DAT *dat, int frame);
void MovieTitleDispMain(int a, int msg, int y, int c, char type);
void MovieTitleBaseDisp(float x, float y, float w, unsigned char alpha, unsigned int col);

void MovieTitleInit(int no)
{
    movie_title_ctrl = no;
}

void MovieTitleMain(int frame)
{
    MOVIE_TITLE_DAT *dat = GetMovieTitleDat(movie_title_ctrl);
    int pos = GetMovieTitleDatTblPos(dat, frame);

    if (pos != -1)
    {
        MovieTitleDispMain(0x4D, dat[pos].msg, 0x17C, 0xC, 1);
    }
}

MOVIE_TITLE_DAT *GetMovieTitleDat(int no)
{
    return movie_title_dat[no];
}

int GetMovieTitleDatTblPos(MOVIE_TITLE_DAT *dat, int frame)
{
    int i = 0;
    int ret = -1;

    while (dat[i].msg != -1)
    {
        if (frame >= dat[i].start && frame < dat[i].end)
        {
            ret = i;
            break;
        }
        i++;
    }
    return ret;
}

void MovieTitleDispMain(int a, int msg, int y, int c, char type)
{
    unsigned char *p = GetMsgDataAddr(a, msg);
    unsigned char *next;
    int disp = 0;
    int i;
    float len;
    float x;
    float w;

    if (opt_wrk.subtitle == 1)
    {
        disp = 1;
    }
    else
    {
        for (i = 0; every_disp_subtitles[i] != -1; i++)
        {
            if (every_disp_subtitles[i] == msg)
            {
                disp = 1;
                break;
            }
        }
    }
    if (disp != 1)
    {
        return;
    }
    do
    {
        len = GetMsgLineLength(p, &next);
        w = len + (movie_title_base_tex[0].w + movie_title_base_tex[2].w);
        x = (320.0f - len * 0.5f) - movie_title_base_tex[0].w;
        if (w < 204.0f)
        {
            x = 218.0f;
            w = 204.0f;
        }
        if (type == 1)
        {
            MovieTitleBaseDisp(x, y - 2, w, 0x80, 0);
        }
        PrintMsg_ArrangeOneLine(p, 0x140, y, c, 0x80, 0, 0, 0, 2);
        p = next;
        y += movie_title_base_tex[0].h;
    } while (p);
}

void MovieTitleBaseDisp(float x, float y, float w, unsigned char alpha, unsigned int col)
{
    DISP_SPRT ds;
    SPRT_DAT *tex;
    unsigned int z;
    float mid;
    float scale;

    if (w < 204.0f)
    {
        w = 204.0f;
    }
    tex = movie_title_base_tex;
    z = 0xFFFFF;
    mid = w - (tex[0].w + tex[2].w);
    scale = tex[1].w;
    CopySprDToSpr(&ds, &tex[0]);
    z -= col & z;
    ds.alpha = (ds.alpha * alpha) >> 7;
    ds.col = col;
    ds.z = z;
    scale = mid / scale;
    ds.x = x;
    mid += x;
    ds.y = y;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &tex[2]);
    ds.col = col;
    ds.z = z;
    ds.y = y;
    mid = mid + tex[0].w;
    ds.alpha = (ds.alpha * alpha) >> 7;
    ds.x = mid;
    DispSprD(&ds);

    CopySprDToSpr(&ds, &tex[1]);
    ds.col = col;
    ds.z = z;
    ds.scw = scale;
    ds.y = y;
    ds.sy = y;
    ds.alpha = (ds.alpha * alpha) >> 7;
    ds.sx = ds.x = x + tex[0].w;
    ds.sch = 1.0f;
    DispSprD(&ds);
}

void MovieTitleEnd(void)
{
}
