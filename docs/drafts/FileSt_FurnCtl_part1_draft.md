# Draft C for `game/FileSt` and `game/FurnCtl` part 1 (0x100948–0x100CA8)

**Status: UNVERIFIED DRAFT.** This was decoded by hand from the raw bytes of SLUS_207.66.
It has NOT been compiled, and it is NOT known to match byte for byte.

FurnCtl has 36 functions. This file covers the first 12 (up to `FurnCtlFindInit`). The rest are still to do, starting at `FurnCtlGetNext` (0x100CA8).

## What these files do (plain words)

- **FileSt**: says whether a file number is inside one special range.
- **FurnCtl**: keeps a table of up to 48 pieces of "furniture" (map objects). Each entry has a name like `f123...` or `d123...`, a model address and some flags. These first functions read the ID number out of a name, fix up file names, and add or clear table entries.

## Data used

| address | name | notes |
|---|---|---|
| 0x26B400 | unnamed (`force_to_data` marker in symbol_addrs) | `int[2] = {442, 773}`; next 2 words are {2974, 3267} |
| 0x340988 | string `"eff_"` | |
| 0x340990 | string `"_p"` | |
| 0x340998 | string `"_ev"` | |
| 0x3409A0 | string `".sgd"` | |
| 0x33EE78 | newlib `_ctype_` (code reads `_ctype_+1`) | this is what `isdigit()` turns into |
| 0x344A48 | unnamed | `FURN_CTL[48]`, each 0x3C bytes |
| 0x3409A8 | `FurnCtlFindBuffID` | from symbol_addrs |
| 0x3409AC | `FurnCtlFindListID` | from symbol_addrs |

```cpp
// Layout seen from the offsets used. Names are guesses.
typedef struct {
    int   buf;        // 0x00  owner buffer id, -1 = free
    short type;       // 0x04  (FurnCtlRegist arg 4)
    short x6;         // 0x06  cleared on alloc
    u_int x8;         // 0x08  (FurnCtlRegist arg 5)
    char  name[0x24]; // 0x0C
    char *addr;       // 0x30  (FurnCtlRegist arg 3)
    int   x34;        // 0x34  cleared on alloc
    int   x38;        // 0x38  cleared on alloc
} FURN_CTL;           // size 0x3C

static int      D_0026B400[2] = { 442, 773 };   // FileSt
static FURN_CTL D_00344A48[48];                 // FurnCtl
extern int FurnCtlFindBuffID;
extern int FurnCtlFindListID;
```

## FileSt

```cpp
// 0x100948. 0 if lo < no < hi, else 1.
int FileStGetType(int no)
{
    if (D_0026B400[0] < no && no < D_0026B400[1]) {
        return 0;
    }
    return 1;
}
```

## FurnCtl, part 1

```cpp
// 0x100980. "Kaku" = file extension. Returns 0 when name's extension equals ext.
int FurnCtlCheckKakuType(char *name, char *ext)
{
    char *p = strrchr(name, '.');

    if (p == NULL) {
        return 1;
    }
    return strcmp(p + 1, ext);      // tail call in the original
}

// 0x1009D0. 0 if the name starts with "eff_", else 1.
int FurnCtlGetType(char *name)
{
    return strncmp(name, "eff_", 4) != 0;
}

// 0x1009F8 (the "Mdoel" typo is in the original name).
// Copies src, cuts it at "_p" and at "_ev", then adds ".sgd".
void FurnCtlGetMdoelName(char *dst, char *src)
{
    char *p;

    strcpy(dst, src);
    p = strstr(dst, "_p");
    if (p != NULL) {
        *p = '\0';
    }
    p = strstr(dst, "_ev");
    if (p != NULL) {
        *p = '\0';
    }
    strcat(dst, ".sgd");
}

// 0x100A68. "f123..." or "d123..." -> 123. Otherwise -1.
int FurnCtlGetID(char *name)
{
    int i;
    int id = 0;

    if (name[0] != 'f' && name[0] != 'd') {
        return -1;
    }
    for (i = 1; i < 4; i++) {
        if (!isdigit(name[i])) {
            return -1;
        }
        id = id * 10 + name[i] - '0';
    }
    return id;
}

// 0x100AD8
int FurnCtlGetAnimID(char *name, int type)
{
    int no = FurnCtlGetID(name) % 100;

    if (type == 0) {
        return ((u_int)no < 18) ? no + 1 : -1;   // compiled as sltiu + movn
    }
    if (type == 1) {
        return ((u_int)no < 32) ? no + 2 : -1;
    }
    return -1;
}

// 0x100B48. Finds a free slot and claims it for buffer `buf`.
FURN_CTL *FurnCtlGetFreeSpace(int buf)
{
    int i;
    FURN_CTL *p = D_00344A48;

    for (i = 0; i < 48; i++, p++) {
        if (p->buf < 0) {
            p->buf  = buf;
            p->x6   = 0;
            p->type = 0;
            p->x34  = 0;
            p->x38  = 0;
            return p;
        }
    }
    return NULL;
}

// 0x100B98. Returns 0 on success, -1 if the table is full.
int FurnCtlRegist(int buf, char *name, char *addr, int type, u_int x8)
{
    FURN_CTL *p = FurnCtlGetFreeSpace(buf);

    if (p == NULL) {
        return -1;
    }
    strcpy(p->name, name);
    p->x8   = x8;
    p->addr = addr;
    p->type = type;
    return 0;
}

// 0x100C18
void FurnCtlClearBuff(int buf)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (D_00344A48[i].buf == buf) {
            D_00344A48[i].buf = -1;
        }
    }
}

// 0x100C58
void FurnCtlClearAll(void)
{
    int i;

    for (i = 0; i < 48; i++) {
        D_00344A48[i].buf = -1;
    }
}

// 0x100C98
void FurnCtlFindInit(int buf)
{
    FurnCtlFindBuffID = buf;
    FurnCtlFindListID = 0;
}
```

## Notes for whoever makes it match

- **FurnCtlGetAnimID**: has a divide-by-zero check (`beql v1,zero` + `break 7`) after the `% 100`. GCC adds that itself. It also has a strange `xori v1,v1,0`. Writing the check as `no >= 0 && no < 18` may be what produces it.
- **FurnCtlGetID**: `isdigit` here is newlib's macro, `(_ctype_+1)[c] & 4`, using a *signed* byte (`lb`).
- **FurnCtlClearBuff / ClearAll**: the loops have 3 `nop`s inside. That's the PS2 assembler's short-loop fix, not C code. ClearAll counts down, a normal compiler change.
- **FurnCtlGetFreeSpace**: the stores happen in the order buf, +6, +4, +0x34, +0x38.
- **FurnCtlGetMdoelName**: it ends with a plain `jal strcat` and returns. The return type could be `void` or `char *`.

## Hand-decoded instructions (key ones)

```
FileStGetType  0x100948: v1=0x26B400 ; lw v0,0(v1) ; slt v0,v0,a0 ; beq v0,zero,ret1 ; li v0,1
                         lw v1,4(v1) ; slt v1,a0,v1 ; bne v1,zero,ret(v0=0) ; daddu v0,zero,zero ; li v0,1 ; jr ra
CheckKakuType  0x100980: s0=a1 ; jal strrchr(a0,'.') ; v1=v0 ; li v0,1 ; beq v1,zero,ret ; a0=v1+1 ; j strcmp (a1=s0)
GetType        0x1009D0: jal strncmp(a0,"eff_",4) ; sltu v0,zero,v0
GetMdoelName   0x1009F8: jal strcpy ; strstr(dst,"_p") ; if v0 sb zero ; strstr(dst,"_ev") ; if v0 sb zero ; jal strcat(dst,".sgd")
GetID          0x100A68: lb v1,0(a0) ; ='f'? ; ='d'? else ret -1 ; a2=0 ; a1=1
                         loop: c=lb (a0+a1) ; a1++ ; lbu v0,(_ctype_+1)[c] ; andi 4 ; beq 0 -> ret -1
                               a3=a1<4 ; a2=a2*10+c-0x30 ; bne a3 loop ; ret a2
GetAnimID      0x100AD8: jal GetID ; s0=a1 ; div v0,100 ; mfhi v0 ; beql s0,zero -> (v1=v0<u18 ; a0=v0+1)
                         beq s0,1 -> (v1=v0<u32 ; a0=v0+2) ; else ret -1 ; xori v1,v1,0 ; v0=-1 ; movn v0,a0,v1
GetFreeSpace   0x100B48: v1=0x344A48 ; a1=0 ; loop: lw v0,0(v1) ; bgezl v0,next(a1++) ; sw a0,0 ; sh zero,6 ; sh zero,4
                         sw zero,0x34 ; ret v1 (sw zero,0x38) ; next: slti a1,48 ; v1+=0x3C ; ret 0
Regist         0x100B98: save s0-s4 ; s0=a1 s2=t0 s3=a2 s4=a3 ; jal GetFreeSpace ; s1=v0 ; v0=-1 ; beq s1,zero,ret
                         jal strcpy(s1+12,s0) ; v0=0 ; sw s2,8(s1) ; sw s3,0x30(s1) ; sh s4,4(s1)
ClearBuff      0x100C18: v1=0x344A48 ; a2=-1 ; a1=47 ; loop: lw v0,0(v1) ; beql v0,a0 (sw a2,0(v1)) ; a1-- ; 3x nop ; bgez a1 ; v1+=0x3C
ClearAll       0x100C58: v0=0x344A48+47*0x3C ; v1=47 ; loop: v1-- ; sw -1,0(v0) ; 3x nop ; bgez v1 ; v0-=0x3C
FindInit       0x100C98: sw a0,FurnCtlFindBuffID ; jr ra ; sw zero,FurnCtlFindListID
```
