/* NEAR MATCH: only FileExtensionMatch differs. The original loop ends with
   `bnez a0` + `li v0,1` in the delay slot (then the r5900 nop), this gives
   `bnezl a0` + the loop-head load. RotLimitChk2 needs the lit4 rule in build.py. */
#include "zero2.h"

/* lit4: D_00340888 D_0034088C D_00340890 D_00340894 */

extern const char _ctype_[];

extern "C" {
int strlen(const char *s);
int Get2Power(int n);
int GetOffsetChar(const char *s, char c);
int FileExtensionMatch(const char *name, const char *ext);
int GetExtension(const char *name);
int RingBufAdd(int i, int size);
int RingBufCalcDiff(int a, int b, int size);
void DumpMemReal(void);
float GetClampValF(float v, float a, float b);
int GetClampVal(int v, int a, int b);
void SetPrintWarning(void);
void SetPrintAssert(void);
void PrintWarningReal(const char *fmt, ...);
void PrintAssertReal(const char *fmt, ...);
char *StrToLower(char *s);
char *GetNameWithoutPath(char *path);
float RotLimitChk2(float rot);
}

int GetStrLen(const char *s);
int GetOffsetLastChar(const char *s, int len, char c);

int Get2Power(int n)
{
    int i = 0;
    int p = 1;

    while (n < p)
    {
        p <<= 1;
        i++;
    }
    return i;
}

int GetAlignUp(int value, int align)
{
    return ((unsigned int)(value + ~(-1 << align)) >> align) << align;
}

int GetOffsetChar(const char *s, char c)
{
    int i = 0;

    while (1)
    {
        if (s[i] == 0)
        {
            return -1;
        }
        if (s[i] == c)
        {
            return i;
        }
        i++;
    }
}

int GetStrLen(const char *s)
{
    int i = 0;

    while (s[i])
    {
        i++;
    }
    return i;
}

int GetOffsetLastChar(const char *s, int len, char c)
{
    int i = len - 1;

    while (s[i] != c)
    {
        if (s[i] == 0)
        {
            return -1;
        }
        if (--i < 0)
        {
            return -1;
        }
    }
    return i;
}

int FileExtensionMatch(const char *name, const char *ext)
{
    int pos = GetOffsetLastChar(name, GetStrLen(name), '.');

    if (pos < 0)
    {
        return 0;
    }
    name += pos + 1;
    while (1)
    {
        char a = *name++;
        char b = *ext++;

        if (a != b)
        {
            return 0;
        }
        if (a == 0)
        {
            break;
        }
    }
    return 1;
}

int GetExtension(const char *name)
{
    int pos = GetOffsetChar(name, '.');

    if (pos < 0)
    {
        return 0;
    }
    return *(int *)(name + pos + 1);
}

int RingBufAdd(int i, int size)
{
    i++;
    if (i >= size)
    {
        i = 0;
    }
    return i;
}

int RingBufCalcDiff(int a, int b, int size)
{
    if (a >= b)
    {
        return a - b;
    }
    return size - (b - a);
}

void DumpMemReal(void)
{
}

float GetClampValF(float v, float a, float b)
{
    if (a < v)
    {
        return a;
    }
    if (v < b)
    {
        return b;
    }
    return v;
}

int GetClampVal(int v, int a, int b)
{
    if (a < v)
    {
        return a;
    }
    if (v < b)
    {
        return b;
    }
    return v;
}

void SetPrintWarning(void)
{
}

void SetPrintAssert(void)
{
}

void PrintWarningReal(const char *fmt, ...)
{
}

void PrintAssertReal(const char *fmt, ...)
{
}

char *StrToLower(char *s)
{
    char *p;

    for (p = s; *p; p++)
    {
        int c = *p;
        int r = c;

        if ((_ctype_ + 1)[c] & 1)
        {
            r = c + 0x20;
        }
        *p = r;
    }
    return s;
}

char *GetNameWithoutPath(char *path)
{
    int i = strlen(path);

    while (path[i] != '/')
    {
        i--;
    }
    return &path[i + 1];
}

float RotLimitChk2(float rot)
{
    if (rot > 3.1415925f)
    {
        return rot - 6.283185f;
    }
    if (rot < -3.1415925f)
    {
        return rot + 6.283185f;
    }
    return rot;
}
