#ifndef WITHCLIENTTRACE_H
#define WITHCLIENTTRACE_H

#include <windows.h>
#include <memory>

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_with_client_trace_sub_func(GOMETHOD method, GOURL url, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (method == NULL || url == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOHTTPTRACEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using WITHCLIENTTRACE = GONETAPIRESULT(*)(GOMETHOD, GOURL);
    WITHCLIENTTRACE withClientTrace = reinterpret_cast<WITHCLIENTTRACE>(GetProcAddress(dll, "WithClientTrace"));
    if (withClientTrace == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "WithClientTrace");
        return false;
    }

    if (withClientTrace(method, url) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "WithClientTrace");
        return false;
    }

    return true;
}

#endif // WITHCLIENTTRACE_H