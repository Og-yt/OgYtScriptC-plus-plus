#ifndef PACKETNETWORKLAYERINSPECT_H
#define PACKETNETWORKLAYERINSPECT_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_network_layer_inspect_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using PACKETNETWORKLAYERINSPECT = GOWIFICTRLAPIRESULT(*)();
    PACKETNETWORKLAYERINSPECT packetNetworkLayerInspect = reinterpret_cast<PACKETNETWORKLAYERINSPECT>(GetProcAddress(dll, "PacketNetworkLayerInspect"));
    if (packetNetworkLayerInspect == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketNetworkLayerInspect");
        return false;
    }

    if (packetNetworkLayerInspect() != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketNetworkLayerInspect");
        return false;
    }

    return true;
}

#endif // PACKETNETWORKLAYERINSPECT_H