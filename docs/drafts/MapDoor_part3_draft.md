# MapDoor part 3 — draft C (UNVERIFIED)

> Hand-decoded from the MIPS (R5900) machine code. **Not compiled, not matched.**
> Covers 0x103B10 – 0x1040C7 (6 functions; 23 of 30 MapDoor functions done).
> Part 4 starts at 0x1040C8 (MapDoorAnimOpen).

## Data used (new in this part)

| Address | Name | Notes |
|---|---|---|
| 0x340A34 | MapDoorAnimPtr | door animation data; MapDoorAnim returns -5 if NULL |
| 0x340A38 | MapDoorAnimID | id of the running door animation |
| 0x340A40 | MapDoorRoomNo | set from GetPlyrAreaNo() |
| 0x340A44 | door_bank_id | door sound bank |
| 0x340A48 | MapDoorSp | "special door" flag (see SetAnimID) |
| 0x340A50 | MapDoorAnimEnd | |
| 0x340A54 | iBuffSw | flips 0/1 each draw (double buffer) |
| 0x340A58 / 0x340A60 | strings | `"d226"` and `"d225"` (observed bytes) |
| 0x33F70C | float | 0.017453292 (π/180) |
| 0x33F710 | float | -20000.0 (Z offset for drawing) |
| 0x34BFB0 | *(no name; guessed `MapDoorLight`)* | GRA3DLIGHTDATA for the door |
| 0x2E0EB2 | plyr_wrk + 0x1B2 | short; door type is stored here |

## Helpers called (new)

| Address | Name |
|---|---|
| 0x10CDE0 | MapPutGetNowHdl__Fv |
| 0x10C4C0 / 0x10C520 / 0x10C548 / 0x10C550 / 0x10C558 / 0x10C560 | MapPutSetZoffset / SetLitPtr / GetMatrixPtr / GetFlgPtr / GetLitPtr / GetModelPtr |
| 0x105178 | MapDrawObj__FPvPA3_f |
| 0x104BF0 | MapDrawGetLightPtr__Fi |
| 0x1068E0 | MapLightSetPlayerOnly__Fv |
| 0x107A08 | MapLightSetScale__FP14GRA3DLIGHTDATAT0 |
| 0x107A48 / 0x107A58 | MapMeiGetLight / MapMeiCheck |
| 0x108050 | MapLoadGetHeadPtr__Fi |
| 0x1020F0 / 0x102130 / 0x1021A0 / 0x102080 | MapAnimSetFlg / MapAnimDeleteFlg / MapAnimSetCallback / MapAnimCheckPlay |
| 0x1022F8 | MapAnimRegistEx |
| 0x102F68 | MapManimSetAnimEx |
| 0x105EA8 / 0x1062B0 | MapHitSetFlg / MapHitSetDoorRec |
| 0x188F20 | gra3dSetLightData__FPC14GRA3DLIGHTDATAPCf |
| 0x1898F0 | gra3dExecPrelight__FP13SGDFILEHEADERPA3_Cf |
| 0x18A510 | gra3dIsMonotoneDrawEnable__Fv |
| 0x18FCB0 | _SetPREVIOUSTRI2PRIM__FP17SGDPROCUNITHEADER |
| 0x1EBE40 | GetObjDrawFLG__Fv |
| 0x1FD6D0 | SetPlayerHitRadius__Ff |
| 0x1FD9A8 | GetPlyrFloor__Fv |
| 0x1FDA48 | GetPlyrAreaNo__Fv |
| 0x1FEC08 | ReqPlyrDoorMotion__Fii |
| 0x226A80 / 0x226B20 / 0x226D28 | SndBankNew / SndBankIsReady / SndBankRelease |
| 0x255760 | strncmp |

---

## MapDoorPutCallback — 0x103B10, size 0x150 (84 words)

Draws the door. It is called by the MapPut drawing system.

```c
void MapDoorPutCallback(void)
{
    void  *hdl  = MapPutGetNowHdl();
    u_int *mdl  = MapPutGetModelPtr(hdl);
    u_int *door = Pk2GetAddr((u_int *)MapLoadGetDoorBuffPtr(), 0);
    u_int *draw = mdl;
    float (*mtx)[4];

    if (!GetObjDrawFLG())
        return;

    if (iBuffSw == 0) {
        draw = door;
        MapDoorCopyMatrxSgd((SGDFILEHEADER *)door, (SGDFILEHEADER *)mdl);
    }
    mtx = MapPutGetMatrixPtr(hdl);

    if (MapDoorSp) {
        MapLightSetPlayerOnly();
        MapDrawObj(mdl, mtx);                 /* tail call in asm */
        return;
    }
    if (iBuffSw == 0 && MapDoorAnimEnd) {
        MapLightSetPlayerOnly();
        MapDrawObj(door, mtx);
        return;
    }

    _SetPREVIOUSTRI2PRIM(NULL);
    gra3dSetLightData(MapPutGetLitPtr(hdl), NULL);
    gra3dExecPrelight((SGDFILEHEADER *)draw, mtx);
    MapLightSetPlayerOnly();
    MapDrawObj(draw, mtx);
    iBuffSw ^= 1;
}
```

## MapDoorAnim — 0x103C60, size 0x298 (166 words)

Starts the door animation. Double doors (two leaves) use MapManim, single doors use MapAnim.

```c
int MapDoorAnim(int type)
{
    MAP_DOOR_WRK *w;
    char *dat, *sel;
    sceVu0FVECTOR pos;      /* sp+0x00 */
    sceVu0FVECTOR rot;      /* sp+0x10 */
    int ids[4];             /* sp+0x20, copied from a temp at sp+0x30 with ldl/ldr/sdl/sdr */
    int i, id;

    if (MapDoorAnimPtr == NULL)
        return -5;
    w = MapDoorCheckID(MapDoorCtlID);
    if (w == NULL)
        return -1;

    dat = (char *)w->dat0;
    _SetVector(pos, *(float *)(dat + 0x30), *(float *)(dat + 0x34), *(float *)(dat + 0x38), 0.0f);
    _SetVector(rot, *(float *)(dat + 0x3C) * DEG2RAD,
                    *(float *)(dat + 0x40) * DEG2RAD,
                    *(float *)(dat + 0x44) * DEG2RAD, 0.0f);

    if (w->hdl == NULL) {
        MapDoorAnimEnd = 0;
        return 0;
    }

    sel = MapDoorAnimGetID4TypeLabel(type);
    MapPutSetZoffset(w->hdl, -20000.0f);

    if (sel[3] >= 0) {
        /* two-leaf door */
        int tmp[4] = { -1, sel[3], sel[2], -99 };
        *(struct { int v[4]; } *)ids = *(struct { int v[4]; } *)tmp;

        id = MapManimSetAnimEx(w->buf0, (char *)MapPutGetModelPtr(w->hdl),
                               (char *)MapDoorAnimPtr, ids, pos, rot, 0, 0x1100);
        MapDoorAnimID = id * 1000 + 1000;

        for (i = 0; i < 2; i++) {
            MapAnimSetCallback(ids[1 + i], MapDoorAnimCallback, (void *)i, (void *)(int)sel[4 + i]);
            MapHitSetDoorRec(*(int *)(dat + 0x04), i, GetPlyrFloor());
        }
    } else {
        /* one-leaf door */
        u_int *mdl = MapPutGetModelPtr(w->hdl);
        id = MapAnimRegistEx(sel[2], mdl, (u_int *)MapDoorAnimPtr,
                             (float (*)[4][4])MapPutGetMatrixPtr(w->hdl), pos, rot, 0x400, 3);
        MapDoorAnimID = id;
        MapAnimSetCallback(id, MapDoorAnimCallback, 0, 0);
        MapHitSetDoorRec(*(int *)(dat + 0x04), 0, GetPlyrFloor());

        {
            int f = sel[1] ? 0x20 : 0;               /* movz */
            MapAnimSetFlg(MapDoorAnimID, (w->buf0 == 0) ? (f | 4) : (f | 8));
        }
        MapAnimDeleteFlg(MapDoorAnimID, 2);          /* un-pause: start playing */
    }

    MapHitSetFlg(*(int *)(dat + 0x04), 1);
    MapDoorAnimEnd = 0;
    return 0;
}
```

Notes:
- `#define DEG2RAD 0.017453292f` (constant at 0x33F70C).
- `MapDoorAnimID = id * 1000 + 1000` is built with shifts: `(id*31*4 + id) * 8 + 1000`.
- The MapManimSetAnimEx return value is the head number, so the anim id is a "group" id.
- MapDoorSelList record bytes: [0] type, [1] flag (0x20), [2] first anim id,
  [3] second anim id (-1 = single door), [4],[5] callback args for the two leaves.

## MapDoorGetLight — 0x103EF8, size 0xC (3 words)

```c
GRA3DLIGHTDATA *MapDoorGetLight(void)
{
    return &MapDoorLight;        /* 0x34BFB0, name guessed */
}
```

## MapDoorSetAnimID — 0x103F08, size 0x190 (100 words)

Gets everything ready to open a door: which door it is, the player's room, the light,
the door sound and the door model.

```c
void MapDoorSetAnimID(int type)
{
    char *list;
    MAP_DOOR_WRK *w;

    list = (char *)MapDoorGetDatListPtr(type);
    if (list == NULL)
        return;

    *(short *)((char *)&plyr_wrk + 0x1B2) = type;
    MapDoorCtlID    = *(int *)(list + 0x00);
    MapDoorAnimType = type;
    MapDoorRoomNo   = GetPlyrAreaNo();
    MapDoorSetHitFlg(MapDoorCtlID, 0);
    SetPlayerHitRadius(75.0f);
    MapDoorAnimSetPos();
    ReqPlyrDoorMotion(*(u_short *)(list + 0x10), 0);

    w = MapDoorCheckID(MapDoorCtlID);

    if (MapMeiCheck(MapLoadGetHeadPtr(MapLoadGetBuffID(MapDoorRoomNo)))) {
        MapPutSetLitPtr(w->hdl, MapMeiGetLight());
    } else {
        MapLightSetScale(&MapDoorLight, MapDrawGetLightPtr(MapDoorRoomNo));
        MapPutSetLitPtr(w->hdl, &MapDoorLight);
        *(u_int *)MapPutGetFlgPtr(w->hdl) |= 0x20;
    }

    if (door_bank_id != -1)
        SndBankRelease(door_bank_id);
    door_bank_id = SndBankNew(*(u_short *)(list + 0x12), *(u_short *)(list + 0x12) - 1, -1);

    MapDoorLoadReq((char *)w->dat0 + 0x08);      /* door model name */

    MapDoorSp = 0;
    if (!gra3dIsMonotoneDrawEnable())
        return;
    if (strncmp((char *)w->dat0 + 0x08, "d226", 4) == 0 ||
        strncmp((char *)w->dat0 + 0x08, "d225", 4) == 0)
        MapDoorSp = 1;
}
```

Notes:
- Return value in v0 is not set on every path, so the function is probably `void`.
- MapLoadDoorDatList record fields used: +0x00 door id, +0x10 player motion id (u16),
  +0x12 sound bank file (u16).
- MDAT_DOOR +0x08 holds the door model name (a string like `"d226..."`).
- Doors d225 and d226 get special drawing only when monotone (black-and-white) drawing is on.

## DoorSEIsReady — 0x104098, size 0x18 (6 words)

```c
int DoorSEIsReady(void)
{
    return SndBankIsReady(door_bank_id);      /* tail jump */
}
```

## MapDoorAnimCheckPlay — 0x1040B0, size 0x18 (6 words)

```c
int MapDoorAnimCheckPlay(void)
{
    return MapAnimCheckPlay(MapDoorAnimID);   /* tail jump */
}
```

---

## Open questions
- Real name of the light data at 0x34BFB0.
- Meaning of MapPut flag 0x20 and MapAnim flag 0x20.
- SndBankNew argument meaning (file, file − 1, -1).
