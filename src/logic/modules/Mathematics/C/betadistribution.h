#ifndef BETADISTRIBUTION_H
#define BETADISTRIBUTION_H

#include <limits>
#include <cmath>

double __beta_distirbution(int x, int alpha, int beta)
{
    if (alpha <= 0.0 || beta <= 0.0)
    {
        return 0.0;
    }
    if (x < 0.0 || x > 1.0)
    {
        return 0.0;
    }
    if (x == 0.0)
    {
        return (alpha > 1.0) ? 0.0 : ((alpha == 1.0) ? beta : std::numeric_limits<double>::infinity());
    }
    if (x == 1.0)
    {
        return (beta > 1.0) ? 0.0 : ((beta == 1.0) ? alpha : std::numeric_limits<double>::infinity());
    }

    double logBeta = std::lgamma(alpha) + std::lgamma(beta) - std::lgamma(alpha + beta);
    double logPDF = ((alpha - 1.0) * std::log(x)) + ((beta - 1.0) * std::log(1.0 - x)) - logBeta;

    return std::exp(logPDF);
}

#endif // BETADISTRIBUTION_H