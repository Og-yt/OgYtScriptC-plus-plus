#ifndef GODNS_H
#define GODNS_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_go_dns_sub_func(GOHOSTNAME hostName, GOTIMEOUTMS timeoutMs, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (hostName == NULL || timeoutMs == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using GODNS = GONETAPIRESULT(*)(GOHOSTNAME, GOTIMEOUTMS);
    GODNS goDNS = reinterpret_cast<GODNS>(GetProcAddress(dll, "GoDNS"));
    if (goDNS == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "GoDNS");
        return false;
    }

    if (goDNS(hostName, timeoutMs) != 0)
    {
        return false;
    }

    return true;
}

#endif // GODNS_H