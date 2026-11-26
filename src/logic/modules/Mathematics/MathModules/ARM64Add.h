#ifndef ARM64ADD_H
#define ARM64ADD_H

#include <windows.h>

using ARM64AddFunction = double (*)(long long, long long);

struct ARM64AddModule
{
    HMODULE handle = nullptr;
    ARM64AddFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64AddModule()
    {
        handle = LoadMathModuleDll("__arm64_add.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64AddFunction>(GetProcAddress(handle, "__arm64_add"));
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

#endif // ARM64ADD_H