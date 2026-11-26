#ifndef ARM64MOBIUS_H
#define ARM64MOBIUS_H

#include <windows.h>

using ARM64MobiusFunction = long long(*)(long long);

struct ARM64MobiusModule
{
    HMODULE handle = nullptr;
    ARM64MobiusFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64MobiusModule()
    {
        handle = LoadMathModuleDll("__arm64_mobius.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64MobiusFunction>(GetProcAddress(handle, "__arm64_mobius"));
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

#endif // ARM64MOBIUS_H