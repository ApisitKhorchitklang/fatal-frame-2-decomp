# MapAnim part 2 — draft C (UNVERIFIED)

> Hand-decoded from the MIPS (R5900) machine code. **Not compiled, not matched.**
> Treat every line as a guess to be checked by whoever does the matching build.
> Covers 0x102498 – 0x102AFF (7 functions). Part 1 covered 0x101F18 – 0x102494.

## Correction to part 1

GCC 2.x writes array sizes in mangled names as **size − 1**.
So `PA3_f` means `float (*)[4]` and `PA3_A3_f` means `float (*)[4][4]`.
Part 1 wrote `[3]` / `[3][3]` — read those as `[4]` / `[4][4]`.

## Struct layout learned here (MAP_ANIM_CTL, 0x80 bytes, 32 of them at 0x3456A0)

| Offset | Meaning (guess) |
|---|---|
| 0x00 | flg (bit 0 used, bit 1 paused/hold, 0x4/0x8 buffer id, 0x10 loop, 0x20 add PI to Y rot, 0x80 hold at end, 0x100 / 0x200 see below) |
| 0x04 | current frame counter |
| 0x40 | RST rot[4]  (x, y, z, w) — written by motGetFrameDataRT |
| 0x50 | RST scale[4] |
| 0x60 | RST trans[4] |
| 0x70 | callback arg 1 |
| 0x74 | callback arg 2 |

(id, ani, mim, mtx, callback, rot/pos offsets: see part 1.)

## Helpers called

| Address | Name |
|---|---|
| 0x1E4BC8 | motGetFrameDataRT__FP8RST_DATAPUiUiUi |
| 0x1E2720 | motInitMotCtrlEx |
| 0x1E1E18 | motFreeANI_CTRL |
| 0x220EF8 | RotLimitChk__FPf |
| 0x23B308 | sceVu0UnitMatrix |
| 0x23B3D8 | sceVu0RotMatrixZ |
| 0x23B4C8 | sceVu0RotMatrixX |
| 0x23B5C0 | sceVu0RotMatrixY |
| 0x24EE88 / 0x24F128 / 0x24F6E8 | fptodp / dpadd / dptofp (soft double math) |
| 0x254100 | memset |
| 0x103178 | MapManimProc__Fv |

Constant 0x330518 = 0x400921FB54442D18 = PI as a double.

---

## MapAnimCall — 0x102498, size 0xA4 (41 words)

```c
int MapAnimCall(int no, int arg)
{
    MAP_ANIM_CTL *p = MapAnimGetCtlArea(no);
    ANI_CTRL *ani;
    u_int *mdl;

    if (p == NULL)
        return -1;

    ani = p->ani;
    p->_04 = 0;
    mdl = *(u_int **)((char *)ani + 0xCC);    /* keep model pointer */
    memset(ani, 0, 0x80);
    *(u_int **)((char *)ani + 0xCC) = mdl;

    if (p->mim) {
        motInitMotCtrlEx((MOT_CTRL *)((char *)ani + 0x6C), p->mim, NULL, arg);
        *(u_int *)((char *)ani + 0xF8) = *p->mim;
    }
    p->flg &= ~2;
    return p->id;
}
```

## MapAnimDelete — 0x102540, size 0x50 (20 words)

```c
void MapAnimDelete(int no)
{
    MAP_ANIM_CTL *p = MapAnimGetCtlArea(no);

    if (p && p->ani) {
        motFreeANI_CTRL(p->ani);
        p->flg = 0;
        p->ani = NULL;
        p->_04 = 0;
    }
}
```

## MapAnimDeleteBuffID — 0x102590, size 0x84 (33 words)

```c
void MapAnimDeleteBuffID(int buf)
{
    MAP_ANIM_CTL *p = MapAnimCtl;
    int mask = (buf == 0) ? 4 : 8;   /* asm: li s2,8 ; movz s2,v1,a0 */
    int i;

    for (i = 0; i < 32; i++, p++) {
        if ((p->flg & 1) && ((short)p->flg & mask))
            MapAnimDelete(i);
    }
}
```

## MapAnimDeleteAll — 0x102618, size 0x64 (25 words + nop pad)

```c
void MapAnimDeleteAll(void)
{
    int i;
    for (i = 0; i < 32; i++)
        if (MapAnimCtl[i].flg & 1)
            MapAnimDelete(i);
}
```

## MapAnimOne — 0x102680, size 0x398 (230 words)

Stack frame 0xC0. Registers: s0 = p, s1 = mtx, s2 = arg, s3 = ani+0x6C, s4 = no.

```c
void MapAnimOne(int no, float (*mtx)[4], int arg)
{
    MAP_ANIM_CTL *p = MapAnimGetCtlArea(no);
    ANI_CTRL *ani;
    float local[4][4];   /* sp+0x00 */
    float tmp;           /* sp+0x40 */
    float m2[4][4];      /* sp+0x50 */

    if (p == NULL)
        return;
    ani = p->ani;
    if (*(u_int **)((char *)ani + 0x70) == NULL)
        return;

    if (*(char **)((char *)ani + 0xCC) != NULL)
        *(int *)(*(char **)(*(char **)((char *)ani + 0xCC) + 8) + 0xD4) = 0;

    motGetFrameDataRT((RST_DATA *)((char *)p + 0x40),
                      *(u_int **)((char *)ani + 0x70),
                      p->_04, p->_04 == 0);

    /* asm reads 64-bit word and tests (& 0x03000000) == 0x01000000;
       maybe a bitfield. Same as (flg & 0x300) != 0x100. */
    if ((p->flg & 0x300) != 0x100) {
        tmp = p->rot[1];
        if (p->flg & 0x20)
            tmp = (float)((double)p->rot[1] + PI);   /* soft double */
        RotLimitChk(&tmp);

        sceVu0UnitMatrix(local);
        local[0][0] =  25.0f;
        local[1][1] = -25.0f;
        local[2][2] = -25.0f;
        sceVu0RotMatrixX(local, local, p->rot[0]);
        sceVu0RotMatrixY(local, local, tmp);
        sceVu0RotMatrixZ(local, local, p->rot[2]);
        *(sceVu0FVECTOR *)local[3] = *(sceVu0FVECTOR *)p->pos;   /* lq/sq */
        local[3][3] = 1.0f;
    }

    /* build output from the animation frame (RST) */
    sceVu0UnitMatrix(mtx);
    mtx[0][0] = p->scale[0];   /* +0x50 */
    mtx[1][1] = p->scale[1];   /* +0x54 */
    mtx[2][2] = p->scale[2];   /* +0x58 */
    if (arg & 1) {
        sceVu0RotMatrixX(mtx, mtx, p->rst_rot[0]);   /* +0x40 */
        sceVu0RotMatrixY(mtx, mtx, p->rst_rot[1]);   /* +0x44 */
        sceVu0RotMatrixZ(mtx, mtx, p->rst_rot[2]);   /* +0x48 */
    }
    *(sceVu0FVECTOR *)mtx[3] = *(sceVu0FVECTOR *)p->trans;   /* +0x60 */
    mtx[3][3] = 1.0f;

    if (!(arg & 0x100))
        MulMatrixInline(mtx, mtx, local);   /* inline VU0: row i = sum_j mtx[i][j]*local[j] */

    if (!(arg & 2))
        p->_04++;

    if ((p->flg & 0x200) && p->callback) {
        CopyMatrixInline(m2, *p->mtx);       /* lqc2 / sqc2 */
        if (p->flg & 0x100)
            MulMatrixInline(m2, m2, local);
        /* CHECK: li a0,-1 sits in the branch delay slot; lh a0,id runs on the
           other path. Direction of this test must be re-checked. */
        p->callback((p->_04 < *(u_int *)((char *)ani + 0x6C + 0x10)) ? -1 : p->id,
                    m2, p->cb_arg, p->cb_arg2);
    }

    if (p->_04 >= *(u_int *)((char *)ani + 0x7C)) {
        if (p->flg & 0x10)
            p->_04 = 0;            /* loop */
        else if (p->flg & 0x80)
            p->flg |= 2;           /* hold on last frame */
        else
            MapAnimDelete(no);     /* finished: remove */
    }
}
```

Note: `MulMatrixInline` / `CopyMatrixInline` are placeholders. The original likely used
inline `asm` blocks or a macro (lqc2, vmula/vmadd x16, sqc2). Not a real call.

## MapAnimProc — 0x102A18, size 0x80 (32 words)

```c
void MapAnimProc(void)
{
    MAP_ANIM_CTL *p = MapAnimCtl;
    int i;

    for (i = 0; i < 32; i++, p++) {
        if (!(p->flg & 1)) continue;
        if (p->flg & 2)    continue;
        MapAnimOne(i, (float (*)[4])p->mtx, (u_short)(p->flg & 0x100));
    }
    MapManimProc();
}
```

## MapAnimInit — 0x102A98, size 0x68 (26 words)

```c
void MapAnimInit(void)
{
    int i;
    for (i = 31; i >= 0; i--)
        memset(&MapAnimCtl[i], 0, 0x80);
    motFreeANI_CTRL(&MapAnimAniCtrl0);   /* 0x3466A0 */
    motFreeANI_CTRL(&MapAnimAniCtrl1);   /* 0x3468D0 */
}
```

---

## Open questions
- Callback first argument: which side gets -1 (see CHECK above).
- The 64-bit flag test in MapAnimOne may mean `flg` is part of a bitfield struct.
- Field names (rot, pos, scale, trans, cb_arg) are guesses.
