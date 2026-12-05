#include "zero2.h"

static inline void CopyVector(float *v0, float *v1)
{
    __asm__ __volatile__("lq $6,0(%1)\n\tsq $6,0(%0)" : : "r"(v0), "r"(v1) : "$6", "memory");
}

struct SGDFILEHEADER;
struct G3DLIGHT;
struct SGDPROCUNITHEADER;

extern int mh_ctl_disp_lock_cnt;
extern int MhCtlRegBuffID;
extern int s_bDrewShadow;

struct MAP_HEADER
{
    char unk0[0x20];
    int unk20;
    char unk24[0x8];
    int unk2C;
    char unk30[0x8];
    SGDFILEHEADER *unk38;
    int unk3C;
};

struct PLYR_WRK_LIGHT
{
    char unk0[0x1F0];
    char light[0x10];
};

extern PLYR_WRK_LIGHT plyr_wrk;

int MapLoadGetBuffID(int no);
MAP_HEADER *MapLoadGetHeadPtr(int id);
int MhGetMapHeight(float *out, float *pos, int id, int flg);
int MhHitLineCheck(float *p0, float *p1, int id);
int MapLoadGetBuffID4Pos(int no, const float *pos);
int MapLoadGetRoomNo4BuffID(int id);
int MapLoadGetRegBuffID(int a, int b);
void *RegDatGetStPtrStart(int id, int no);
void *RegDatGetNextStPtr(int id);
void MapObjProc(void);
void MapAnimProc(void);
void acsChodoClothCtrl(void);
void MapLoadSetNowRoom(int room);
void MapLoadMain(void);
int PlayerModeIsFinder(void);
int playerGetFlashlightType(void);
int MapLoadGetRoomNoNow(void);
MAP_HEADER *MapLoadGetHeader(void);
int GetSdwDrawFLG(void);
void gra3dDrawSGDShadowEveryObject(SGDFILEHEADER *hdr, const G3DLIGHT *light);
void playerDrawShadow(void);
void sisterDrawShadow(void);
unsigned int *g3dDmaOpenPacket(void);
void g3dDmaClosePacket(const void *p);
void gra3dshadowClearProjectModel(void);
void _SetPREVIOUSTRI2PRIM(SGDPROCUNITHEADER *p);
void gra3dSetGsRegisterDefault(void);
int GetSkyDrawFLG(void);
void MapSkyProc(void);
void MapDrawRoom(void);
void MapPutDraw(void);
void MhCtlDrawShadow(void);

void MhCtlInit(void)
{
    mh_ctl_disp_lock_cnt = 0;
    MhCtlRegBuffID = -1;
}

int MhCtlGetMapHeight(float *out, float *pos, int no, int flg)
{
    int id = MapLoadGetBuffID(no);
    int ret = -1;

    if (id >= 0)
    {
        if (MapLoadGetHeadPtr(id)->unk2C == 0)
        {
            CopyVector(out, pos);
            ret = 1;
        }
        else
        {
            return MhGetMapHeight(out, pos, id, flg);
        }
    }
    return ret;
}

int MhCtlHitLineCheck(float *p0, float *p1, int no)
{
    int id = MapLoadGetBuffID(no);

    if (id < 0)
    {
        return -1;
    }
    return MhHitLineCheck(p0, p1, id);
}

int MhCtlGetRoomNo(int no, float *pos)
{
    int id = MapLoadGetBuffID4Pos(no, pos);

    if (id < 0)
    {
        return id;
    }
    return MapLoadGetRoomNo4BuffID(id);
}

void MhCtlGetObjStatStart(int a, int b)
{
    int id = MapLoadGetRegBuffID(a, b);

    if (id >= 0)
    {
        RegDatGetStPtrStart(id, 3);
        MhCtlRegBuffID = id;
    }
}

void *MhCtlGetObjStatNext(void)
{
    return RegDatGetNextStPtr(MhCtlRegBuffID);
}

int MhCtlMain(int room)
{
    MapObjProc();
    MapAnimProc();
    acsChodoClothCtrl();
    MapLoadSetNowRoom(room);
    MapLoadMain();
    return 0;
}

void MhCtlDrawShadow(void)
{
    int finder;
    MAP_HEADER *hdr;

    if (s_bDrewShadow)
    {
        return;
    }
    s_bDrewShadow = 1;
    finder = PlayerModeIsFinder();
    if (playerGetFlashlightType() == 0)
    {
        if (finder)
        {
            goto end;
        }
        MapLoadGetRoomNoNow();
        hdr = MapLoadGetHeader();
        if (hdr && hdr->unk20 && hdr->unk38 && hdr->unk3C && GetSdwDrawFLG())
        {
            gra3dDrawSGDShadowEveryObject(hdr->unk38, (G3DLIGHT *)plyr_wrk.light);
        }
    }
    if (finder == 0)
    {
        playerDrawShadow();
        sisterDrawShadow();
    }
end:
    ;
}

void MhCtlSetVuFlush(void)
{
    unsigned int *p = g3dDmaOpenPacket();

    p[0] = 0;
    p[1] = 0x11000000;
    p[2] = 0;
    p[3] = 0;
    g3dDmaClosePacket(p + 4);
}

int MhCtlDraw(void)
{
    if (mh_ctl_disp_lock_cnt)
    {
        return 0;
    }
    gra3dshadowClearProjectModel();
    _SetPREVIOUSTRI2PRIM(0);
    gra3dSetGsRegisterDefault();
    s_bDrewShadow = 0;
    if (GetSkyDrawFLG())
    {
        MapSkyProc();
    }
    MapDrawRoom();
    MapPutDraw();
    MhCtlDrawShadow();
    return 0;
}

void MhCtlDrawLock(void)
{
    mh_ctl_disp_lock_cnt++;
}

void MhCtlDrawUnlock(void)
{
    mh_ctl_disp_lock_cnt--;
}
