#include "zero2.h"

/* owns: data */

struct ANI_CTRL
{
    char pad[0x114];
    int chr_no;
};

int ch000_mim_no_tbl[41] = {
    0, 1, 2, 3, 4, 5, -1, 6, 7, 6,
    7, 8, 8, 9, 9, -1, -1, -1, -1, 10,
    10, 11, 18, 12, 19, 17, -1, -1, -1, -1,
    13, 20, 14, 21, 15, 22, 16, 23, -1, -1,
    -1,
};

int ch001_mim_no_tbl[41] = {
    0, 1, 2, 3, -1, 4, 5, 6, 7, 6,
    7, 8, 8, 9, 9, 10, 11, 12, 13, -1,
    -1, -1, -1, -1, -1, -1, 16, 14, 17, 15,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1,
};

int mimdatGetMimeNo(ANI_CTRL *ani, int no)
{
    switch (ani->chr_no)
    {
    case 0:
    case 62:
    case 64:
    case 66:
    case 68:
    case 70:
    case 72:
    case 74:
    case 76:
        if (no < 41)
        {
            return ch000_mim_no_tbl[no];
        }
        return -1;
    case 1:
    case 63:
    case 65:
    case 67:
    case 69:
    case 71:
    case 73:
    case 75:
    case 77:
        if (no < 41)
        {
            return ch001_mim_no_tbl[no];
        }
        return -1;
    }
    return no;
}
