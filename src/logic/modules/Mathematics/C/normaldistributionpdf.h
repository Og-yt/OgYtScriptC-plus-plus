#ifndef NORMALDISTRIBUTIONPDF_H
#define NORMALDISTRIBUTIONPDF_H

#include <iomanip>
#include <cmath>

double __normal_distribution_pdf(int x, int mean, int stdDev)
{
    if (stdDev <= 0.0)
    {
        return 0.0;
    }

    const double pi = 3.14159265358979323846;
    double exponent = -0.5 * std::pow((x - mean) / stdDev, 2);
    double denonimator = stdDev * std::sqrt(2.0 * pi);

    return std::exp(exponent) / denonimator;
}

#endif // NORMALDISTRIBUTIONPDF_H