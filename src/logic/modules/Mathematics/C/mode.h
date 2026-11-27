#ifndef MODE_H
#define MODE_H

#include <cmath>

double __mode(int arr[INT_MAX], int modeSize)
{
    if (modeSize <= 0)
    {
        return 0.0;
    }

    double* sortedarr = new double[modeSize];
    for (int i = 0; i < modeSize; i++)
    {
        sortedarr[i] = arr[i];
    }

    for (int i = 0; i < modeSize - 1; i++)
    {
        for (int j = 0; j < modeSize - i - 1; j++)
        {
            if (sortedarr[j] > sortedarr[j + 1])
            {
                double temp = sortedarr[j];
                sortedarr[j] = sortedarr[j + 1];
                sortedarr[j + 1] = temp;
            }
        }
    }

    double modeValue = sortedarr[0];
    int maxCount = 1;
    int currentCount = 1;
    
    for (int i = 1; i < modeSize; i++)
    {
        if (sortedarr[i] == sortedarr[i - 1])
        {
            currentCount++;
        }
        else
        {
            if (currentCount > maxCount)
            {
                maxCount = currentCount;
                modeValue = sortedarr[i - 1];
            }

            currentCount = 1;
        }
    }

    if (currentCount > maxCount)
    {
        maxCount = currentCount;
        modeValue = sortedarr[modeSize - 1];
    }
    
    delete[] sortedarr;
    return modeValue;
}

#endif // MODE_H