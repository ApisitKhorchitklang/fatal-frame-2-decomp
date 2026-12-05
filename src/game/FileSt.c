#include "zero2.h"

extern int FileStLabelList[];

int FileStGetType(int no)
{
    if (FileStLabelList[0] < no && no < FileStLabelList[1])
    {
        return 0;
    }
    return 1;
}
