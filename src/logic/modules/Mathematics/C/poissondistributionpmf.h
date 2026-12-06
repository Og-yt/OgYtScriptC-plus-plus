#ifndef POISSONDISTRIBUTIONPMF_H
#define POISSONDISTRIBUTIONPMF_H

#include <cmath>

double __poisson_distribution_pmf(int lambda, int k)
{
    if (lambda <= 0.0 || k <= 0)
    {
        return 0.0;
    }

    if (k == 0)
    {
        return std::exp(-lambda);
    }

    double logFactorial = 0.0;
    for (int i = 1; i <= k; i++)
    {
        logFactorial += std::log(i);
    }

    double logProbabirity = k * std::log(lambda) - lambda - logFactorial;

    return std::exp(logProbabirity);
}

#endif // POISSONDISTRIBUTIONPMF_H