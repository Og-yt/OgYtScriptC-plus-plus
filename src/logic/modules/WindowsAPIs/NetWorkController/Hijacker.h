#ifndef HIJACKER_H
#define HIJACKER_H

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_hijacker_sub_func(GOPORT port, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (port == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using HIJACKER = GONETAPIRESULT(*)(GOPORT);
    HIJACKER hijacker = reinterpret_cast<HIJACKER>(GetProcAddress(dll, "Hijacker"));
    if (hijacker == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "Hijacker");
        return false;
    }

    if (hijacker(port) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "Hijacker");
        return false;
    }

    return true;
}

#endif // HIJACKER_H