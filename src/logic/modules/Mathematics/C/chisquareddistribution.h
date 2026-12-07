#ifndef CHISQUAREDDISTRIBUTION_H
#define CHISQUAREDDISTRIBUTION_H

#include <cmath>

double __chi_squared_distribution_pdf(int x, int df)
{
    if (df < 1 || x <= 0.0)
    {
        return 0.0;
    }

    double k = static_cast<double>(df);
    double logDenominator = (k / 2.0) * std::log(2.0) + std::lgamma(k / 2.0);
    double logNumerator = ((k / 2.0) - 1.0) * std::log(x) - (x / 2.0);
    double logPDF = logNumerator - logDenominator;

    return std::exp(logPDF);
}

#endif // CHISQUAREDDISTRIBUTION_H