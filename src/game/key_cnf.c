#include "zero2.h"

struct KEY_TBL
{
    int key[16];
};

extern KEY_TBL key_now;
extern KEY_TBL key_bak;
extern KEY_TBL default_key;
extern KEY_TBL default_key_bak;
extern unsigned char key_type[16];

void SetDefaultKeyType(void)
{
    key_now = default_key;
    key_bak = default_key_bak;
}

void SetKeyType(void)
{
    unsigned char i;

    for (i = 0; i < 16; i++)
    {
        key_now.key[i] = default_key.key[key_type[i]];
        key_bak.key[i] = default_key_bak.key[key_type[i]];
    }
}
