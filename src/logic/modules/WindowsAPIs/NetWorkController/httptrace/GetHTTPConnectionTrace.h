#ifndef GETHTTPCONNECTIONTRACE_H
#define GETHTTPCONNECTIONTRACE_H

#include <windows.h>
#include <memory>

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_get_http_connection_trace_sub_func(GOMETHOD method, GOURL url, LINE line_num, MESSAGE result_text, BUFFER buffer)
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

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using GETHTTPCONCTT = GONETAPIRESULT(*)(GOMETHOD, GOURL);
    GETHTTPCONCTT getHTTPConctTrace = reinterpret_cast<GETHTTPCONCTT>(GetProcAddress(dll, "GetHTTPConnectionTrace"));
    if (getHTTPConctTrace == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "GetHTTPConnectionTrace");
        return false;
    }

    if (getHTTPConctTrace(method, url) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "GetHTTPConnectionTrace");
        return false;
    }

    return true;
}

#endif // GETHTTPCONNECTIONTRACE_H