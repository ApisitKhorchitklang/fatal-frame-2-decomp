# MapDoor part 1 — draft C (UNVERIFIED)

> Hand-decoded from the MIPS (R5900) machine code. **Not compiled, not matched.**
> Covers 0x103260 – 0x1036BF (11 of 30 MapDoor functions).
> Part 2 starts at 0x1036C0 (MapDoorAnimGetID4TypeLabel).

Not to be confused with `src/game/door.c`, which is a different, already-matched file.

## Data used

| Address | Name | Notes |
|---|---|---|
| 0x26B520 | MapLoadDoorDatList | 208 entries x 0x60 bytes (size 0x4E00) |
| 0x340A30 | MapDoorCtlID | door currently being worked (-1 = none) |
| 0x340A34 | MapDoorAnimPtr | not touched by Init |
| 0x340A38 | MapDoorAnimID | |
| 0x340A3C | MapDoorAnimType | |
| 0x340A40 | MapDoorRoomNo | |
| 0x340A44 | door_bank_id | sound bank for door sounds (-1 = none) |
| 0x34D350 | *(no name; guessed `MapDoorWrk`)* | 16 entries x 0x14 bytes |

```c
typedef struct MAP_DOOR_WRK {   /* 0x14 bytes, 16 at 0x34D350 (name guessed) */
    int        buf0;            /* +0x00 room buffer the door belongs to (-1 = free) */
    int        buf1;            /* +0x04 second room buffer (-1 = none) */
    MDAT_DOOR *dat0;            /* +0x08 door data from buf0 */
    MDAT_DOOR *dat1;            /* +0x0C door data from buf1 */
    void      *hdl;             /* +0x10 MapPut draw handle */
} MAP_DOOR_WRK;

/* MDAT_DOOR fields seen: +0x2C id, +0x48 hit flag */
```

A door sits between two rooms, so each slot can point at the door data of both rooms.

## Helpers called

| Address | Name |
|---|---|
| 0x1089C0 | MapLoadGetBuffID__Fi |
| 0x108A48 | MapLoadGetRoomNoNow__Fv |
| 0x104A38 | MapDrawGetCenPos__FPvPA3_f |
| 0x104B40 | MapDrawGetLightPtr4BuffID2__Fi |
| 0x107860 | MapLightMakeDual__FP14GRA3DLIGHTDATAN20Pf |
| 0x10C510 | MapPutSetBuffID__FPvi |
| 0x226D28 | SndBankRelease |
| 0x23AEF0 | sceVu0AddVector |

---

## MapDoorGetDatListPtr — 0x103260, size 0x2C (11 words)

```c
MDAT_DOOR_LIST *MapDoorGetDatListPtr(int no)
{
    if ((u_int)no >= 208)
        return NULL;
    return &MapLoadDoorDatList[no];      /* 0x60 bytes each */
}
```

## MapDoorMakeDualRoomLight — 0x103290, size 0xA4 (41 words)

Mixes the lights of the two rooms on each side of a door.

```c
void MapDoorMakeDualRoomLight(GRA3DLIGHTDATA *light, float *pos, void *model)
{
    sceVu0FVECTOR center;     /* sp+0x00 */
    sceVu0FVECTOR v;          /* sp+0x10 */
    int buf;
    GRA3DLIGHTDATA *other, *mine;

    *(u_long128 *)v = *(u_long128 *)pos;          /* lq / sq */
    buf = MapLoadGetBuffID(MapLoadGetRoomNoNow());
    if (buf < 0)
        return;

    MapDrawGetCenPos(model, (float (*)[4])center);
    sceVu0AddVector(center, v, center);

    other = MapDrawGetLightPtr4BuffID2(buf ^ 1);
    mine  = MapDrawGetLightPtr4BuffID2(buf);
    MapLightMakeDual(light, other, mine, center);
}
```

## MapDoorCheckID — 0x103338, size 0x50 (20 words)

```c
MAP_DOOR_WRK *MapDoorCheckID(int id)
{
    MAP_DOOR_WRK *w = MapDoorWrk;
    int i;

    for (i = 0; i < 16; i++, w++) {
        if (w->buf0 == -1)  continue;
        if (w->dat0 == NULL) continue;
        if (*(int *)((char *)w->dat0 + 0x2C) == id)
            return w;
    }
    return NULL;
}
```

## MapDoorDeleteBuff — 0x103388, size 0xA8 (42 words)

Called when a room is unloaded. Doors of that room either disappear or move over to
the other room's data.

```c
void MapDoorDeleteBuff(int buf)
{
    MAP_DOOR_WRK *w = MapDoorWrk;
    int i, nb;

    for (i = 15; i >= 0; i--, w++) {
        if (w->buf1 == buf) {
            w->buf1 = -1;
            w->dat1 = NULL;
        }
        if (w->buf0 == buf) {
            nb = w->buf1;
            w->buf0 = nb;
            w->dat0 = w->dat1;
            w->buf1 = -1;
            w->dat1 = NULL;
            if (nb != -1 && w->hdl != NULL)
                MapPutSetBuffID(w->hdl, nb);
        }
    }
}
```

## MapDoorAdd — 0x103430, size 0x158 (86 words)

```c
MAP_DOOR_WRK *MapDoorAdd(int buf, MDAT_DOOR *dat)
{
    MAP_DOOR_WRK *w;

    w = MapDoorCheckID(*(int *)((char *)dat + 0x2C));
    if (w != NULL) {
        /* door already known from the other room: just link this room's copy */
        w->buf1 = buf;
        w->dat1 = dat;
        if (*(int *)((char *)dat + 0x2C) == MapDoorCtlID)
            *(int *)((char *)dat + 0x48) = 0;
        return NULL;
    }

    if (MapDoorGetFree() == NULL)    /* inlined; see note */
        return NULL;
    w = MapDoorGetFree();            /* inlined again */
    w->buf0 = buf;
    w->dat0 = dat;
    return w;
}

/* inlined twice in MapDoorAdd (no separate symbol): */
static MAP_DOOR_WRK *MapDoorGetFree(void)
{
    MAP_DOOR_WRK *w = MapDoorWrk;
    int i;
    for (i = 0; i < 16; i++, w++) {
        if (w->buf0 == -1) {
            w->buf1 = -1;
            w->dat0 = NULL;
            w->hdl  = NULL;
            w->dat1 = NULL;
            return w;
        }
    }
    return NULL;
}
```

Note: the asm really runs the "find free slot" loop twice. The first result is only
checked for NULL. Since the first pass doesn't claim the slot, the second pass finds the
same one. The real source may be a macro or an inline function used twice.

## MapDoorSetStat — 0x103588, size 0x8 (2 words)

```c
void MapDoorSetStat(u_int wrk, void *hdl)
{
    ((MAP_DOOR_WRK *)wrk)->hdl = hdl;    /* sw a1,0x10(a0) */
}
```

(Probably a callback, so the first argument is typed `u_int`.)

## MapDoorSetHitFlg — 0x103590, size 0x48 (18 words)

```c
int MapDoorSetHitFlg(int id, int flg)
{
    MAP_DOOR_WRK *w = MapDoorCheckID(id);

    if (w == NULL)
        return -1;
    *(int *)((char *)w->dat0 + 0x48) = flg;
    if (w->dat1 != NULL)
        *(int *)((char *)w->dat1 + 0x48) = flg;
    return 0;
}
```

## MapDoorGetHitFlg — 0x1035D8, size 0x30 (12 words)

```c
int MapDoorGetHitFlg(int id)
{
    MAP_DOOR_WRK *w = MapDoorCheckID(id);

    if (w == NULL)
        return 1;
    return *(int *)((char *)w->dat0 + 0x48);
}
```

## MapDoorGetHdl — 0x103608, size 0x2C (11 words)

```c
void *MapDoorGetHdl(int id)
{
    MAP_DOOR_WRK *w = MapDoorCheckID(id);

    if (w == NULL)
        return NULL;
    return w->hdl;
}
```

## MapDoorInit — 0x103638, size 0x50 (20 words)

```c
void MapDoorInit(void)
{
    MAP_DOOR_WRK *w = MapDoorWrk;
    int i;

    MapDoorRoomNo   = -1;
    MapDoorCtlID    = -1;
    MapDoorAnimID   = -1;
    MapDoorAnimType = -1;

    for (i = 15; i >= 0; i--, w++) {
        w->buf0 = -1;
        w->dat0 = NULL;
        w->buf1 = -1;
        w->dat1 = NULL;
    }
    door_bank_id = -1;
}
```

## MapDoorRelease — 0x103688, size 0x38 (14 words)

```c
void MapDoorRelease(void)
{
    if (door_bank_id != -1) {
        SndBankRelease(door_bank_id);
        door_bank_id = -1;
    }
}
```

---

## Open questions
- Real name of the 16-slot table at 0x34D350.
- MapDoorAdd returns NULL on the "already known" path. Callers should confirm the return type.
- If no free slot is found, the second inlined search returns NULL and the asm would store
  through a NULL pointer. That can't happen in practice, because the first search already
  returned early.
