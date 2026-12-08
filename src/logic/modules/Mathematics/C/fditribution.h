#ifndef FDISTRIBUTION_H
#define FDISTRIBUTION_H

#include <cmath>

double __f_distribution(int x, int df1, int df2)
{
    if (df1 < 1 || df2 < 1 || x <= 0.0)
    {
        return 0.0;
    }

    double d1 = static_cast<double>(df1);
    double d2 = static_cast<double>(df2);
    double logBeta = std::lgamma(d1 / 2.0) + std::lgamma(d2 / 2.0) - std::lgamma((d1 + d2) / 2.0);
    double logPDF = (d1 / 2.0 * std::log(d1))
                    + (d2 / 2.0 * std::log(d2))
                    + ((d1 / 2.0 - 1.0) * std::log(x))
                    - (((d1 + d2) / 2.0) * std::log(d1 * x + d2))
                    - logBeta;

    return std::exp(logPDF);
}

#endif // FDISTRIBUTION_H