#include "zero2.h"

struct PK_ENTRY
{
    char name[0x18];
    int ofs;
    int state;
};

struct PK_HEAD
{
    int unk0;
    int unk4;
    int num;
    int data;
    PK_ENTRY ent[1];
};

extern "C" {
int strcmp(const char *a, const char *b);
}

static inline PK_ENTRY *UnPkSearch(char *pk, char *name)
{
    PK_HEAD *h = (PK_HEAD *)pk;
    PK_ENTRY *e = h->ent;
    int i;

    for (i = 0; i < h->num; i++, e++)
    {
        if (strcmp(e->name, name) == 0)
        {
            return e;
        }
    }
    return 0;
}

int UnPkGetFileNum(char *pk)
{
    return ((PK_HEAD *)pk)->num;
}

char *UnPkGetFileAddr(char *pk, int no)
{
    PK_HEAD *h = (PK_HEAD *)pk;
    PK_ENTRY *e = h->ent;

    if (no < 0 || no >= h->num)
    {
        return 0;
    }
    return pk + (h->data + e[no].ofs);
}

char *UnPkGetFileName(char *pk, int no)
{
    PK_HEAD *h = (PK_HEAD *)pk;
    PK_ENTRY *e = h->ent;

    if (no < 0 || no >= h->num)
    {
        return 0;
    }
    return e[no].name;
}

int UnPkGetPacState(char *pk, char *name)
{
    PK_ENTRY *e = UnPkSearch(pk, name);

    if (e == 0)
    {
        return -1;
    }
    return e->state;
}

char *UnPkGetFileAddr(char *pk, char *name)
{
    PK_ENTRY *e = UnPkSearch(pk, name);

    if (e == 0)
    {
        return 0;
    }
    return pk + (((PK_HEAD *)pk)->data + e->ofs);
}
