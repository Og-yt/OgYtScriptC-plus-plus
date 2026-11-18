#ifndef GETWIFISTATS_H
#define GETWIFISTATS_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_get_wifi_stats_sub_func(PWIFISTATS stats, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (stats == nullptr)
    {
        result_text += ErrorLogic::build_msg(line_num, "Wi-Fi statistics output pointer is null.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using GETWIFISTATS = GOWIFICTRLAPIRESULT(*)(PWIFISTATS);
    GETWIFISTATS getWiFiStats = reinterpret_cast<GETWIFISTATS>(GetProcAddress(dll, "GetWiFiStats"));
    if (getWiFiStats == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, "GetWiFiStats() function not found in WiFiMonitor.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    if (getWiFiStats(stats) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "GetWiFiStats");
        return false;
    }

    return true;
}

#endif // GETWIFISTATS_H