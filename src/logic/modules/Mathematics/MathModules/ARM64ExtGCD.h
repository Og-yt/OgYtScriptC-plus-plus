#ifndef ARM64EXTGCD_H
#define ARM64EXTGCD_H

#include <windows.h>

using ARM64ExtGCDFunction = long long (*)(long long, long long, long long, long long);

struct ARM64ExtGCDModule
{
    HMODULE handle = nullptr;
    ARM64ExtGCDFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64ExtGCDModule()
    {
        handle = LoadMathModuleDll("__arm64_ext_gcd.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64ExtGCDFunction>(GetProcAddress(handle, "__arm64_ext_gcd"));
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

#endif // ARM64EXTGCD_H