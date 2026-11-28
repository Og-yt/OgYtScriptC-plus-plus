#ifndef CONVARIANCE_H
#define CONVERIANCE_H

#include <cmath>

long double __convariance(int arrX[INT_MAX], int arrY[INT_MAX], int conSize)
{
    if (conSize <= 0)
    {
        return 0.0;
    }

    double sumX = 0.0, sumY = 0.0;
    for (int i = 0; i < conSize; i++)
    {
        sumX += arrX[i];
        sumY += arrY[i];
    }

    double meanX = sumX / conSize;
    double meanY = sumY / conSize;
    double totalProductDiff = 0.0;

    for (int i = 0; i < conSize; i++)
    {
        totalProductDiff += (arrX[i] - meanX) * (arrY[i] - meanY);
    }

    return totalProductDiff / conSize;
}

#endif // CONVERIANCE_H