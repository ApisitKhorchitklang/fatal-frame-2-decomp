# Draft C for `game/FurnCtl` part 3 (0x100FB0–0x10143C)

**Status: UNVERIFIED DRAFT.** This was decoded by hand from the raw bytes of SLUS_207.66.
It has NOT been compiled, and it is NOT known to match byte for byte.

This covers the last 13 FurnCtl functions, from `FurnCtlGetMotAddrEx` to `FurnWorkTrem`. **With parts 1 and 2, all 36 FurnCtl functions now have a draft.**

## What these functions do (plain words)

- **Motion lookups**: furniture files can be a "PK2" package (several files in one). File 0 is the 3D model and file 1 is the motion (animation).
- **FurnCtlCheckFileType** looks at the first bytes of a file to tell what kind it is: `"pzb"`, `"phf"`, a plain `.sgd` model (value 0x1050), or a PK2 package.
- **FurnCtlModelInit** goes through every item of one map buffer and sets up its model and motion pointers from the loaded file.
- **FurnWork…** is a small helper: up to 32 memory blocks, each tagged with an id, so they can be freed by id later.

## Data used

| address | name | notes |
|---|---|---|
| 0x344A48 | `D_00344A48` | `FURN_CTL[48]` (see part 2) |
| 0x345588 | `D_00345588` (unnamed) | 8-byte entries indexed by buffer; +0 = "top work addr" |
| 0x345598 | `D_00345598` (unnamed) | `FURN_WORK[32]` = { int id; void *mem; } |

New calls (names from symbol_addrs.txt): `Pk2GetNum__FPUi` 0x1EFDF0, `Pk2GetAddr__FPUii` 0x1EFE08, `sgdRemap` 0x1912F8,
`GetSystemHeapWrkP` 0x21B170, `SAFE_MALLOC` 0x198788, `heapCtrlFree` 0x1986B0.

FURN_CTL field +0x38 is now known to be the **motion** pointer:

```cpp
typedef struct {
    int     buf;        // 0x00
    short   attr;       // 0x04  1 = keep model un-remapped (FurnCtlGetModelAddr copies + remaps it)
    u_short flg;        // 0x06
    u_int   size;       // 0x08
    char    name[0x24]; // 0x0C
    char   *addr;       // 0x30  loaded file
    void   *model;      // 0x34
    void   *mot;        // 0x38
} FURN_CTL;

typedef struct {
    int   id;           // -1 after free
    void *mem;          // NULL = free slot
} FURN_WORK;

static struct { char *top; int pad; } D_00345588[2];   // size guessed from 0x345598 - 0x345588
static FURN_WORK D_00345598[32];
```

## Draft code

```cpp
// 0x100FB0. Gets file `no` out of the item's PK2 package. no must be 1..count-1.
void *FurnCtlGetMotAddrEx(int buf, char *name, int no)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);

    if (p == NULL) {
        return NULL;
    }
    if (no <= 0) {
        return NULL;
    }
    if (no >= Pk2GetNum((u_int *)p->addr)) {
        return NULL;
    }
    return Pk2GetAddr((u_int *)p->addr, no);      // tail call
}

// 0x101028
void *FurnCtlGetMotAddr(int buf, char *name)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);

    if (p == NULL) {
        return NULL;
    }
    return p->mot;
}

// 0x101058. Returns 0 and fills both pointers, or -1 if not found.
int FurnCtlGetAddr(int buf, char *name, char **model, char **mot)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);

    if (p == NULL) {
        return -1;
    }
    *model = (char *)p->model;
    *mot   = (char *)p->mot;
    return 0;
}

// 0x1010A8 (the "Curn" typo is in the original name)
void CurnCtlSetTopWorkAddr(int buf, char *addr)
{
    D_00345588[buf].top = addr;
}

// 0x1010C0
//  -1 = no data / unknown, 0 = "pzb", 1 = "phf", 2 = plain model (0x1050), 4 = PK2 package
int FurnCtlCheckFileType(int *data)
{
    if (data == NULL) {
        return -1;
    }
    if (data[0] == 0x00627A70) {          // "pzb\0"
        return 0;
    }
    if (data[0] == 0x00666870) {          // "phf\0"
        return 1;
    }
    if (data[0] == 0x1050) {
        return 2;
    }
    if (data[1] != 0 || data[2] != 0 || data[3] != 0) {   // compiled as or/or + movn
        return -1;
    }
    return 4;
}

// 0x101120. Sets model/motion pointers for every item of buffer `buf`.
void FurnCtlModelInit(int buf)
{
    int i;
    FURN_CTL *p = D_00344A48;

    for (i = 0; i < 48; i++, p++) {
        if (p->buf != buf) {
            continue;
        }
        switch (FurnCtlCheckFileType((int *)p->addr)) {
        case 2:
            p->model = p->addr;
            sgdRemap((SGDFILEHEADER *)p->addr);
            break;
        case 3:
        case 4:
            p->model = Pk2GetAddr((u_int *)p->addr, 0);
            if (p->model == NULL) {
                break;
            }
            if (p->attr != 1) {
                sgdRemap((SGDFILEHEADER *)p->model);
            }
            if (Pk2GetNum((u_int *)p->addr) >= 2) {
                p->mot = Pk2GetAddr((u_int *)p->addr, 1);
            }
            break;
        }
    }
}

// 0x101228
void FurnCtlInit(void)
{
    FurnCtlClearAll();
}

// 0x101248
void FurnCtlTerm(void)
{
}

// 0x101250
FURN_WORK *FurnWorkGetFreeHead(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_00345598[i].mem == NULL) {
            return &D_00345598[i];
        }
    }
    return NULL;
}

// 0x101298. Gets `size` bytes from the system heap, tagged with `id`.
void *FurnWorkAlloc(int id, int size)
{
    FURN_WORK *w = FurnWorkGetFreeHead();

    if (w == NULL) {
        return NULL;
    }
    w->id  = id;
    w->mem = SAFE_MALLOC(GetSystemHeapWrkP(), 0, size);
    return w->mem;
}

// 0x1012F8. Frees every block tagged with `id`.
void FurnWorkFree(int id)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_00345598[i].mem != NULL && D_00345598[i].id == id) {
            heapCtrlFree(GetSystemHeapWrkP(), D_00345598[i].mem);
            D_00345598[i].mem = NULL;
            D_00345598[i].id  = -1;
        }
    }
}

// 0x1013A8
void FurnWorkFreeAll(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_00345598[i].mem != NULL) {
            heapCtrlFree(GetSystemHeapWrkP(), D_00345598[i].mem);
            D_00345598[i].mem = NULL;
            D_00345598[i].id  = -1;
        }
    }
}

// 0x101418
void FurnWorkInit(void)
{
    FurnWorkFreeAll();
}

// 0x101438 (the "Trem" typo is in the original name)
void FurnWorkTrem(void)
{
}
```

## Notes for whoever makes it match

- **FurnCtlModelInit**: the code checks `type == 2` first, then `type < 2` (skip), then `type >= 5` (skip). The rest (3 and 4) share one path, which is why I wrote `case 3: case 4:`. CheckFileType never returns 3. A `switch` or an `if` chain could both give this. For type 2, `p->model = p->addr` is stored in the delay slot of the `sgdRemap` call.
- **FurnCtlModelInit / FurnWorkFreeAll**: the loops count down (47→0, 31→0) while the pointer goes up. That's normal compiler output for `for (i = 0; i < N; i++)`.
- **FurnWorkFree**: the loop is "rotated" (the `i*8` is computed in the branch delay slot), also normal compiler output.
- **FurnWorkGetFreeHead**: the code has a `nop` + `bnel` pair, so the loop test may be written in a slightly different order.
- **FurnCtlGetMotAddrEx**: ends with a tail call `j Pk2GetAddr`.
- `D_00345588`: only `+0` of each 8-byte entry is used here. Its size (2 entries) is a guess from where the next table starts.

## Hand-decoded instructions (key ones)

```
GetMotAddrEx   0x100FB0: s0=a2 ; jal GetHeadPtr ; s1=v0 ; beql s1,zero,ret ; blezl s0,ret(v0=0)
                         jal Pk2GetNum(lw 0x30(s1)) ; slt v0,s0,v0 ; bne v0,zero,L ; a1=s0 ; b ret(v0=0)
                         L: lw a0,0x30(s1) ; j Pk2GetAddr
GetMotAddr     0x101028: jal GetHeadPtr ; beq v0,zero ; v1=0 ; lw v1,0x38(v0)
GetAddr        0x101058: s0=a2 s1=a3 ; jal GetHeadPtr ; beq v1,zero,ret(-1) ; lw a0,0x34 ; v0=0 ; sw a0,0(s0)
                         lw v1,0x38 ; sw v1,0(s1)
SetTopWorkAddr 0x1010A8: sll a0,3 ; lui at,0x34 ; addu at,a0 ; jr ra ; sw a1,0x5588(at)
CheckFileType  0x1010C0: beq a0,zero,ret(-1) ; lw a1,0(a0) ; ==0x627A70 ->0 ; ==0x666870 ->1 ; ==0x1050 ->2
                         lw 4,8,12 ; or ; or ; v0=4 ; movn v0,-1,v1
ModelInit      0x101120: s0=0x344A48 s1=47 s2=a0 s3=1 s4=2
                         loop: lw v0,0(s0) ; bnel v0,s2,next(s1--) ; jal CheckFileType(lw 0x30(s0)) ; v1=v0
                               beq v1,2,T2 ; slti v0,v1,2 ; bnel v0,zero,next ; slti v0,v1,5 ; beql v0,zero,next
                               b PK ; (a0=lw 0x30)
                         T2: lw v0,0x30 ; jal sgdRemap(v0) ; sw v0,0x34(s0) ; b next
                         PK: jal Pk2GetAddr(a0,0) ; a0=v0 ; beq a0,zero,dec ; sw a0,0x34(s0)
                             lh v0,4(s0) ; beq v0,1,skip ; jal sgdRemap ; skip: jal Pk2GetNum(lw 0x30)
                             slti v0,2 ; bnel v0,zero,next ; jal Pk2GetAddr(lw 0x30, 1) ; sw v0,0x38(s0)
                         dec: s1-- ; next: bgez s1,loop ; s0+=0x3C
FurnCtlInit    0x101228: jal FurnCtlClearAll                FurnCtlTerm 0x101248: jr ra
WorkGetFreeHead0x101250: a3=0x345598 t0=a3+4 ; loop: v0=i*8 ; i++ ; lw a0,(t0+v0) ; beq a0,zero,ret(v0=a3+v0)
                         slti a1,i,32 ; nop ; bnel a1,zero,loop ; ret 0
WorkAlloc      0x101298: s1=a0 s2=a1 ; jal GetFreeHead ; s0=v0 ; beql s0,zero,ret ; jal GetSystemHeapWrkP
                         sw s1,0(s0) ; jal SAFE_MALLOC(v0,0,s2) ; sw v0,4(s0)
WorkFree       0x1012F8: loop: s0=&w[i].mem s1=&w[i].id ; lw v0,0(s0) ; beq v0,zero,next ; lw v0,0(s1)
                         bnel v0,s4,next ; jal GetSystemHeapWrkP ; jal heapCtrlFree(v0, lw 0(s0))
                         sw zero,0(s0) ; sw -1,0(s1) ; next: slti s2,32 ; bne loop
WorkFreeAll    0x1013A8: s0=0x34559C s1=31 ; loop: lw v0,0(s0) ; beq v0,zero,next ; (s1--) ; free ; sw zero,0(s0)
                         sw -1,-4(s0) ; next: bgez s1,loop ; s0+=8
WorkInit       0x101418: jal FurnWorkFreeAll                FurnWorkTrem 0x101438: jr ra
```
