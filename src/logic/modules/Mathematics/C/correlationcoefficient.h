#ifndef CORRELATIONCOEFFICIENT_H
#define CORRELATIONCOEFFICIENT_H

#include <cmath>

double __correlation_coefficient(int arrX[INT_MAX], int arrY[INT_MAX], int coreSize)
{
    if (coreSize <= 1)
    {
        return 0.0;
    }

    double sumX = 0.0, sumY = 0.0;
    for (int i = 0; i < coreSize; i++)
    {
        sumX += arrX[i];
        sumY += arrY[i];
    }

    double meanX = sumX / coreSize;
    double meanY = sumY / coreSize;
    double totalProductDiff = 0.0;
    double varX = 0.0, varY = 0.0;

    for (int i = 0; i < coreSize; i++)
    {
        double diffX = arrX[i] - meanX;
        double diffY = arrY[i] - meanY;

        totalProductDiff += diffX * diffY;
        varX += diffX * diffX;
        varY += diffY * diffY;
    }

    if (varX == 0.0 || varY == 0.0)
    {
        return 0.0;
    }

    return totalProductDiff / std::sqrt(varX * varY);
}

#endif // CORRELATIONCOEFFICIENT_H