#ifndef QUARTICEQUATION_H
#define QUARTICEQUATION_H

#include <cmath>
#include <complex>

#define PI 3.14159265358979323846
#define EPS 1e-12

static double RealCbrt(double x)
{
    if  (x >= 0.0)
    {
        return cbrt(x);
    }

    return -cbrt(-x);
}

static double SolveOneRealCubic(double c2, double c1, double c0)
{
    double c2_3 = c2 / 3.0;
    double p = c1 - c2 * c2_3;
    double q = 2.0 * c2_3 * c2_3 * c2_3 - (c2 * c1) / 3.0 + c0;
    double disc = (q * q) / 4.0 + (p * p * p) / 27.0;

    if (disc >= 0.0)
    {
        double s = sqrt(disc);
        double u = RealCbrt(-q / 2.0 + s) + RealCbrt(-q / 2.0 - s);

        return u - c2_3;
    }
    else
    {
        double r = sqrt(-p * p * p / 27.0);
        double cos_theta = (-q / 2.0) / r;

        if (cos_theta > 1.0)
        {
            cos_theta = 1.0;
        }
        if (cos_theta < -1.0)
        {
            cos_theta = -1.0;
        }

        double theta = acos(cos_theta);
        double u0 = 2.0 * cbrt(r) * cos(theta / 3.0);

        return u0 - c2_3;
    }
}

int QuarticEquation(double a, double b, double c, double d, double e, std::complex<double> roots[4])
{
    if (fabs(a) < EPS)
    {
        return -1;
    }

    double b1 = b / a;
    double c1 = c / a;
    double d1 = d / a;
    double e1 =  e / a;

    double shift = b1 / 4.0;
    double b1_2 = b1 * b1;
    double p = c1 - (3.0 / 8.0) * b1_2;
    double q = d1 - 0.5 * b1 * c1 + (1.0 / 8.0) * b1_2 * b1;
    double r = e1 - 0.25 * b1 * d1 + (1.0 / 16.0) * b1_2 * c1 - (3.0 / 256.0) * b1_2 * b1_2;

    double c2 = 5.0 * p;
    double c1_sub = 2.0 * p * p - 4.0 * r;
    double c0_sub = -q * q;
    double T = SolveOneRealCubic(c2, c1_sub, c0_sub);

    double alpha_sq = p + T;
    double gamma_sq = 0.25 * (p * p + 2.0 * p * T + T * T) - r;

    if (alpha_sq < 0.0)
    {
        alpha_sq = 0.0;
    }
    if (gamma_sq < 0.0)
    {
        gamma_sq = 0.0;
    }

    double alpha = sqrt(alpha_sq);
    double gamma = sqrt(gamma_sq);
    double beta = (alpha > EPS) ? (-q / (2.0 * alpha)) : 0.0;
    if (alpha * beta * (-q) > 0.0)
    {
        gamma = -gamma;
    }

    double base_const = 0.5 * (p + T);
    std::complex<double> quad[2][2];

    double coeffs[2][2] = {
        {
            alpha, base_const + gamma
        },
        {
            -alpha, base_const - gamma
        }
    };

    for (int i = 0; i < 2; i++)
    {
        double A = coeffs[i][0];
        double B = coeffs[i][1];
        std::complex<double> disc = (A * A) - 4.0 * B;
        std::complex<double> s = sqrt(disc);

        quad[i][0] = (-A + s) / 2.0;
        quad[i][1] = (-A - s) / 2.0;
    }

    for (int i = 0; i < 4; i++)
    {
        std::complex<double> y = quad[i / 2][i % 2];
        roots[i] = y - shift;
    }

    return 0;
}

#endif // QUARTICEQUATION_H