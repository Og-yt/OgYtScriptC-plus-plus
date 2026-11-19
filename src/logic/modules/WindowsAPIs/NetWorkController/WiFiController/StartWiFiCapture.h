#ifndef STARTWIFICAPTURE_H
#define STARTWIFICAPTURE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_start_wifi_capture_sub_func(GOWIFICAPTURE device, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (device == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using STARTWIFICAPT = GOWIFICTRLAPIRESULT(*)(GOWIFICAPTURE);
    STARTWIFICAPT startWiFiCapture = reinterpret_cast<STARTWIFICAPT>(GetProcAddress(dll, "StartWiFiCapture"));
    if (startWiFiCapture == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "StartWiFiCapture");
        return false;
    }

    if (startWiFiCapture(device) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "StartWiFiCapture");
        return false;
    }

    return true;
}

#endif // STARTWIFICAPTURE_H