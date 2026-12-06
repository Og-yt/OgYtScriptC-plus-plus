#ifndef NORMALDISTRIBUTIONCDF_H
#define NORMALDISTRIBUTIONCDF_H

#include <cmath>

double __normal_distribution_cdf(int x, int mean, int stdDev)
{
    if (stdDev <= 0.0)
    {
        return 0.0;
    }

    double valueForERF = (x - mean) / (stdDev * std::sqrt(2.0));
    return 0.5 * (1.0 + std::erf(valueForERF));
}

#endif // NORMALDISTRIBUTIONCDF_H