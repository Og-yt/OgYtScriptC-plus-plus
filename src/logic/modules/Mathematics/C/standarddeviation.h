#ifndef STANDARDDEVIATION_H
#define STANDARDDEVIATION_H

#include <cmath>

double __standard_deviation(int arr[INT_MAX], int stdSize)
{
    if (stdSize <= 0)
    {
        return 0;
    }

    double sum = 0.0;
    for (int i = 0; i < stdSize; i++)
    {
        sum += arr[i];
    }

    double mean = sum / stdSize;
    double squareDiffsum = 0.0;

    for (int i = 0; i < stdSize; i++)
    {
        double diff = arr[i] - mean;
        squareDiffsum += diff * diff;
    }

    double variance = squareDiffsum / stdSize;
    return std::sqrt(variance);
}

#endif // STANDARDDEVIATION_H