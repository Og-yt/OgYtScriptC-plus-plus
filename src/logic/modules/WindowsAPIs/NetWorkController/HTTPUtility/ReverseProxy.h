#ifndef REVERSEPROXY_H
#define REVERSEPROXY_H

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_reverse_proxy_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GOHTTPUTILITYDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using REVERSEPROXY = GONETAPIRESULT(*)();
    REVERSEPROXY reverseProxy = reinterpret_cast<REVERSEPROXY>(GetProcAddress(dll, "ReverseProxy"));
    if (reverseProxy == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ReverseProxy");
        return false;
    }

    if (reverseProxy() != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ReverseProxy");
        return false;
    }

    return true;
}

#endif // REVERSEPROXY_H