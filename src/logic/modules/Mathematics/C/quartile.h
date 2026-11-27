#ifndef QUARTILE_H
#define QUARTILE_H

#include <cmath>

struct Quartile
{
    double q1;
    double q2;
    double q3;
};

int __quartile_find_segment_median(int arr[INT_MAX], int start, int end)
{
    int segmentSize = end - start + 1;
    
    if (segmentSize % 2 != 0)
    {
        return arr[start + segmentSize / 2];
    }
    else
    {
        return (arr[start + (segmentSize / 2) - 1] + arr[start + segmentSize / 2]) / 2.0;
    }
}

Quartile __quartile(int arr[INT_MAX], int quSize)
{
    Quartile result = {0.0, 0.0, 0.0};

    if (quSize <= 0)
    {
        return result;
    }

    double* sortedarr = new double[quSize];
    for (int i = 0; i < quSize; i++)
    {
        sortedarr[i] = arr[i];
    }

    for (int i = 0; i < quSize - 1; i++)
    {
        for (int j = 0; j < quSize - i - 1; j++)
        {
            if (sortedarr[j] > sortedarr[j + 1])
            {
                double temp = sortedarr[j];
                sortedarr[j] = sortedarr[j + 1];
                sortedarr[j + 1] = temp;
            }
        }
    }

    result.q2 = __quartile_find_segment_median(reinterpret_cast<int*>(sortedarr), 0, quSize - 1);
    if (quSize % 2 == 0)
    {
        int mid = quSize / 2;

        result.q1 = __quartile_find_segment_median(reinterpret_cast<int*>(sortedarr), 0, mid - 1);
        result.q3 = __quartile_find_segment_median(reinterpret_cast<int*>(sortedarr), mid, quSize - 1);
    }
    else
    {
        int mid = quSize / 2;
        result.q1 = __quartile_find_segment_median(reinterpret_cast<int*>(sortedarr), 0, mid - 1);
        result.q3 = __quartile_find_segment_median(reinterpret_cast<int*>(sortedarr), mid + 1, quSize - 1);
    }
    
    delete[] sortedarr;
    return result;
}

#endif // QUARTILE_H