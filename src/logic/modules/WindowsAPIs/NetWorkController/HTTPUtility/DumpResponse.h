#ifndef DUMPRESPONSE_H
#define DUMPRESPONSE_H

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_dump_response_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GOHTTPUTILITYDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using DUMPRESPONSE = GONETAPIRESULT(*)();
    DUMPRESPONSE dumpResponse = reinterpret_cast<DUMPRESPONSE>(GetProcAddress(dll, "DumpRequest"));
    if (dumpResponse == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "DumpResponse");
        return false;
    }

    if (dumpResponse() != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "DumpResponse");
        return false;
    }

    return true;
}

#endif // DUMPRESPONSE_H