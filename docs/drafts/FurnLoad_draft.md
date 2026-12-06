# FurnLoad — UNVERIFIED DRAFT C

> **UNVERIFIED.** Hand-decoded from the raw bytes of SLUS_207.66 (0x101440–0x1017E0).
> Nothing here has been compiled or matched. Use it as a starting point for matching work.
> Every function's instruction count was checked against its `size:` in `config/us/symbol_addrs.txt`.

## What this file does (plain words)
FurnLoad loads the furniture (doors, objects, props) of a room.
1. It walks the room's map data and collects the furniture names in a string list (CBuff).
2. For each name, it works out which file on the disc holds it (a short name prefix such as `f3` or `d1` gives a base file number; the item ID / 100 is added).
3. It loads that file into memory and registers it with FurnCtl.

## Data

```cpp
// FurnTbl @ 0x26B410 — 16 entries, 0x10 bytes each
typedef struct {
    char key[8];   // 0x00  name prefix, e.g. "f0", "d1"
    int  label;    // 0x08  base file number on the disc
    int  attr;     // 0x0C  attribute passed to FurnCtlRegist
} FURN_TBL;        // size 0x10

FURN_TBL FurnTbl[16] = {
    { "f0",  774, 0 }, { "f1",  874, 4 }, { "f2",  974, 0 }, { "f3", 1074, 0 },
    { "f4", 1174, 0 }, { "f5", 1274, 5 }, { "f6", 1374, 4 }, { "f7", 1474, 0 },
    { "f8", 1574, 2 }, { "f9", 1674, 1 }, { "d0", 1774, 3 }, { "d1", 1785, 3 },
    { "d2", 1816, 3 }, { "d3", 1849, 3 }, { "d4", 1890, 3 }, { "d8", 1891, 3 },
};
```
(Read from the bytes at 0x26B410. Only the first 16 entries were read: the loop stops at 16.)

## Functions

```cpp
// 0x101440  size 0x78
FURN_TBL *FurnLoadGetKeyPtr(const char *name)
{
    int i;
    FURN_TBL *p = FurnTbl;

    for (i = 0; i < 16; i++, p++) {
        if (strncmp(name, p->key, strlen(p->key)) == 0) {
            return p;
        }
    }
    return NULL;
}
// Note: compiled as a do-while (no test before the first pass); there is a nop at +0x24.

// 0x1014B8  size 0x2C (+1 nop padding)
int FurnLoadGetKeyLabel(const char *name)
{
    FURN_TBL *p = FurnLoadGetKeyPtr(name);
    if (p == NULL) return -1;
    return p->label;
}

// 0x1014E8  size 0x2C (+1 nop padding)
int FurnLoadGetAttr(char *name)
{
    FURN_TBL *p = FurnLoadGetKeyPtr(name);
    if (p == NULL) return -1;
    return p->attr;
}

// 0x101518  size 0x88
// Loads one furniture file and returns the address just past it.
// If the name is unknown, nothing is loaded and addr is returned unchanged.
char *FurnLoadOne(const char *name, char *addr, int *size)
{
    int label = FurnLoadGetKeyLabel(name);
    int id;

    if (label >= 0) {
        id = FurnCtlGetID((char *)name);
        if (id >= 0) {
            addr = (char *)LoadReqGetAddr(label + id / 100, (u_int)addr, size);
        }
    }
    return addr;
}
// Asm detail: div v0,v1 with v1=100, followed by GCC's beql/break 7 divide-by-zero check.

// 0x1015A0  size 0x44 (+1 nop)
void FurnLoadRegistDoor(void *data)
{
    char buf[0x30];
    char *name = (char *)data + 0x8;

    if (FurnCtlGetType(name)) {
        FurnCtlGetMdoelName(buf, name);
        CBuffSetStr(buf);
    }
}

// 0x1015E8  size 0x44 (+1 nop)
void FurnLoadRegistObj(void *data)
{
    char buf[0x30];
    char *name = (char *)data + 0xC;   // only difference: name is at +0xC

    if (FurnCtlGetType(name)) {
        FurnCtlGetMdoelName(buf, name);
        CBuffSetStr(buf);
    }
}

// 0x101630  size 0x44 (+1 nop)
void FurnLoadRegistPut(void *data)
{
    char buf[0x30];
    char *name = (char *)data + 0x8;

    if (FurnCtlGetType(name)) {
        FurnCtlGetMdoelName(buf, name);
        CBuffSetStr(buf);
    }
}

// 0x101678  size 0x54
// Calls func once for every record of the given type in map-data buffer `buf`.
void FurnLoadCallFunc(int buf, int type, void (*func)(void *))
{
    void *p;

    RegDatGetStPtrStart(buf, type);          // its return value is ignored
    while ((p = (void *)RegDatGetNextStPtr(buf)) != NULL) {
        func(p);
    }
}
// Asm detail: a "b" jumps to the test first; two nops before the loop body (alignment).

// 0x1016D0  size 0x110
// Collect all furniture names in this room, load each one, register it.
// Returns the first free address after everything loaded.
char *FurnLoadRegID(int furn_buf, int reg_buf, char *addr)
{
    int i;
    char *name;
    char *next;

    CBuffInit(0x24, 0x200);                  // 512 names, 36 chars each

    FurnLoadCallFunc(reg_buf, 7,  FurnLoadRegistDoor);
    FurnLoadCallFunc(reg_buf, 3,  FurnLoadRegistObj);
    FurnLoadCallFunc(reg_buf, 11, FurnLoadRegistPut);

    for (i = 0; i < CBuffGetRegistNum(); i++) {
        name = CBuffGetStr(i);
        next = FurnLoadOne(name, addr, NULL);
        if (next != addr) {
            FurnCtlRegist(furn_buf, name, addr, FurnLoadGetAttr(name), next - addr);
        }
        addr = next;
    }

    CBuffTerm();
    return addr;
}
```

## Functions called (names from symbol_addrs.txt)
| Address | Name |
|---|---|
| 0x255624 | strlen |
| 0x255760 | strncmp |
| 0x100258 | CBuffGetRegistNum__Fv |
| 0x100260 | CBuffGetStr__Fi |
| 0x100290 | CBuffSetStr__FPc |
| 0x100368 | CBuffInit__Fii |
| 0x1003C0 | CBuffTerm__Fv |
| 0x1009D0 | FurnCtlGetType__FPc |
| 0x1009F8 | FurnCtlGetMdoelName__FPcT0 |
| 0x100A68 | FurnCtlGetID__FPc |
| 0x100B98 | FurnCtlRegist__FiPcT1iUi |
| 0x110FE8 | RegDatGetStPtrStart__Fii |
| 0x111038 | RegDatGetNextStPtr__Fi |
| 0x12AEA8 | LoadReqGetAddr__FiUiPi |

## Open questions for matching
- The exact return types of `RegDatGetStPtrStart`/`RegDatGetNextStPtr`/`LoadReqGetAddr` are guesses (casts may change codegen).
- What the record types 7 / 3 / 11 mean in the map data is unknown (door / object / placed prop by the function names).
- `buf[0x30]` is inferred from the 0x40 stack frame; the real size may differ.
- Parameter names are invented; only the types come from the mangled names.
