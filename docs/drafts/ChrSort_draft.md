# Draft C for `game/ChrSort` (0x1003F8–0x100948)

**Status: UNVERIFIED DRAFT.** This was decoded by hand from the raw bytes of SLUS_207.66.
It has NOT been compiled, and it is NOT known to match byte for byte. The repo can't compile C yet (see `CBuff_draft.md`, "To make this real").

## What this file does (plain words)

It keeps lists of the characters the map renderer should draw: up to 32 enemies, up to 32 flying things, the player (Mio) and the sister (Mayu).
Each one is registered with the "MapPut" system together with a callback (a function MapPut calls when it's time to draw that character).

## Names used

Global data (gp = 0x3476F0):

| address | name | notes |
|---|---|---|
| 0x34095C | `ChrSortFlg` | from symbol_addrs |
| 0x344008 | `D_00344008` (unnamed) | `void *[2]`: [0] sister handle, [1] player handle |
| 0x344748 | `D_00344748` (unnamed) | `CHR_SORT_WRK[32]` enemies |
| 0x3448C8 | `D_003448C8` (unnamed) | `CHR_SORT_WRK[32]` fliers (0x344748 + 32*12) |

Called functions (all names from symbol_addrs.txt):
`MapPutGetNowBuffID__Fv` 0x10CDE8, `MapPutSetFunc__FiPUii` 0x10C8D0, `MapPutGetFlgPtr__FPv` 0x10C550,
`MapPutSetMatrix__FPvPA3_f` 0x10C4D0, `MapPutSetMatrixPtr__FPvPA3_A3_f` 0x10C500, `MpaPutDeleteOneObj__FPv` 0x10C978 (the "Mpa" typo is in the original),
`EnemyDrawOne__FP7ENE_WRK` 0x157FF0, `EnemyGetMatrix__FP7ENE_WRK` 0x157FB0, `FlyDrawOne__FP7FLY_WRK` 0x158388, `FlyGetMatrix__FP7FLY_WRK` 0x157FD0,
`plyr_mdlGetANI_CTRL__Fv` 0x201018, `sis_mdlGetANI_CTRL__Fv` 0x213A80, `DrawGirl__Fv` 0x200D00, `DrawSister__Fv` 0x2135A8.

## Draft code

```cpp
// 12-byte entry (layout seen from the offsets used: 0, 4, 8). Field names are guesses.
typedef struct {
    int   id;      // 0x0  3000+i for enemies, 4000+i for fliers
    void *handle;  // 0x4  MapPut object, 0 = free slot
    void *wrk;     // 0x8  ENE_WRK* or FLY_WRK*
} CHR_SORT_WRK;

extern int ChrSortFlg;                     // 0x34095C
static void        *D_00344008[2];         // 0x344008  [0]=sister, [1]=player
static CHR_SORT_WRK D_00344748[32];        // 0x344748  enemies
static CHR_SORT_WRK D_003448C8[32];        // 0x3448C8  fliers

// ENE_WRK field at +0x3C4 is compared with 4 (meaning unknown, maybe a state).

// 0x1003F8
void ChrSortSetFlg(int flg)
{
    ChrSortFlg |= flg;
}

// 0x100408
void ChrSortDelFlg(int flg)
{
    ChrSortFlg &= ~flg;
}

// 0x100420. Called by MapPut when an enemy is drawn.
void ChrSortEnemCallback(void)
{
    CHR_SORT_WRK *p = &D_00344748[MapPutGetNowBuffID() - 3000];

    if (p->handle != NULL) {
        ENE_WRK *ew = (ENE_WRK *)p->wrk;
        if (*(int *)((char *)ew + 0x3C4) == 4 && !(ChrSortFlg & 1)) {
            EnemyDrawOne(ew);
            MapPutSetMatrix(p->handle, EnemyGetMatrix(ew));
        }
    }
}

// 0x1004A8
void ChrSortFlyCallback(void)
{
    CHR_SORT_WRK *p = &D_003448C8[MapPutGetNowBuffID() - 4000];

    if (p->handle != NULL) {
        FlyDrawOne((FLY_WRK *)p->wrk);
        MapPutSetMatrix(p->handle, FlyGetMatrix((FLY_WRK *)p->wrk));
    }
}

// 0x100510. Finds a free enemy slot.
CHR_SORT_WRK *ChrSortGetEnemWork(void)
{
    int i;
    CHR_SORT_WRK *p = D_00344748;

    for (i = 0; i < 32; i++, p++) {
        if (p->handle == NULL) {
            p->id = i + 3000;
            return p;
        }
    }
    return NULL;
}

// 0x100558. Same as above for fliers (4000+i).
CHR_SORT_WRK *ChrSortGetFlyWork(void)
{
    int i;
    CHR_SORT_WRK *p = D_003448C8;

    for (i = 0; i < 32; i++, p++) {
        if (p->handle == NULL) {
            p->id = i + 4000;
            return p;
        }
    }
    return NULL;
}

// 0x1005A0. Returns the slot id, or -1 if the list is full.
int ChrSortRegistEnem(ENE_WRK *ew)
{
    CHR_SORT_WRK *p = ChrSortGetEnemWork();

    if (p == NULL) {
        return -1;
    }
    p->handle = MapPutSetFunc(p->id, (u_int *)ChrSortEnemCallback, 0);
    p->wrk = ew;
    *(u_int *)MapPutGetFlgPtr(p->handle) &= ~0x10;
    MapPutSetMatrix(p->handle, EnemyGetMatrix(ew));
    return p->id;
}

// 0x100628
int ChrSortRegistFly(FLY_WRK *fw)
{
    CHR_SORT_WRK *p = ChrSortGetFlyWork();

    if (p == NULL) {
        return -1;
    }
    p->handle = MapPutSetFunc(p->id, (u_int *)ChrSortFlyCallback, 0);
    p->wrk = fw;
    *(u_int *)MapPutGetFlgPtr(p->handle) &= ~0x10;
    MapPutSetMatrix(p->handle, FlyGetMatrix(fw));
    return p->id;
}

// 0x1006B0. Returns 0 if found and removed, -1 if not found.
int ChrSortDeleteEnem(ENE_WRK *ew)
{
    int i;
    CHR_SORT_WRK *p = D_00344748;

    for (i = 0; i < 32; i++, p++) {
        if (p->handle != NULL && p->wrk == ew) {
            MpaPutDeleteOneObj(p->handle);
            p->handle = NULL;
            return 0;
        }
    }
    return -1;
}

// 0x100720
int ChrSortDeleteFly(FLY_WRK *fw)
{
    int i;
    CHR_SORT_WRK *p = D_003448C8;

    for (i = 0; i < 32; i++, p++) {
        if (p->handle != NULL && p->wrk == fw) {
            MpaPutDeleteOneObj(p->handle);
            p->handle = NULL;
            return 0;
        }
    }
    return -1;
}

// 0x100790. Reads the pointer at +0x8 (return type not known from the name).
void *ChrSortGetSgdMatrix(HeaderSection *hs)
{
    return *(void **)((char *)hs + 0x8);
}

// 0x100798. ANI_CTRL +0xCC holds a HeaderSection*.
void *ChrSortGetPlayrMatrix(void)
{
    return ChrSortGetSgdMatrix(*(HeaderSection **)((char *)plyr_mdlGetANI_CTRL() + 0xCC));
}

// 0x1007B8
void *ChrSortGetSisMatrix(void)
{
    return ChrSortGetSgdMatrix(*(HeaderSection **)((char *)sis_mdlGetANI_CTRL() + 0xCC));
}

// 0x1007D8
int ChrSortRegistSis(void)
{
    D_00344008[0] = MapPutSetFunc(2000, (u_int *)DrawSister, 0);
    MapPutSetMatrixPtr(D_00344008[0], ChrSortGetSisMatrix());
    return 0;
}

// 0x100828
int ChrSortRegistPlayr(void)
{
    D_00344008[1] = MapPutSetFunc(2001, (u_int *)DrawGirl, 0);
    MapPutSetMatrixPtr(D_00344008[1], ChrSortGetPlayrMatrix());
    return 0;
}

// 0x100878. no: 0 = sister, 1 = player. Returns 1 if something was deleted.
int ChrSortDelete(int no)
{
    int ret = 0;

    if ((u_int)no < 2) {               // compiled as sltiu, so an unsigned check
        if (D_00344008[no] != NULL) {
            MpaPutDeleteOneObj(D_00344008[no]);
            ret = 1;
            D_00344008[no] = NULL;
        }
    }
    return ret;
}

// 0x1008D0
void ChrSortInit(void)
{
    int i;

    D_00344008[0] = NULL;
    D_00344008[1] = NULL;
    for (i = 0; i < 32; i++) {
        D_00344748[i].handle = NULL;
    }
    for (i = 0; i < 32; i++) {
        D_003448C8[i].handle = NULL;
    }
    ChrSortFlg = 0;
}
```

## Notes for whoever makes it match

- **ChrSortInit**: both loops count down from 31 and have 3 `nop`s inside. That is the PS2 assembler's "short loop" fix, not something written in C. The countdown is a normal compiler trick, so a plain `for (i = 0; i < 32; i++)` should give it.
- **ChrSortRegistEnem/Fly**: the original stores `wrk` (offset 8) *before* `handle` (offset 4). That may just be the compiler's ordering. If it doesn't match, swap the two lines.
- **ChrSortEnemCallback**: the order of the two checks (`+0x3C4 == 4` first, then `ChrSortFlg & 1`) is taken from the code.
- **MapPutSetFunc** is declared `(int, u_int *, int)` by its mangled name, so the callback is passed through a cast. Its return value is the handle (`void *`).
- The return types of `ChrSortGetSgdMatrix`/`GetPlayrMatrix`/`GetSisMatrix` are guesses. They feed `MapPutSetMatrixPtr(void *, float (*)[4][4])`.

## Hand-decoded instructions (key ones)

```
ChrSortSetFlg   0x1003F8: lw v0,ChrSortFlg ; or v0,v0,a0 ; jr ra ; sw v0,ChrSortFlg
ChrSortDelFlg   0x100408: lw v0,ChrSortFlg ; nor a0,zero,a0 ; and v0,v0,a0 ; jr ra ; sw v0,ChrSortFlg
EnemCallback    0x100420: jal MapPutGetNowBuffID ; addiu v0,-3000 ; v1=v0*12 ; s0=0x344748+v1
                          lw v0,4(s0) ; beq v0,zero,end ; li a1,4 ; lw a0,8(s0) ; lw v0,0x3C4(a0)
                          bnel v0,a1,end ; lw v0,ChrSortFlg ; andi v0,1 ; bnel v0,zero,end
                          jal EnemyDrawOne ; jal EnemyGetMatrix (a0=8(s0)) ; lw a0,4(s0)
                          jal MapPutSetMatrix (a1=v0)
FlyCallback     0x1004A8: same pattern, -4000, base 0x3448C8, FlyDrawOne / FlyGetMatrix
GetEnemWork     0x100510: a0=0x344748 ; v1=0 ; loop: lw v0,4(a0) ; bnel v0,zero,next ; (v1++)
                          v1+=3000 ; v0=a0 ; jr ra ; sw v1,0(a0)
                          next: slti v0,v1,32 ; bne loop ; a0+=12 ; return 0
RegistEnem      0x1005A0: jal GetEnemWork ; s0=v0 ; v0=-1 ; a1=0x100420 ; a2=0 ; beq s0,zero,ret
                          jal MapPutSetFunc (a0=0(s0)) ; sw s1,8(s0) ; sw v0,4(s0)
                          jal MapPutGetFlgPtr ; *v0 &= ~0x10 (-17) ; jal EnemyGetMatrix(s1)
                          lw a0,4(s0) ; jal MapPutSetMatrix ; lw v0,0(s0)
DeleteEnem      0x1006B0: s0=0x344748+4 ; v1=0 ; loop: lw a0,0(s0) ; beql a0,zero,next
                          lw v0,4(s0) ; bnel v0,a1,next ; jal MpaPutDeleteOneObj ; sw zero,0(s0)
                          b ret(v0=0) ; next: slti 32 ; s0+=12 ; v0=-1
GetSgdMatrix    0x100790: jr ra ; lw v0,8(a0)
GetPlayrMatrix  0x100798: jal plyr_mdlGetANI_CTRL ; lw a0,0xCC(v0) ; j ChrSortGetSgdMatrix
RegistSis       0x1007D8: a0=2000 ; a1=0x2135A8 ; a2=0 ; jal MapPutSetFunc ; s0=gp-0x36E8 (0x344008)
                          jal ChrSortGetSisMatrix ; sw v0,0(s0) ; lw a0,0(s0) ; jal MapPutSetMatrixPtr ; v0=0
RegistPlayr     0x100828: a0=2001 ; a1=0x200D00 ; s0=gp-0x36E4 (0x34400C) ; same as above
Delete          0x100878: v0=a0<<2 ; a0=(a0 <u 2) ; v1=0 ; s0=0x344008+v0 ; beq a0,zero,ret(v0=0)
                          lw v0,0(s0) ; beq v0,zero,ret(v0=v1) ; jal MpaPutDeleteOneObj ; v1=1 ; sw zero,0(s0)
Init            0x1008D0: sw zero,0x344008 ; sw zero,0x34400C ; loop i=31..0: sw zero,(0x344748+4+i*12)
                          same for 0x3448C8 ; jr ra ; sw zero,ChrSortFlg
```
