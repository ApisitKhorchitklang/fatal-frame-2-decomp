# MapAnim (part 1 of 2) — UNVERIFIED DRAFT C

> **UNVERIFIED.** Hand-decoded from the raw bytes of SLUS_207.66 (0x101F18–0x102494, 13 functions).
> Nothing here has been compiled or matched. Use it as a starting point for matching work.
> Every function's instruction count was checked against its `size:` in `config/us/symbol_addrs.txt`.
> Part 2 (MapAnimCall … MapAnimInit, 0x102498–0x102AFC) is still to do.

## What this file does (plain words)
Rooms have moving parts: swinging lamps, doors, cloth, and so on.
MapAnim keeps a table of 32 "slots". Each slot is one moving part.
A slot remembers the model, where it sits in the room, its animation data, and some on/off switches.
Part 1 covers: finding a slot, taking a free slot, reading and changing the switches, and registering a new moving part.

## Data

```cpp
// 32 slots at 0x3456A0 (no name in symbol_addrs.txt), 0x80 bytes each
typedef struct {
    short    id;          // 0x00  slot number (0..31)
    u_short  flg;         // 0x02  bit 0 = in use, 0x200 = has callback, 0x400/0x800 = use fixed ANI_CTRL
    int      _04;         // 0x04  cleared when a slot is taken
    u_int   *mim;         // 0x08  animation data passed to MapAnimRegistEx
    float  (*mtx)[3][3];  // 0x0C  hmm: really a pointer to a matrix (type from the mangled name)
    ANI_CTRL *ani;        // 0x10  animation control; ani->+0xCC holds the model address
    char     _14[0x0C];
    float    pos[4];      // 0x20  copied with lq/sq (16 bytes)
    float    rot[4];      // 0x30  set by _SetVector(rot, r[0], -r[1], -r[2], 1.0f)
    char     _40[0x30];
    void    *cb_arg;      // 0x70
    void    *cb_arg2;     // 0x74
    int    (*callback)(int, float (*)[3], void *, void *);  // 0x78
    char     _7C[4];
} MAP_ANIM_CTL;           // 0x80 bytes

MAP_ANIM_CTL MapAnimCtl[32];   // 0x3456A0
ANI_CTRL MapAnimAniCtrl0;      // 0x3466A0 (used when flg & 0x400)
ANI_CTRL MapAnimAniCtrl1;      // 0x3468D0 (used when flg & 0x800), 0x230 after the first
```
All names in this block are invented. The offsets come from the code.

## Functions

```cpp
// 0x101F18  size 0x64
// Find the slot that already uses this model + matrix.
MAP_ANIM_CTL *MapAnimGetCtlPtr(u_int *mdl, float (*mtx)[3][3])
{
    int i;
    MAP_ANIM_CTL *p = MapAnimCtl;

    for (i = 0; i < 32; i++, p++) {
        if (!(p->flg & 1)) continue;
        if (p->ani == NULL) continue;
        if (*(u_int **)((char *)p->ani + 0xCC) != mdl) continue;
        if (p->mtx == mtx) return p;
    }
    return NULL;
}

// 0x101F80  size 0xC0
MAP_ANIM_CTL *MapAnimGetFreeCtlEx(int flg)
{
    int i;
    MAP_ANIM_CTL *p = MapAnimCtl;

    for (i = 0; i < 32; i++, p++) {
        if (p->flg & 1) continue;

        p->id  = i;
        p->flg = 1;
        p->_04 = 0;
        if (flg & 0x400) {
            motFreeANI_CTRL(&MapAnimAniCtrl0);
            p->ani = &MapAnimAniCtrl0;
        } else if (flg & 0x800) {
            motFreeANI_CTRL(&MapAnimAniCtrl1);
            p->ani = &MapAnimAniCtrl1;
        } else {
            p->ani = motGetANI_CTRL();
        }
        return p;
    }
    return NULL;
}

// 0x102040  size 0x18  (tail call)
MAP_ANIM_CTL *MapAnimGetFreeCtl(void) { return MapAnimGetFreeCtlEx(0); }

// 0x102058  size 0x24 (+nop)
MAP_ANIM_CTL *MapAnimGetCtlArea(int no)
{
    if ((u_int)no < 32) return &MapAnimCtl[no];
    return NULL;
}

// 0x102080  size 0x34 (+nop)
int MapAnimCheckPlay(int no)
{
    MAP_ANIM_CTL *p = MapAnimGetCtlArea(no);
    if (p == NULL) return -1;
    return (p->flg & 1) != 0;
}

// 0x1020B8  size 0x38
// Returns the slot only if it is in use.
MAP_ANIM_CTL *MapAnimGetUseHeader(int no)
{
    MAP_ANIM_CTL *p = MapAnimGetCtlArea(no);
    if (p == NULL) return NULL;
    return (p->flg & 1) ? p : NULL;     // asm: movz
}

// 0x1020F0  size 0x3C (+nop)
void MapAnimSetFlg(int no, int flg)
{
    MAP_ANIM_CTL *p = MapAnimGetUseHeader(no);
    if (p) p->flg |= flg;
}

// 0x102130  size 0x3C (+nop)
void MapAnimDeleteFlg(int no, int flg)
{
    MAP_ANIM_CTL *p = MapAnimGetUseHeader(no);
    if (p) p->flg &= ~flg;
}

// 0x102170  size 0x30
int MapAnimGetFlg(int no)
{
    MAP_ANIM_CTL *p = MapAnimGetUseHeader(no);
    if (p == NULL) return -1;
    return (short)p->flg;               // asm: sll 16 / sra 16
}

// 0x1021A0  size 0x74 (+nop)
void MapAnimSetCallback(int no, int (*func)(int, float (*)[3], void *, void *),
                        void *arg, void *arg2)
{
    MAP_ANIM_CTL *p = MapAnimGetUseHeader(no);
    if (p == NULL) return;

    p->cb_arg   = arg;
    p->cb_arg2  = arg2;
    p->callback = func;
    if (func) p->flg |= 0x200;
    else      p->flg &= ~0x200;
}

// 0x102218  size 0xDC
// Sets up face/shape animation ("mime") data for a slot.
int MapAnimRegstMim(int no, u_int *mim, u_int *unused)
{
    MAP_ANIM_CTL *p = MapAnimGetCtlArea(no);
    ANI_CTRL *ani;
    MIME_DAT *dat;
    u_int *work;
    int ret;
    u_int i;

    if (p == NULL) return 0;
    if (mim != NULL) return 0;          // !! see note below

    ani = p->ani;
    *(u_int *)((char *)ani + 0xFC) = *mim;
    *(void **)((char *)ani + 0xE4) = motAlign128(GetPakTaleAddr(mim));
    dat  = (MIME_DAT *)motAlign128((u_int *)(*(char **)((char *)ani + 0xE4) + 1000));
    work = motAlign128((u_int *)((char *)dat + 1000));

    ret = mimInitMimeCtrl(*(MIME_CTRL **)((char *)ani + 0xE4), dat, NULL,
                          *(u_int **)((char *)ani + 0xC8), work,
                          (u_int *)((char *)ani + 0xFC));

    for (i = 0; i < *(u_int *)((char *)ani + 0xFC); i++) {
        ((char *)*(void **)((char *)ani + 0xE4))[i * 0x14 + 0x10] = 2;
    }
    return ret;
}
// NOTE: the bytes really say "bne s0(mim), zero -> return 0". The rest of the body then
// reads through mim (which must be NULL there), and the compiler passes 0 to GetPakTaleAddr.
// So either the source has this bug, or the condition is written another way.
// The third parameter is never read.

// 0x1022F8  size 0x17C
// Registers a moving part (or refreshes it if it is already registered). Returns the slot id or -1.
int MapAnimRegistEx(int no, u_int *mdl, u_int *mim, float (*mtx)[3][3],
                    float *pos, float *rot, int flg, int arg8)
{
    MAP_ANIM_CTL *p;
    ANI_CTRL *ani;

    p = MapAnimGetCtlPtr(mdl, mtx);
    if (p == NULL) {
        if (flg & 0xC00) {
            p = MapAnimGetFreeCtlEx(flg);
        } else {
            p = MapAnimGetFreeCtl();
        }
        if (p == NULL) return -1;
    }

    ani = p->ani;
    memset(ani, 0, 0x80);
    *(u_int **)((char *)ani + 0xCC) = mdl;
    p->mtx = mtx;
    p->mim = mim;
    *(u_long128 *)p->pos = *(u_long128 *)pos;          // lq/sq: 16-byte copy

    _SetVector(p->rot, rot[0], -rot[1], -rot[2], 1.0f);
    RotLimitChk(&p->rot[0]);
    RotLimitChk(&p->rot[1]);
    RotLimitChk(&p->rot[2]);

    p->flg |= flg;

    if (mim != NULL) {
        motInitMotCtrlEx((MOT_CTRL *)((char *)ani + 0x6C), mim, NULL, no);
        *(u_int *)((char *)ani + 0xF8) = *mim;
    }

    MapAnimOne(p->id, (float (*)[3])p->mtx, arg8);
    return p->id;
}
// Asm: 8 arguments, so flg is in t2 and arg8 in t3 (stored to the stack before the first call).
// The two "return -1" paths are separate branches in the asm.

// 0x102478  size 0x1C (+nop)  (tail call)
int MapAnimRegist(int no, u_int *mdl, u_int *mim, float (*mtx)[3][3], float *pos, float *rot)
{
    return MapAnimRegistEx(no, mdl, mim, mtx, pos, rot, 0, 3);
}
```

## Functions called (names from symbol_addrs.txt)
| Address | Name |
|---|---|
| 0x1E1E18 | motFreeANI_CTRL__FP8ANI_CTRL |
| 0x1E1E48 | motGetANI_CTRL__Fv |
| 0x1EFDA0 | GetPakTaleAddr__FPv |
| 0x1E5430 | motAlign128__FPUi |
| 0x1DA748 | mimInitMimeCtrl__FP9MIME_CTRLP8MIME_DATPUiN32 |
| 0x1E2720 | motInitMotCtrlEx__FP8MOT_CTRLPUiT1i |
| 0x254100 | memset |
| 0x221938 | _SetVector__FPfffff |
| 0x220EF8 | RotLimitChk__FPf |
| 0x102680 | MapAnimOne__FiPA3_fi (part 2) |

## Open questions for matching
- MapAnimRegstMim's odd "return if mim is not NULL" check (see note).
- Real layout of MAP_ANIM_CTL bytes 0x14–0x1F, 0x40–0x6F and 0x7C.
- ANI_CTRL offsets used here: 0x6C (MOT_CTRL), 0xC8, 0xCC (model), 0xE4, 0xF8, 0xFC.
- The 3 slot arrays have no names in symbol_addrs.txt (searched "= 0x3456A0;": no match).
