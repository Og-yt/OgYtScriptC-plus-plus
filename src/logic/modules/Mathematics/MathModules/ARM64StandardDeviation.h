#ifndef ARM64STANDARDDEVIATION_H
#define ARM64STANDARDDEVIATION_H

#include <windows.h>

using ARM64StandardDeviationFunction = double(*)(long long, long long);

struct ARM64StandardDeviationModule
{
    HMODULE handle = nullptr;
    ARM64StandardDeviationFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64StandardDeviationModule()
    {
        handle = LoadMathModuleDll("__arm64_standard_deviation.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64StandardDeviationFunction>(GetProcAddress(handle, "__arm64_standard_deviation"));
        if (function == nullptr)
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

#endif // ARM64STANDARDDEVIATION_H