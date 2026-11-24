#ifndef SVD_H
#define SVD_H

#include "../mathdef.h"

#include <iomanip>
#include <cmath>
#include <vector>

#define __R_SVD_MAX_ITERATIONS 100

inline bool __r_svd(int m, int n,
                    const double* a, double* u,
                    double* sigma, double* v)
{
    if (m <= 0 || n <= 0 || m < n ||
        a == nullptr || u == nullptr ||
        sigma == nullptr || v == nullptr)
    {
        return false;
    }

    std::vector<double> b(static_cast<size_t>(m) * n);
    for (size_t i = 0; i < b.size(); ++i)
    {
        b[i] = a[i];
    }

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            v[i * n + j] = (i == j) ? 1.0 : 0.0;
        }
    }

    const double epsilon = 1e-12;
    for (int iteration = 0;
         iteration < __R_SVD_MAX_ITERATIONS;
         ++iteration)
    {
        bool converged = true;

        for (int i = 0; i < n; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                double alpha = 0.0;
                double beta = 0.0;
                double gamma = 0.0;

                for (int k = 0; k < m; ++k)
                {
                    const double ki = b[k * n + i];
                    const double kj = b[k * n + j];
                    alpha += ki * ki;
                    beta += kj * kj;
                    gamma += ki * kj;
                }

                if (std::abs(gamma) <= epsilon *
                    std::sqrt(std::max(alpha * beta, epsilon)))
                {
                    continue;
                }

                converged = false;
                const double zeta = (beta - alpha) / (2.0 * gamma);
                const double t = (zeta >= 0.0 ? 1.0 : -1.0) /
                    (std::abs(zeta) + std::sqrt(1.0 + zeta * zeta));
                const double c = 1.0 / std::sqrt(1.0 + t * t);
                const double s = c * t;

                for (int k = 0; k < m; ++k)
                {
                    const double ki = b[k * n + i];
                    const double kj = b[k * n + j];
                    b[k * n + i] = c * ki - s * kj;
                    b[k * n + j] = s * ki + c * kj;
                }

                for (int k = 0; k < n; ++k)
                {
                    const double vi = v[k * n + i];
                    const double vj = v[k * n + j];
                    v[k * n + i] = c * vi - s * vj;
                    v[k * n + j] = s * vi + c * vj;
                }
            }
        }

        if (converged)
        {
            break;
        }
    }

    for (int i = 0; i < m * n; ++i)
    {
        u[i] = 0.0;
    }
    for (int i = 0; i < n * n; ++i)
    {
        sigma[i] = 0.0;
    }

    for (int j = 0; j < n; ++j)
    {
        double norm = 0.0;
        for (int i = 0; i < m; ++i)
        {
            norm += b[i * n + j] * b[i * n + j];
        }
        norm = std::sqrt(norm);
        sigma[j * n + j] = norm;

        for (int i = 0; i < m; ++i)
        {
            u[i * n + j] = norm > epsilon
                ? b[i * n + j] / norm
                : 0.0;
        }
    }

    return true;
}

/* Scalar-language convenience overload used by MathSvd(). */
inline double __r_svd(long long a, long long b, long long c,
                      long long d, long long e, long long f)
{
    const double matrix[6] = {
        static_cast<double>(a), static_cast<double>(b),
        static_cast<double>(c), static_cast<double>(d),
        static_cast<double>(e), static_cast<double>(f)
    };
    const double aa = matrix[0] * matrix[0] +
        matrix[1] * matrix[1] + matrix[2] * matrix[2];
    const double bb = matrix[3] * matrix[3] +
        matrix[4] * matrix[4] + matrix[5] * matrix[5];
    const double ab = matrix[0] * matrix[3] +
        matrix[1] * matrix[4] + matrix[2] * matrix[5];

    const double trace = aa + bb;
    const double discriminant =
        std::sqrt(std::max(0.0, trace * trace - 4.0 * (aa * bb - ab * ab)));
    return std::sqrt(std::max(0.0, (trace + discriminant) * 0.5));
}

#endif // SVD_H