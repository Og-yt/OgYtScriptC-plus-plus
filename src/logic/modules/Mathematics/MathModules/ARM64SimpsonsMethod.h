#ifndef ARM64SIMPSONSMETHOD_H
#define ARM64SIMPSONSMETHOD_H

#include <windows.h>

using ARM64SimpsonsMethodFunction = double(*)(long long, long long, long long);

struct ARM64SimpsonsMethodModule
{
    HMODULE handle = nullptr;
    ARM64SimpsonsMethodFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64SimpsonsMethodModule()
    {
        handle = LoadMathModuleDll("__arm64_simpsons_method.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64SimpsonsMethodFunction>(GetProcAddress(handle, "__arm64_simpsons_method"));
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

#endif // ARM64SIMPSONSMETHOD_H