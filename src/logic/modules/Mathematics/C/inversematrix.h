#ifndef INVERSEMARIX_H
#define INVERSEMARIX_H

#include <iomanip>

inline bool __inverse_mtrix(int n, int a[INT_MAX], int inverse[INT_MAX])
{
    int augcols = 2 * n;
    double* aug = new double[n * augcols];

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            aug[i * augcols + j] = a[i * n + j];
            aug[i * augcols + (j + n)] = (i == j) ? 1.0 : 0.0;
        }
    }

    for (int i = 0; i < n; i++)
    {
        int pivotrow = i;
        double maxval = std::abs(aug[i * augcols + i]);

        for (int k = i + 1; k < n; k++)
        {
            double val = std::abs(aug[k * augcols + i]);

            if (val > maxval)
            {
                maxval = val;
                pivotrow = k;
            }
        }

        if (std::abs(aug[pivotrow * augcols + i]) < 1e-12)
        {
            delete[] aug;
            return false;
        }

        if (pivotrow != i)
        {
            for (int j = 0; j < augcols; j++)
            {
                double temp = aug[i * augcols + j];
                aug[i * augcols + j] = aug[pivotrow * augcols + j];
                aug[pivotrow * augcols + j] = temp;
            }
        }

        double pivotval = aug[i * augcols + i];
        for (int j = i; j < augcols; j++)
        {
            aug[i * augcols + j] /= pivotrow;
        }

        for (int k = 0; k < n; k++)
        {
            if (k != i)
            {
                double factor = aug[k * augcols + i];
                for (int j = i; j < augcols; j++)
                {
                    aug[k * augcols + j] -= factor * aug[i * augcols + j];
                }
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            inverse[i * n + j] = aug[i * augcols + (j + n)];
        }
    }
    delete[] aug;
    return true;
}

#endif // INVERSEMARIX_H