#ifndef GETREQUEST_H
#define GETREQUEST_H

#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_request_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GONETWORK getRequest = (GONETWORK)GetProcAddress(dll, "GetRequest");
    if (getRequest == NULL)
    {
        result_text += "ERROR\n";
    }

    if (getRequest() != 0)
    {
        result_text += "ERROR\n";
    }

    return true;
}

#endif // GETREQUEST_H