#ifndef DUMPREQUEST_H
#define DUMPREQUEST_H

#include <windows.h>
#include <memory>

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_dumo_request_sub_func(GOMETHOD method, GOHOSTNAME hostName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (method == NULL || hostName == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOHTTPUTILITYDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using DUMPREQUEST = GONETAPIRESULT(*)(GOMETHOD, GOHOSTNAME);
    DUMPREQUEST dumpRequest = reinterpret_cast<DUMPREQUEST>(GetProcAddress(dll, "DumpRequest"));
    if (dumpRequest == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "DumpRequest");
        return false;
    }

    if (dumpRequest(method, hostName) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "DumpRequest");
        return false;
    }

    return true;
}

#endif // DUMPREQUEST_H