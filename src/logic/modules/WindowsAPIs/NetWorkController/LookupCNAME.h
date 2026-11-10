#ifndef LOOKUPCNAME_H
#define LOOKUPCNAME_H

#include <memory>
#include <type_traits>
#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_lookup_cname_sub_func(GOHOSTNAME hostName, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    using LOOKUPCNAME = GONETAPIRESULT(*)(GOHOSTNAME);
    LOOKUPCNAME lookup_cname = reinterpret_cast<LOOKUPCNAME>(GetProcAddress(dll, "LookupCNAME"));
    if (lookup_cname == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "LookupCNAME");
        return false;
    }

    return true;
}

#endif // LOOKUPCNAME_H