#ifndef ARM64COVARIANCE_H
#define ARM64COVARIANCE_H

#include <windows.h>

using ARM64CovarianceFunction = double (*)(long long, long long, long long);

struct ARM64CovarianceModule
{
    HMODULE handle = nullptr;
    ARM64CovarianceFunction function1 = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64CovarianceModule()
    {
        handle = LoadMathModuleDll("__arm64_covariance.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function1 = reinterpret_cast<ARM64CovarianceFunction>(GetProcAddress(handle, "__arm64_covariance"));
        if (function1 == nullptr)
        {
            error = GetLastError();
            if (error == ERROR_SUCCESS)
            {
                error = ERROR_PROC_NOT_FOUND;
            }

            FreeLibrary(handle);
            handle = nullptr;
        }
    }
};

#endif // ARM64COVARIANCE_H