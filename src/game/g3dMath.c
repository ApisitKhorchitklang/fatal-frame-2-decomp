#include "zero2.h"

extern "C" {
float sinf(float x);
float cosf(float x);
float atanf(float x);
float atan2f(float y, float x);
float acosf(float x);
float logf(float x);
}

float g3dSinf(float x)
{
    return sinf(x);
}

float g3dCosf(float x)
{
    return cosf(x);
}

float g3dAtanf(float x)
{
    return atanf(x);
}

float g3dAtan2f(float y, float x)
{
    return atan2f(y, x);
}

float g3dAcosf(float x)
{
    float f;

    if (x < -1.0f)
    {
        f = -1.0f;
    }
    else if (1.0f < x)
    {
        f = 1.0f;
    }
    else
    {
        f = x;
    }
    return acosf(f);
}

float g3dLogf2(float base, float x)
{
    return logf(x) / logf(base);
}

int g3dLogi2(int base, int x)
{
    int i;
    int n;

    for (i = 0, n = 1; ; i++)
    {
        if (n == x)
        {
            return i;
        }
        n *= base;
    }
}
