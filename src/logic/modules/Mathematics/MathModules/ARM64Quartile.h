#ifndef ARM64QUARTILE_H
#define ARM64QUARTILE_H

#include <windows.h>

using ARM64QuartileFunction = double(*)(long long, long long);

struct ARM64QuartileModule
{
    HMODULE handle = nullptr;
    ARM64QuartileFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64QuartileModule()
    {
        handle = LoadMathModuleDll("__arm64_quartile.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64QuartileFunction>(GetProcAddress(handle, "__arm64_quartile"));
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

#endif // ARM64QUARTILE_H