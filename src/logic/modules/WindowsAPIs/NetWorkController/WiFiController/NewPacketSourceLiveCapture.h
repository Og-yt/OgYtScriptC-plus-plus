#ifndef NEWPACKETSOURCELIVECAPTURE_H
#define NEWPACKETSOURCELIVECAPTURE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_packet_source_live_capture_sub_func(GODEVICECODE deviceCode, GOSNAPLEN snapLen, GOPROMISCUOUS promicuous, GOTIMEOUT timeOut, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL || snapLen == NULL || promicuous == NULL || timeOut == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWPACKETSOURCELIVECAPTURE = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOSNAPLEN, GOPROMISCUOUS, GOTIMEOUT);
    NEWPACKETSOURCELIVECAPTURE newPacketSourceLiveCapture = reinterpret_cast<NEWPACKETSOURCELIVECAPTURE>(GetProcAddress(dll, "NewPacketSourceLiveCapture"));
    if (newPacketSourceLiveCapture == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewPacketSourceLiveCapture");
        return false;
    }

    if (newPacketSourceLiveCapture(deviceCode, snapLen, promicuous, timeOut) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewPacketSourceLiveCapture");
        return false;
    }

    return true;
}

#endif // NEWPACKETSOURCELIVEPACKET_H