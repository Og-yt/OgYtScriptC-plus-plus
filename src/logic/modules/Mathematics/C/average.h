#ifndef AGERAGE_H
#define AGERAGE_H

inline double __average(int arr, int avgSize)
{
    if (avgSize <= 0)
    {
        return 0.0;
    }

    double sum = 0.0;
    for (int i = 0; i < avgSize; ++i)
    {
        sum += arr;
    }

    return sum / avgSize;
}

#endif // AGERAGE_H