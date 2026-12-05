#include "zero2.h"

class OL_LOAD
{
public:
    int Req(int no);
    int IsReady(int no, int *state);
    int Clear(int no);

private:
    char work[0x100];
};

extern OL_LOAD ol_load;

int alg_manageReqAlg(int no)
{
    return ol_load.Req(0xBC);
}

int alg_manageIsReadyAlg(int no, int *state)
{
    int ret = ol_load.IsReady(0xBC, state);

    if (ret == 1)
    {
        return 1;
    }
    return ret == 3;
}

int alg_manageClearAlg(int no)
{
    return ol_load.Clear(0xBC);
}
