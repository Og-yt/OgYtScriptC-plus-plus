#ifndef DUMPREQUESTOUT_H
#define DUMPREQUESTOUT_H

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_dump_request_out_sub_func(GOMETHOD method, GOURL url, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (method == NULL || url == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOHTTPUTILITYDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using DUMPREQUESTOUT = GONETAPIRESULT(*)(GOMETHOD, GOURL);
    DUMPREQUESTOUT dumpRequestOut = reinterpret_cast<DUMPREQUESTOUT>(GetProcAddress(dll, "DumpRequestOut"));
    if (dumpRequestOut == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "DumpRequestOut");
        return false;
    }

    if (dumpRequestOut(method, url) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "DumpRequestOut");
        return false;
    }

    return true;
}

#endif // DUMPREQUESTOUT_H