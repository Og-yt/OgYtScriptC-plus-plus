#ifndef NEWPACKETSOURCEPACKET_H
#define NEWPACKETSOURCEPACKET_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_packet_source_packet_sub_func(GODEVICECODE deviceCode, GOSNAPLEN snapLen, GOPROMISCUOUS promiscuous, GOTIMEOUT timeOut, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL || snapLen == NULL || promiscuous == NULL || timeOut == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWPACKETSOURCEPACKET = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOSNAPLEN, GOPROMISCUOUS, GOTIMEOUT);
    NEWPACKETSOURCEPACKET newPacketSourcePacket = reinterpret_cast<NEWPACKETSOURCEPACKET>(GetProcAddress(dll, "NewPacketSourcePacket"));
    if (newPacketSourcePacket == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewPacketSourcePacket");
        return false;
    }

    if (newPacketSourcePacket(deviceCode, snapLen, promiscuous, timeOut) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewPacketSourcePacket");
        return false;
    }

    return true;
}

#endif // NEWPACKETSOURCEPACKET_H