#ifndef LOOKUPHOST_H
#define LOOKUPHOST_H

#include <windows.h>

#include <memory>
#include <type_traits>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_lookup_host_sub_func(GOHOSTNAME hostName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (hostName == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    using LOOKUPHOST = GONETAPIRESULT(*)(GOHOSTNAME);
    LOOKUPHOST lookup_host = reinterpret_cast<LOOKUPHOST>(GetProcAddress(dll, "LookupHost"));
    if (lookup_host)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "LookupHost");
        return false;
    }

    return true;
}

#endif // LOOKUPHOST_H