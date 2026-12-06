# MapManim part 1 — draft C (UNVERIFIED)

> Hand-decoded from the MIPS (R5900) machine code. **Not compiled, not matched.**
> Covers 0x102B00 – 0x102D7F (8 functions). Part 2 starts at 0x102D80 (MapManimSetAnimSub).

## What this file does (best guess)

MapManim keeps a list of "matrix" records for each moving part of a map model.
A matrix record says where one piece of the model is and how it is turned.

- **Head table** (guessed name `MapManimHead`): 64 entries of 0x14 bytes at **0x34BAB0**.
- **Matrix pool** (guessed name `MapManimMatrix`): 255 entries of 0x50 bytes at **0x346B00**.
- Each head points to a chain of matrix records (a linked list: each record points to the next).

Neither address has a name in `symbol_addrs.txt`; both names are guesses.

```c
typedef struct MAPMANIM_MATRIX {   /* 0x50 bytes */
    u_short flg;                   /* +0x00  bit 0 = in use */
    /* +0x02..0x07 unknown */
    int _08;                       /* +0x08  cleared when claimed */
    struct MAPMANIM_MATRIX *next;  /* +0x0C */
    /* +0x10..0x4F unknown (probably a 4x4 float matrix at +0x10) */
} MAPMANIM_MATRIX;

typedef struct MAPMANIM_HEAD {     /* 0x14 bytes */
    int no;                        /* +0x00  own slot number */
    int id;                        /* +0x04  -1 = free */
    int _08;
    MAPMANIM_MATRIX *top;          /* +0x0C  first matrix in the chain */
    int _10;
} MAPMANIM_HEAD;

extern MAPMANIM_MATRIX MapManimMatrix[255];   /* 0x346B00, name guessed */
extern MAPMANIM_HEAD   MapManimHead[64];      /* 0x34BAB0, name guessed */
```

---

## MapManimGetFreeMatrix — 0x102B00, size 0x4C (19 words)

```c
MAPMANIM_MATRIX *MapManimGetFreeMatrix(void)
{
    MAPMANIM_MATRIX *m = MapManimMatrix;
    int i;

    for (i = 0; i < 255; i++, m++) {
        if (!(m->flg & 1)) {
            m->_08 = 0;
            m->flg |= 1;
            m->next = NULL;
            return m;
        }
    }
    return NULL;
}
```

## MapManimDeleteMatrix — 0x102B50, size 0x5C (23 words)

```c
int MapManimDeleteMatrix(MAPMANIM_MATRIX *mtx)
{
    MAPMANIM_MATRIX *m = MapManimMatrix;
    int i;

    if (mtx == NULL)
        return -2;

    for (i = 0; i < 255; i++, m++) {
        if (m == mtx) {
            m->flg &= ~1;
            return 0;
        }
    }
    return -1;
}
```

Note: the loop has 4 `nop`s before the back-branch. That is the R5900 "short loop" padding
the assembler adds; it is not C code.

## MapManimGetMatrixNumSgd — 0x102BB0, size 0x14 (5 words)

```c
int MapManimGetMatrixNumSgd(char *sgd)
{
    if (sgd == NULL)
        return 0;
    return *(int *)(sgd + 0x14);   /* SGDFILEHEADER field at +0x14 */
}
```

## MapManimGetHeadPtr — 0x102BC8, size 0x40 (16 words)

```c
MAPMANIM_HEAD *MapManimGetHeadPtr(int no)
{
    MAPMANIM_HEAD *h = MapManimHead;
    int i;

    for (i = 0; i < 64; i++, h++)
        if (h->no == no)
            return h;
    return NULL;
}
```

## MapManimGetFreeSpace — 0x102C08, size 0x44 (17 words)

```c
MAPMANIM_HEAD *MapManimGetFreeSpace(int id)
{
    MAPMANIM_HEAD *h = MapManimHead;
    int i;

    for (i = 0; i < 64; i++, h++) {
        if (h->id == -1) {
            h->no  = i;
            h->id  = id;
            h->top = NULL;
            return h;
        }
    }
    return NULL;
}
```

## MapManimAddMatrix — 0x102C50, size 0x58 (22 words)

Walks to the end of the chain and adds a fresh matrix there.
The head's `top` and a matrix's `next` are both at +0x0C, so the code treats the head
like a matrix while walking.

```c
MAPMANIM_MATRIX *MapManimAddMatrix(MAPMANIM_HEAD *head)
{
    MAPMANIM_MATRIX *p;

    if (head == NULL)
        return NULL;

    p = (MAPMANIM_MATRIX *)head;
    while (p->next != NULL)
        p = p->next;

    return p->next = MapManimGetFreeMatrix();
}
```

## MapManimDeleteOne — 0x102CA8, size 0x74 (29 words)

```c
void MapManimDeleteOne(int no)
{
    MAPMANIM_HEAD *h;
    MAPMANIM_MATRIX *m, *next;

    if ((u_int)no >= 64)
        return;

    h = &MapManimHead[no];
    if (h == NULL)          /* compiler kept this check */
        return;

    m = h->top;
    while (m != NULL) {
        next = m->next;     /* read in the jal delay slot */
        MapManimDeleteMatrix(m);
        m = next;
    }
    h->id = -1;
}
```

## MapManimDelete — 0x102D20, size 0x60 (24 words)

```c
void MapManimDelete(int id)
{
    MAPMANIM_HEAD *h = MapManimHead;
    int i;

    for (i = 63; i >= 0; i--, h++)      /* counts down, as in the asm */
        if (h->id == id)
            MapManimDeleteOne(h->no);
}
```

---

## Open questions
- Real names of the tables at 0x346B00 and 0x34BAB0.
- MapManimDeleteOne does not clear `h->top` after freeing the chain (as decoded).
- What the rest of the 0x50-byte matrix record holds (part 2 should show this).
