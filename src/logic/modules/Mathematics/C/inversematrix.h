#ifndef INVERSEMATRIX_H
#define INVERSEMATRIX_H

#include <cmath>

inline bool __inverse_matrix(double a,
                             double b,
                             double c,
                             double d,
                             double inverse[4])
{
    if (inverse == nullptr)
    {
        return false;
    }

    const double ad = a * d;
    const double bc = b * c;
    const double determinant = ad - bc;
    const double determinant_scale = std::abs(ad) + std::abs(bc);
    if (!std::isfinite(determinant) || determinant_scale == 0.0 ||
        std::abs(determinant) <= 1e-12 * determinant_scale)
    {
        return false;
    }

    const double values[4] = {
        d / determinant,
        -b / determinant,
        -c / determinant,
        a / determinant
    };
    for (int i = 0; i < 4; ++i)
    {
        if (!std::isfinite(values[i]))
        {
            return false;
        }
    }

    for (int i = 0; i < 4; ++i)
    {
        inverse[i] = values[i];
    }
    return true;
}

#endif // INVERSEMATRIX_H
