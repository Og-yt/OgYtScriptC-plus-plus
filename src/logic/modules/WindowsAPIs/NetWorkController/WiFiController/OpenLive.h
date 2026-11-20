#ifndef OPENLIVE_H
#define OPENLIVE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_open_live_sub_func(GODEVICE device, GOSNAPLEN snaplen, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (device == NULL || snaplen == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using OPENLIVE = GOWIFICTRLAPIRESULT(*)(GODEVICE, GOSNAPLEN);
    OPENLIVE openLive = reinterpret_cast<OPENLIVE>(GetProcAddress(dll, "OpenLive"));
    if (openLive == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "OpenLive");
        return false;
    }

    if (openLive(device, snaplen) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "OpenLive");
        return false;
    }

    return true;
}

#endif // OPENLIVE_H