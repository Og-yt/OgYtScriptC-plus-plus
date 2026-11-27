#include <limits>
#include <cmath>

int __R_LINEAR_EQUATION__(int A,int B,int C,int D)
{
    if (std::abs(A - C) < 1e-9)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    else
    {
        return (B - D) / (A - C);
    }
}