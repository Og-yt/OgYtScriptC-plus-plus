#ifndef OPENOFFLINE_H
#define OPENOFFLINE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_open_offline_sub_func(GOFILE file, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (file == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using OPENOFFLINE = GOWIFICTRLAPIRESULT(*)(GOFILE);
    OPENOFFLINE openOffline = reinterpret_cast<OPENOFFLINE>(GetProcAddress(dll, "OpenOffline"));
    if (openOffline == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "OpenOffline");
        return false;
    }

    if (openOffline(file) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "OpenOffline");
        return false;
    }

    return true;
}

#endif // OPENOFFLINE_H