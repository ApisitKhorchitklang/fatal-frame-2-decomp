# Draft C for `game/FurnCtl` part 2 (0x100CA8–0x100FAC)

**Status: UNVERIFIED DRAFT.** This was decoded by hand from the raw bytes of SLUS_207.66.
It has NOT been compiled, and it is NOT known to match byte for byte.

This covers 11 more FurnCtl functions, from `FurnCtlGetNext` to `FurnCtlGetSize`. Part 1 is in `FileSt_FurnCtl_part1_draft.md`.
Still to do: `FurnCtlGetMotAddrEx` (0x100FB0) up to `FurnWorkTrem` (0x101438), 13 functions.

## What these functions do (plain words)

- **Find** functions walk the furniture list and return the entries that belong to one map buffer, one at a time.
- **Get…** functions look up an entry by buffer and by the first 4 letters of its name, then return one of its fields.
- **GetModelAddr**: if the entry's attr is 1, it **copies the 3D model** into free map memory, fixes up the copy's internal pointers (`sgdRemap`) and returns the copy. Otherwise it returns the original model.

## Updated struct (from parts 1 and 2)

```cpp
typedef struct {
    int    buf;        // 0x00  owner buffer id, -1 = free
    short  attr;       // 0x04  read by FurnCtlGetAttr; 1 = "make a private copy of the model"
    u_short flg;       // 0x06  bit 1 = anim (Manim), bit 2 = draw
    u_int  size;       // 0x08  model size in bytes (used by memcpy)
    char   name[0x24]; // 0x0C
    char  *addr;       // 0x30  set by FurnCtlRegist
    void  *model;      // 0x34  model address (set elsewhere; cleared on alloc)
    int    x38;        // 0x38
} FURN_CTL;            // 0x3C bytes, 48 of them at 0x344A48 (D_00344A48)
```

(Part 1 called these `type`, `x6`, `x8` and `x34`. These names are better guesses now.)

New calls (names from symbol_addrs.txt): `MapLoadGetFreeMemAddr__Fi` 0x107FE0, `MapLoadSetFreeMemAddr__FiPc` 0x108000,
`sgdRemap__FP13SGDFILEHEADER` 0x1912F8, `memcpy` 0x253F4C, `strncmp` 0x255760.

## Draft code

```cpp
// 0x100CA8. Next entry owned by FurnCtlFindBuffID (set up with FurnCtlFindInit).
FURN_CTL *FurnCtlGetNext(void)
{
    int i = FurnCtlFindListID;
    FURN_CTL *p;

    if (i < 0) {
        return NULL;
    }
    for (p = &D_00344A48[i]; i < 48; i++, p++) {
        if (p->buf == FurnCtlFindBuffID) {
            FurnCtlFindListID = i + 1;
            return p;
        }
    }
    FurnCtlFindListID = -1;
    return NULL;
}

// 0x100D38
char *FurnCtlGetNextName(void)
{
    FURN_CTL *p = FurnCtlGetNext();

    return (p != NULL) ? p->name : NULL;      // compiled as movz
}

// 0x100D60
void *FurnCtlGetNextModelAddr(void)
{
    FURN_CTL *p = FurnCtlGetNext();

    if (p == NULL) {
        return NULL;
    }
    return p->model;
}

// 0x100D90. Matches only the first 4 letters of the name.
FURN_CTL *FurnCtlGetHeadPtr(int buf, char *name)
{
    int i;
    FURN_CTL *p = D_00344A48;

    for (i = 0; i < 48; i++, p++) {
        if (p->buf == buf && strncmp(p->name, name, 4) == 0) {
            return p;
        }
    }
    return NULL;
}

// 0x100E20
u_short *FurnCtlGetFlgPtr(int buf, char *name)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);

    return (p != NULL) ? &p->flg : NULL;      // compiled as movz
}

// 0x100E48. Clears bits in every entry owned by `buf`.
void FurnCtlDeleteFlg(int buf, int flg)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (D_00344A48[i].buf == buf) {
            D_00344A48[i].flg &= ~flg;
        }
    }
}

// 0x100E88
void FurnCtlDeleteDrawFlgAll(int buf)
{
    FurnCtlDeleteFlg(buf, 2);
}

// 0x100EA8
void FurnCtlDeleteManimFlgAll(int buf)
{
    FurnCtlDeleteFlg(buf, 1);
}

// 0x100EC8. Returns -1 if not found.
short FurnCtlGetAttr(int buf, char *name)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);

    if (p == NULL) {
        return -1;
    }
    return p->attr;
}

// 0x100EF8
void *FurnCtlGetModelAddr(int buf, char *name)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);
    char *copy;

    if (p == NULL) {
        return NULL;
    }
    if (p->attr != 1) {
        return p->model;
    }
    copy = MapLoadGetFreeMemAddr(buf);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, p->model, p->size);
    MapLoadSetFreeMemAddr(buf, copy + p->size);
    sgdRemap((SGDFILEHEADER *)copy);
    return copy;
}

// 0x100F80. Returns 0 if not found.
u_int FurnCtlGetSize(int buf, char *name)
{
    FURN_CTL *p = FurnCtlGetHeadPtr(buf, name);

    if (p == NULL) {
        return 0;
    }
    return p->size;
}
```

## Notes for whoever makes it match

- **FurnCtlGetNext**: the loop has 2 `nop`s inside, the PS2 assembler's short-loop fix. If `FurnCtlFindListID < 0` it returns NULL *without* changing it. When nothing is found it sets it to -1.
- **FurnCtlGetAttr**: loads `attr` with `lhu`, then sign-extends (`sll 16 / sra 16`). That points to a `short` return type and maybe a `u_short` field. **FurnCtlGetModelAddr** reads the same field with `lh` (signed). Try both.
- **FurnCtlGetNextName / GetFlgPtr** use `movz` (a ?: choice). **GetNextModelAddr / GetSize** use a branch. So the first two are probably written with `?:` and the last two with `if`.
- **FurnCtlDeleteFlg**: the loop counts down from 47 to 0 with one `nop`. It loads with `lhu` and stores with `sh`.

## Hand-decoded instructions (key ones)

```
GetNext        0x100CA8: lw v0,FindListID ; bgez v0,L ; v1=v0 ; ret 0
                         found(0x100CC0): v1++ ; v0=a1 ; jr ; sw v1,FindListID
                         L: slti v0,v1,48 ; beql v0,zero,end(v1=-1) ; a0=a1=0x344A48+v1*60 ; a2=FindBuffID
                         loop: lw v0,0(a0) ; beq v0,a2,found ; a0+=60 ; v1++ ; slti ; 2x nop ; bne loop ; a1+=60
                         v1=-1 ; end: v0=0 ; jr ; sw v1,FindListID
GetNextName    0x100D38: jal GetNext ; v1=v0+12 ; movz v1,zero,v0 ; v0=v1
GetNextModel   0x100D60: jal GetNext ; beq v0,zero ; v1=0 ; lw v1,0x34(v0) ; v0=v1
GetHeadPtr     0x100D90: s0=0x344A48 s1=0 s2=a1 s3=a0 ; loop: lw v0,0(s0) ; bnel v0,s3,next(s1++)
                         jal strncmp(s0+12,s2,4) ; bne v0,zero,next ; s1++ ; b ret(v0=s0)
                         next: slti s1,48 ; bne loop ; s0+=60 ; v0=0
GetFlgPtr      0x100E20: jal GetHeadPtr ; v1=v0+6 ; movz v1,zero,v0
DeleteFlg      0x100E48: a1=~a1 ; v1=0x344A48 ; a2=47 ; loop: lw v0,0(v1) ; bne v0,a0,skip ; a2--
                         lhu v0,6(v1) ; and v0,a1 ; sh v0,6(v1) ; skip: nop ; bgez a2,loop ; v1+=60
DeleteDrawAll  0x100E88: j(al) DeleteFlg(a0, 2)          DeleteManimAll 0x100EA8: DeleteFlg(a0, 1)
GetAttr        0x100EC8: jal GetHeadPtr ; beq v0,zero ; v1=-1 ; lhu v1,4(v0) ; sll 16 ; sra 16
GetModelAddr   0x100EF8: jal GetHeadPtr ; s2=a0 ; s0=v0 ; beq s0,zero,ret ; v1=1 ; lh v0,4(s0)
                         bnel v0,v1,ret (lw v0,0x34(s0)) ; jal MapLoadGetFreeMemAddr(s2) ; s1=v0
                         beq s1,zero,ret ; a0=s1 ; lw a2,8(s0) ; jal memcpy (a1=lw 0x34(s0))
                         lw a1,8(s0) ; a0=s2 ; jal MapLoadSetFreeMemAddr (a1=s1+a1)
                         jal sgdRemap(s1) ; v0=s1
GetSize        0x100F80: jal GetHeadPtr ; beq v0,zero ; v1=0 ; lw v1,8(v0) ; v0=v1
```
