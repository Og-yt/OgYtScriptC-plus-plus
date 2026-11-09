#ifndef LOOKUPADDR_H
#define LOOKUPADDR_H

#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_lookup_addr_sub_func(GOIPADDR ipAddr, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (ipAddr == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GONETAPIRESULT result = LookupAddr(ipAddr);
    if (result == 0)
    {
        //
    }

    return false;
}

#endif // LOOKUPADDR_H