# MapManim part 2 — draft C (UNVERIFIED)

> Hand-decoded from the MIPS (R5900) machine code. **Not compiled, not matched.**
> Covers 0x102D80 – 0x10325B (11 functions). With part 1, all 19 MapManim functions are drafted.

## What this part does (best guess)

When a room loads, the game calls `MapManimSetAnim*` with a model file (SGD) and a list of
animation ids, one per model piece. For every piece that has an animation:

1. a matrix record is taken from the pool and added to the group's chain,
2. `MapAnimRegistEx` starts the animation and tells it to write into that record's matrix,
3. the starting frame is set.

Each frame, `MapManimProc` copies every record's matrix back into the model file, so the
piece is drawn in its animated place.

## Struct fields learned here (adds to part 1)

```c
typedef struct MAPMANIM_MATRIX {   /* 0x50 bytes, pool of 255 at 0x346B00 */
    u_short flg;                   /* +0x00 bit 0 = in use */
    short   anim_id;               /* +0x02 id returned by MapAnimRegistEx */
    int     piece_no;              /* +0x04 which model piece (index in the id list) */
    char   *mim;                   /* +0x08 4th argument of SetAnimSub */
    struct MAPMANIM_MATRIX *next;  /* +0x0C */
    float   mat[4][4];             /* +0x10 animated matrix (written by MapAnim) */
} MAPMANIM_MATRIX;

typedef struct MAPMANIM_HEAD {     /* 0x14 bytes, 64 at 0x34BAB0 */
    int no;                        /* +0x00 */
    int id;                        /* +0x04 -1 = free */
    SGDFILEHEADER *sgd;            /* +0x08 model file */
    MAPMANIM_MATRIX *top;          /* +0x0C */
    int _10;
} MAPMANIM_HEAD;
```

SGDFILEHEADER: +0x08 = pointer to a list of 0xE0-byte piece records (matrix at +0 of each),
+0x14 = piece count (see `MapManimGetMatrixNumSgd` in part 1).

## Helpers called

| Address | Name |
|---|---|
| 0x102058 | MapAnimGetCtlArea__Fi |
| 0x1022F8 | MapAnimRegistEx__FiPUiT1PA3_A3_fPfT4ii |
| 0x23B308 | sceVu0UnitMatrix |
| 0x102BB0 / 0x102BC8 / 0x102C08 / 0x102C50 | part 1 helpers |

---

## MapManimSetAnimSub — 0x102D80, size 0x188 (98 words)

Mangled `FiiPcT2PiPfT5ii` = (int, int, char*, char*, int*, float*, float*, int, int).

```c
int MapManimSetAnimSub(int id, int num, char *sgd, char *mim, int *anim_ids,
                       float *pos, float *rot, int start_frame, int flg)
{
    MAPMANIM_HEAD *head;
    MAPMANIM_MATRIX *m;
    int mask, extra, i;
    short ret;

    head = MapManimGetFreeSpace(id);
    if (head == NULL)
        return -1;

    mask = (id == 0) ? 4 : 8;        /* li v1,8 ; movz v1,v0(4),s0 */
    head->sgd = (SGDFILEHEADER *)sgd;

    for (i = 0; i < num && anim_ids[i] != -99; i++) {
        extra = 0;
        if (anim_ids[i] < 0)
            continue;

        m = MapManimAddMatrix(head);
        if (m == NULL)
            return -2;

        m->piece_no = i;
        m->mim = mim;
        if (flg & 0x1000)
            extra = (i & 1) ? 0x800 : 4;

        ret = MapAnimRegistEx(anim_ids[i], (u_int *)sgd, (u_int *)mim,
                              (float (*)[4][4])m->mat, pos, rot,
                              flg | mask | extra, 3);
        m->anim_id = ret;
        anim_ids[i] = ret;                       /* writes the id back into the list */
        MapAnimGetCtlArea(ret)->_04 = start_frame;
    }
    return head->no;
}
```

Notes:
- The -99 end marker and the "skip negative ids" check are as decoded.
- `extra` is reset to 0 at the end of every loop (asm `daddu s2,zero,zero` in the back-branch delay slot).
- The last argument `3` to MapAnimRegistEx is a constant in the asm.

## MapManimSetAnim — 0x102F08, size 0x18 (6 words)

```c
int MapManimSetAnim(int id, char *sgd, char *mim, int *anim_ids, float *pos, float *rot,
                    int start_frame)
{
    return MapManimSetAnimEx(id, sgd, mim, anim_ids, pos, rot, start_frame, 0x150);
}
```

(A tail jump `j MapManimSetAnimEx` with `li t3,0x150`.)

## MapManimSetAnimEx2 — 0x102F20, size 0x48 (18 words)

```c
int MapManimSetAnimEx2(int id, int num, char *mim, int *anim_ids, float *pos, float *rot,
                       int start_frame, int flg)
{
    return MapManimSetAnimSub(id, num, NULL, mim, anim_ids, pos, rot, start_frame, flg);
}
```

## MapManimSetAnimEx — 0x102F68, size 0xA4 (41 words)

```c
int MapManimSetAnimEx(int id, char *sgd, char *mim, int *anim_ids, float *pos, float *rot,
                      int start_frame, int flg)
{
    return MapManimSetAnimSub(id, MapManimGetMatrixNumSgd(sgd), sgd, mim,
                              anim_ids, pos, rot, start_frame, flg);
}
```

## MapManimSetMatrixSgdOneSub — 0x103010, size 0x94 (37 words)

Copies each animated matrix into the matching piece record of the model file.

```c
void MapManimSetMatrixSgdOneSub(SGDFILEHEADER *sgd, MAPMANIM_HEAD *head)
{
    char *rec;
    MAPMANIM_MATRIX *m;
    int i;

    if (sgd == NULL)
        return;
    rec = *(char **)((char *)sgd + 0x08);
    if (rec == NULL)
        return;
    if (*(int *)((char *)sgd + 0x14) - 1 <= 0)
        return;
    m = head->top;
    if (m == NULL)
        return;

    for (i = 0; i < *(int *)((char *)sgd + 0x14) - 1 && m != NULL; i++, rec += 0xE0) {
        if (m->piece_no == i) {
            /* 4 x lqc2 / sqc2: copy 4x4 matrix */
            *(sceVu0FMATRIX *)rec = *(sceVu0FMATRIX *)m->mat;
            m = m->next;
        }
    }
}
```

Note: the loop stops at count − 1, not count (as decoded).

## MapManimSetMatrixSgdOne2 — 0x1030A8, size 0x34 (13 words)

```c
void MapManimSetMatrixSgdOne2(SGDFILEHEADER *sgd, int no)
{
    MapManimSetMatrixSgdOneSub(sgd, MapManimGetHeadPtr(no));
}
```

## MapManimSetMatrixSgdOne — 0x1030E0, size 0x20 (8 words)

```c
void MapManimSetMatrixSgdOne(MAPMANIM_HEAD *head)
{
    MapManimSetMatrixSgdOneSub(head->sgd, head);
}
```

## MapManimUnitMatrix — 0x103100, size 0x78 (30 words)

Resets every piece of one group to "no movement", then pushes that into the model.

```c
void MapManimUnitMatrix(int no)
{
    MAPMANIM_HEAD *h;
    MAPMANIM_MATRIX *m;

    if ((u_int)no >= 64)
        return;
    h = &MapManimHead[no];
    if (h == NULL)
        return;

    for (m = h->top; m != NULL; m = m->next)
        sceVu0UnitMatrix(m->mat);
    MapManimSetMatrixSgdOne(h);
}
```

## MapManimProc — 0x103178, size 0x7C (31 words)

Called every frame from MapAnimProc.

```c
void MapManimProc(void)
{
    MAPMANIM_HEAD *h = MapManimHead;
    int i;

    for (i = 63; i >= 0; i--, h++)
        if (h->id != -1)
            MapManimSetMatrixSgdOne(h);
}
```

## MapManimInit — 0x1031F8, size 0x64 (25 words)

```c
void MapManimInit(void)
{
    int i;

    for (i = 254; i >= 0; i--)
        MapManimMatrix[i].flg = 0;
    for (i = 63; i >= 0; i--)
        MapManimHead[i].id = -1;
}
```

Both loops run from the last entry down to the first and have 3 `nop`s of R5900
short-loop padding.

---

## Open questions
- Real names of the tables at 0x346B00 and 0x34BAB0 (still guessed).
- Meaning of the flag values 0x150, 0x1000, 0x800, 4/8 (4/8 match MapAnimDeleteBuffID).
- Why SetMatrixSgdOneSub stops one piece early (maybe the last record is the root).
