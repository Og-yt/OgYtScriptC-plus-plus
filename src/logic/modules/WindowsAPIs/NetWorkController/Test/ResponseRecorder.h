#ifndef RESPINSERECORDER_H
#define RESPONSERECORDER_H

#include <windows.h>
#include <memory>

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_response_recorder_sub_func(GOMETHOD method, GOURL url, GOCONTENTTYPE contentType, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (method == NULL || url == NULL || contentType == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOTESTDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using RESPONSERECORDER = GONETAPIRESULT(*)(GOMETHOD, GOURL, GOCONTENTTYPE);
    RESPONSERECORDER responseRecorder = reinterpret_cast<RESPONSERECORDER>(GetProcAddress(dll, "responseRecorder"));
    if (responseRecorder == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ResponseRecorder");
        return false;
    }

    if (responseRecorder(method, url, contentType))
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ResponseRecorder");
        return false;
    }

    return true;
}

#endif // RESPONSERECORDER_H