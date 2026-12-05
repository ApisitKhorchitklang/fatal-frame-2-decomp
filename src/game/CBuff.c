extern "C" {
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
void *SAFE_MALLOC(void *heap, int flag, int size);
void heapCtrlFree(void *heap, void *p);
}
void *GetSystemHeapWrkP(void);

extern int CBuffNum;
extern int CBuffMaxLen;
extern int CBuffMaxNum;
extern char *CBuffStr;

int CBuffGetRegistNum(void)
{
    return CBuffNum;
}

char *CBuffGetStr(int i)
{
    if (i < 0 || i >= CBuffNum)
    {
        return 0;
    }
    return CBuffStr + CBuffMaxLen * i;
}

int CBuffSetStr(char *str)
{
    int i;

    for (i = 0; i < CBuffNum; i++)
    {
        if (strcmp(CBuffStr + CBuffMaxLen * i, str) == 0)
        {
            return 1;
        }
    }
    strcpy(CBuffStr + CBuffMaxLen * i, str);
    CBuffNum++;
    return 0;
}

void CBuffReset(void)
{
    int i;

    for (i = 0; i < CBuffMaxNum; i++)
    {
        CBuffStr[CBuffMaxLen * i] = 0;
    }
    CBuffNum = 0;
}

void CBuffInit(int len, int num)
{
    CBuffStr = (char *)SAFE_MALLOC(GetSystemHeapWrkP(), 0, len * num);
    CBuffMaxLen = len;
    CBuffMaxNum = num;
    CBuffReset();
}

void CBuffTerm(void)
{
    if (CBuffStr)
    {
        heapCtrlFree(GetSystemHeapWrkP(), CBuffStr);
        CBuffStr = 0;
    }
}
