# MapDoor part 2 — draft C (UNVERIFIED)

> Hand-decoded from the MIPS (R5900) machine code. **Not compiled, not matched.**
> Covers 0x1036C0 – 0x103B0F (6 functions; 17 of 30 MapDoor functions done).
> Part 3 starts at 0x103B10 (MapDoorPutCallback).

## Data used

| Address | Name | Notes |
|---|---|---|
| 0x270320 | MapDoorSelList.1107 | 6-byte records, ends with 0xFF; 16 entries + end (size 0x66) |
| 0x26B520 | MapLoadDoorDatList | 0x60-byte records (see below) |
| 0x340A30 | MapDoorCtlID | |
| 0x340A3C | MapDoorAnimType | used as the index into MapLoadDoorDatList |
| 0x340A4C | MapDoorReqID | load request id |
| 0x340A50 | MapDoorAnimEnd | set to 1 when the door animation ends |
| 0x2E0D00 | (player work, name guessed `plyr_wrk`) | +0x10 position, +0x54 Y rotation |
| 0x33F700 / 04 / 08 | float constants | all = 0.017453292 (π/180, degrees → radians) |

MapDoorSelList contents (observed):

```
type b1 b2 b3 b4 b5
 00  00 00 ff 00 00     08  00 0c 06 00 02
 01  01 01 ff 00 00     09  00 0c 06 00 02
 02  00 02 ff 00 00     0a  00 08 0e 01 00
 03  01 03 ff 00 00     0b  00 08 0e 01 00
 04  00 04 ff 00 00     0c  00 09 ff 00 00
 05  00 04 ff 00 00     0d  00 09 ff 00 00
 06  00 05 ff 00 00     0e  00 0a ff 00 00
 07  00 05 ff 00 00     0f  01 0b ff 00 00
 ff ff ff ff (end)
```

Fields of a MapLoadDoorDatList record seen here:
`+0x20` player position offset (vec4), `+0x30` sister position offset (vec4),
`+0x50` player base angle (float, degrees), `+0x54` sister base angle (float, degrees).

MDAT_DOOR fields seen here: `+0x04` hit id, `+0x30..0x38` position, `+0x3C/0x40/0x44` rotation X/Y/Z in degrees.

## Helpers called

| Address | Name |
|---|---|
| 0x101518 | FurnLoadOne__FPCcPcPi |
| 0x105EE8 | MapHitDeleteFlg__Fii |
| 0x1063B0 | MapHitSetDoorHit__FiiPA3_f |
| 0x108020 | MapLoadGetDoorBuffPtr__Fv |
| 0x108228 | MapLoadGetHeader__Fv |
| 0x12AF50 | IsLoadEnd__Fi |
| 0x1912F8 | sgdRemap__FP13SGDFILEHEADER |
| 0x1EFE08 | Pk2GetAddr__FPUii |
| 0x213FE8 | ChangeForceTraceMode__Fv |
| 0x214AF0 | IsSisWrk__Fv |
| 0x219A38 | GetSisJoinFlg__Fv |
| 0x2175F0 | SetSisterPos__FPf |
| 0x2176C8 | SetSisterRotY__Ff |
| 0x2176F0 | SetSisterFloorPL__Fv |
| 0x220EF8 | RotLimitChk__FPf |
| 0x221938 | _SetVector__FPfffff |
| 0x23A9E0 | sceVu0ApplyMatrix |
| 0x23B308 / 0x23B3D8 / 0x23B4C8 / 0x23B5C0 | sceVu0UnitMatrix / RotMatrixZ / RotMatrixX / RotMatrixY |

---

## MapDoorAnimGetID4TypeLabel — 0x1036C0, size 0x50 (20 words)

```c
char *MapDoorAnimGetID4TypeLabel(int type)
{
    char *p = MapDoorSelList;

    for (; p[0] != -1; p += 6)        /* lb: signed byte compare */
        if (p[0] == type)
            return p;
    return NULL;
}
```

## MapDoorAnimSetPos — 0x103710, size 0x298 (166 words)

Puts the player (and the sister, if she is with you) in the right place and facing the
right way when walking through a door.

```c
#define DEG2RAD 0.017453292f        /* constants at 0x33F700/04/08 */

static float MapDoorTurnAngle(float r, float base)   /* written twice inline in the asm */
{
    if (r < -3.0f && -86.0f < r)
        return base - r;
    if (r >= 176.0f || r <= 93.0f)
        return base + r;
    return base - r;
}

int MapDoorAnimSetPos(void)
{
    MAP_DOOR_WRK *w;
    char *list;
    char *dat;
    float m[4][4];             /* sp+0x00 */
    sceVu0FVECTOR pos;         /* sp+0x40 */
    sceVu0FVECTOR spos;        /* sp+0x50 */
    float rx, ry, rz;
    char *hdr;

    w = MapDoorCheckID(MapDoorCtlID);
    if (w == NULL)
        return -1;
    list = (char *)MapDoorGetDatListPtr(MapDoorAnimType);
    if (list == NULL)
        return -2;

    dat = (char *)w->dat0;
    _SetVector(pos, *(float *)(dat + 0x30), *(float *)(dat + 0x34), *(float *)(dat + 0x38), 1.0f);
    rx = *(float *)(dat + 0x3C) * DEG2RAD;
    ry = *(float *)(dat + 0x40) * DEG2RAD;
    rz = *(float *)(dat + 0x44) * DEG2RAD;

    sceVu0UnitMatrix(m);
    m[0][0] =  25.0f;
    m[1][1] = -25.0f;
    m[2][2] = -25.0f;
    sceVu0RotMatrixZ(m, m,  rz);
    sceVu0RotMatrixX(m, m, -rx);
    sceVu0RotMatrixY(m, m, -ry);
    *(u_long128 *)m[3] = *(u_long128 *)pos;
    m[3][3] = 1.0f;

    /* player */
    sceVu0ApplyMatrix((float *)((char *)&plyr_wrk + 0x10), m, (float *)(list + 0x20));
    *(float *)((char *)&plyr_wrk + 0x54) =
        MapDoorTurnAngle(*(float *)(dat + 0x40), *(float *)(list + 0x50)) * DEG2RAD;
    RotLimitChk((float *)((char *)&plyr_wrk + 0x54));

    /* sister, only if she is following */
    if (!IsSisWrk())
        return 0;
    if (!GetSisJoinFlg())
        return 0;

    hdr = (char *)MapLoadGetHeader();
    _SetVector(spos, *(float *)(hdr + 0x10), *(float *)(hdr + 0x14), *(float *)(hdr + 0x18), 1.0f);
    /* inline VU0: vadd.xyzw */
    spos[0] += ((float *)(list + 0x30))[0];
    spos[1] += ((float *)(list + 0x30))[1];
    spos[2] += ((float *)(list + 0x30))[2];
    spos[3] += ((float *)(list + 0x30))[3];
    SetSisterPos(spos);
    SetSisterFloorPL();
    SetSisterRotY(MapDoorTurnAngle(*(float *)(dat + 0x40), *(float *)(list + 0x54)) * DEG2RAD);
    ChangeForceTraceMode();
    return 0;
}
```

Notes:
- `MapDoorTurnAngle` is my helper name. The asm repeats the same compare chain twice
  (once with list+0x50, once with list+0x54). The original may be a macro or plain repeated code.
- Compare chain as decoded: `c.lt.s` + `bc1f` / `bc1tl` / `bc1fl` with -3, -86, 176 and 93.
- The rotation is read in degrees and multiplied by π/180 before use.

## MapDoorLoadReq — 0x1039A8, size 0x34 (13 words)

```c
void MapDoorLoadReq(char *name)
{
    FurnLoadOne(name, (char *)MapLoadGetDoorBuffPtr(), &MapDoorReqID);
}
```

## MapDoorCheckLoad — 0x1039E0, size 0x54 (21 words)

```c
int MapDoorCheckLoad(void)
{
    int done = IsLoadEnd(MapDoorReqID);

    if (done)
        sgdRemap((SGDFILEHEADER *)Pk2GetAddr((u_int *)MapLoadGetDoorBuffPtr(), 0));
    return done;
}
```

## MapDoorAnimCallback — 0x103A38, size 0x70 (28 words)

Called by MapAnim every frame while a door animation plays.

```c
int MapDoorAnimCallback(int id, float (*mtx)[4], void *a, void *b)
{
    if (MapDoorCtlID < 0)
        return 0;

    MapHitSetDoorHit((int)a, (int)b, mtx);   /* move the door's "bump" area with it */
    if (id >= 0)
        return 0;

    /* id == -1: the animation has finished */
    MapDoorAnimEnd = 1;
    MapHitDeleteFlg(*(int *)((char *)MapDoorCheckID(MapDoorCtlID)->dat0 + 0x04), 1);
    return 0;
}
```

**Note for MapAnim part 2:** this callback treats `id < 0` as "animation finished".
So in MapAnimOne, the callback's first argument is probably
`(p->_04 < total) ? p->id : -1`, the opposite of what the part 2 draft guessed.
That draft should be re-checked against the asm.

## MapDoorCopyMatrxSgd — 0x103AA8, size 0x68 (26 words)

```c
void MapDoorCopyMatrxSgd(SGDFILEHEADER *dst, SGDFILEHEADER *src)
{
    char *d = *(char **)((char *)dst + 0x08);
    char *s = *(char **)((char *)src + 0x08);
    int i;

    for (i = 0; i < *(int *)((char *)dst + 0x14) - 1; i++) {
        /* 4 x lqc2 / sqc2 */
        *(sceVu0FMATRIX *)(d + i * 0xE0) = *(sceVu0FMATRIX *)(s + i * 0xE0);
    }
}
```

Same "count − 1" loop as MapManimSetMatrixSgdOneSub.

---

## Open questions
- Is 0x2E0D00 really `plyr_wrk`? It's used here as player position (+0x10) and Y angle (+0x54).
- What bytes 1–5 of each MapDoorSelList record mean.
- Why MapDoorGetDatListPtr is called with MapDoorAnimType and not a door id.
