#ifndef HMODULEDELETER_HPP
#define HMODULEDELETER_HPP

#include <windows.h>
#include <type_traits>

struct HModuleDeleter
{
    void operator()(HMODULE hModule) const noexcept
    {
        if (hModule != NULL)
        {
            ::FreeLibrary(hModule);
        }
    }
};

#endif // HMODULEDELETER_HPP