# Draft C for `game/CBuff` (0x100258–0x1003F8)

**Status: UNVERIFIED DRAFT.** This was decoded by hand from the raw bytes of SLUS_207.66.
It has NOT been compiled, and it is NOT known to match byte for byte. The repo cannot compile C yet (see "To make this real").

Symbol names come from `config/us/symbol_addrs.txt`. gp = 0x3476F0.

| gp offset | address | name |
|---|---|---|
| gp-0x6DC8 | 0x340928 | `CBuffNum` |
| gp-0x6DC4 | 0x34092C | `CBuffMaxLen` |
| gp-0x6DC0 | 0x340930 | `CBuffMaxNum` |
| gp-0x36F0 | 0x344000 | (no name in symbol_addrs; = `_fbss`) placeholder `D_00344000`, a `char *` |

Called functions: `0x21B170 GetSystemHeapWrkP__Fv`, `0x198788 SAFE_MALLOC` (C name, not mangled), `0x1986B0 heapCtrlFree`, `0x2553CC strcmp`, `0x255510 strcpy`.

The names are mangled the old GCC 2.x way (`CBuffGetStr__Fi`), so this file was C++ (`.cpp`/g++). The exact compiler still needs checking (see Himuro's setup and decomp.me's PS2 presets).

```cpp
extern int   CBuffNum;      // 0x340928
extern int   CBuffMaxLen;   // 0x34092C
extern int   CBuffMaxNum;   // 0x340930
extern char *D_00344000;    // 0x344000 (real name unknown)

void *GetSystemHeapWrkP(void);
extern "C" void *SAFE_MALLOC(void *heap, int unk, int size);  // arg meaning guessed
extern "C" void  heapCtrlFree(void *heap, void *ptr);

// 0x100258, 2 instructions
int CBuffGetRegistNum(void)
{
    return CBuffNum;
}

// 0x100260, 12 instructions
char *CBuffGetStr(int no)
{
    if (no < 0 || no >= CBuffNum) {
        return NULL;
    }
    return D_00344000 + CBuffMaxLen * no;
}

// 0x100290, 38 instructions. Returns 1 if the text is already stored, else stores it and returns 0.
// Note: no check against CBuffMaxNum in the original.
int CBuffSetStr(char *str)
{
    int i;

    for (i = 0; i < CBuffNum; i++) {
        if (strcmp(D_00344000 + CBuffMaxLen * i, str) == 0) {
            return 1;
        }
    }
    strcpy(D_00344000 + CBuffMaxLen * i, str);
    CBuffNum++;
    return 0;
}

// 0x100328, 15 instructions (+1 padding nop)
void CBuffReset(void)
{
    int i;

    for (i = 0; i < CBuffMaxNum; i++) {
        D_00344000[CBuffMaxLen * i] = 0;
    }
    CBuffNum = 0;
}

// 0x100368, 21 instructions (+1 padding nop)
void CBuffInit(int max_len, int max_num)
{
    D_00344000 = (char *)SAFE_MALLOC(GetSystemHeapWrkP(), 0, max_len * max_num);
    CBuffMaxLen = max_len;
    CBuffMaxNum = max_num;
    CBuffReset();
}

// 0x1003C0, 13 instructions (+1 padding nop)
void CBuffTerm(void)
{
    if (D_00344000 != NULL) {
        heapCtrlFree(GetSystemHeapWrkP(), D_00344000);
        D_00344000 = NULL;
    }
}
```

## Hand-decoded instructions (for checking)

```
CBuffGetRegistNum 0x100258
  0x100258 03e00008 jr    ra
  0x10025c 8f829238 lw    v0, CBuffNum(gp)

CBuffGetStr 0x100260
  0x100260 04800005 bltz  a0, 0x100278
  0x100264 00000000 nop
  0x100268 8f829238 lw    v0, CBuffNum(gp)
  0x10026c 0082102a slt   v0, a0, v0
  0x100270 54400003 bnel  v0, zero, 0x100280
  0x100274 8f82923c  lw   v0, CBuffMaxLen(gp)      (delay, only if taken)
  0x100278 03e00008 jr    ra
  0x10027c 0000102d  daddu v0, zero, zero          (return NULL)
  0x100280 8f83c910 lw    v1, D_00344000(gp)
  0x100284 00441018 mult  v0, v0, a0               (R5900 3-operand mult)
  0x100288 03e00008 jr    ra
  0x10028c 00621021  addu v0, v1, v0

CBuffSetStr 0x100290
  lw v0,CBuffNum / addiu sp,-0x20 / sd s0 / daddu s0,zero,zero / sd s1 / daddu s1,a0,zero
  blez v0, 0x1002ec / sd ra
  0x1002b0 lw a0,CBuffMaxLen ; nop ; daddu a1,s1,zero ; lw v0,D_00344000 ; mult a0,a0,s0
           addiu s0,s0,1 ; jal strcmp ; addu a0,v0,a0
  0x1002d0 bnel v0,zero,0x1002e0 ; lw v0,CBuffNum
  0x1002d8 b 0x100314 ; li v0,1
  0x1002e0 slt v0,s0,v0 ; bnel v0,zero,0x1002b8 ; lw a0,CBuffMaxLen
  0x1002ec lw a0,CBuffMaxLen ; daddu a1,s1,zero ; lw v0,D_00344000 ; mult a0,a0,s0
           jal strcpy ; addu a0,v0,a0
  0x100304 lw v1,CBuffNum ; daddu v0,zero,zero ; addiu v1,1 ; sw v1,CBuffNum
  0x100314 ld s0 ; ld s1 ; ld ra ; jr ra ; addiu sp,0x20
  (note: the addiu s0 before strcmp looks odd vs. the C above; the compiler
   may have rotated the loop. Expect to tweak this one.)

CBuffReset 0x100328
  lw v0,CBuffMaxNum ; blez v0,0x10035c ; daddu a0,zero,zero ; lw v0,CBuffMaxLen
  0x100338 lw v1,D_00344000 ; mult v0,v0,a0 ; addiu a0,1 ; addu v1,v1,v0 ; sb zero,0(v1)
           lw v0,CBuffMaxNum ; slt v0,a0,v0 ; bne v0,zero,0x100338 ; lw v0,CBuffMaxLen
  0x10035c jr ra ; sw zero,CBuffNum

CBuffInit 0x100368
  addiu sp,-0x20 ; sd s0 ; daddu s0,a0,zero ; sd s1 ; sd ra
  jal GetSystemHeapWrkP ; daddu s1,a1,zero
  mult s0,s1 ; daddu a0,v0,zero ; mflo a2 ; jal SAFE_MALLOC ; daddu a1,zero,zero
  sw s0,CBuffMaxLen ; sw v0,D_00344000 ; jal CBuffReset ; sw s1,CBuffMaxNum
  ld s0 ; ld s1 ; ld ra ; jr ra ; addiu sp,0x20

CBuffTerm 0x1003c0
  lw v0,D_00344000 ; addiu sp,-0x10 ; beq v0,zero,0x1003e8 ; sd ra
  jal GetSystemHeapWrkP ; nop ; lw a1,D_00344000 ; jal heapCtrlFree ; daddu a0,v0,zero
  sw zero,D_00344000
  0x1003e8 ld ra ; jr ra ; addiu sp,0x10
```

Wait: in CBuffSetStr the `addiu s0,s0,1` comes before the strcmp call, then `slt v0,s0,v0` uses the new value.
On a match the function returns 1, so the early `i++` doesn't change the result. The C above has the same behaviour.

## To make this real (one-time setup, then repeat per file)

1. Pick the matching compiler: an EE GCC 2.9x-era g++. Check Himuro's setup and decomp.me's PS2 presets for the exact version and flags.
2. Add an `INCLUDE_ASM` macro in `include/` (Himuro's style) so a `.c`/`.cpp` file can keep the functions that aren't done yet as assembly.
3. In `config/us/ff2.us.yaml`, change `[0x1258, asm, game/CBuff]` to `c` (or `cpp`) and re-run splat.
4. Teach `tools/build.py` to compile `.c`/`.cpp` files with that compiler. Today it only runs `as`.
5. Put the C above into `src/game/CBuff.cpp`, run `tools/build.py`, and tweak until it prints `OK`.
