#ifndef GAMMADISTRIBUTION_H
#define GAMMADISTRIBUTION_H

#include <cmath>

double __gamma_distribution(int x, int alpha, int beta)
{
    if (x <= 0.0 || alpha <= 0.0 || beta <= 0.0)
    {
        return 0.0;
    }

    double logPDF = (alpha * std::log(beta) - std::lgamma(alpha) + ((alpha - 1.0) * std::log(x)) - (beta * x));
    return std::exp(logPDF);
}

#endif // GAMMADISTRIBUTION_H