#ifndef EXTGCD_H
#define EXTGCD_H

#define __LONG64 long long

__LONG64 __ex_ext_gcd(__LONG64 a, __LONG64 b, __LONG64 x, __LONG64 y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;

        return a;
    }
}

__LONG64 __ext_gcd(__LONG64 a, __LONG64 b, __LONG64 x, __LONG64 y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;

        return a;
    }

    __LONG64 x1, y1;
    __LONG64 gcd = __ex_ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;

    return gcd;
}

#endif // EXTGCD_H