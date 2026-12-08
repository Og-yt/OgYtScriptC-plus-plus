#ifndef TDISTRIBUTION_H
#define TDISTRIBUTION_H

#include <cmath>

double __t_distribution(int t, int df)
{
    if (df < 1)
    {
        return 0.0;
    }

    const double pi = 3.14159265358979323846;
    double nu = static_cast<double>(df);

    double logNumeratorGamma = std::lgamma((nu + 1.0) / 2.0);
    double logDenominatorConstant = 0.5 * std::log(nu * pi) + std::lgamma(nu / 2.0);
    double logBaseTerm = -((nu + 1.0) / 2.0) * std::log(1.0 + std::pow(t,2) / 2.0);
    double logPDF = logNumeratorGamma - logDenominatorConstant + logBaseTerm;

    return std::exp(logPDF);
}

#endif // TDISTRIBUTION_H