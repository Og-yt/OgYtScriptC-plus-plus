#ifndef GOLOOKUPHOST_H
#define GOLOOKUPHOST_H

#include <windows.h>

#include "GonetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_lookup_host_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    //
}

#endif // GOLOOKUPHOST_H