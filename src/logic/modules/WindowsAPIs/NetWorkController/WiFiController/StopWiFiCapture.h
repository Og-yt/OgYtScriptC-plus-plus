#ifndef STOPWIFICAPTURE_H
#define STOPWIFICAPTURE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_stop_wifi_capture_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using STOPWIFICAPT = GOWIFICTRLAPIRESULT(*)();
    STOPWIFICAPT stopWiFiCapt = reinterpret_cast<STOPWIFICAPT>(GetProcAddress(dll, "StopWiFiCapture"));
    if (stopWiFiCapt == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "StopWiFiCapture");
        return false;
    }

    if (stopWiFiCapt() != NULL)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "StopWiFiCapture");
        return false;
    }

    return true;
}

#endif // STOPWIFICAPTURE_H