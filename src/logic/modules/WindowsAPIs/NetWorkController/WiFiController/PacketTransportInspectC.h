#ifndef PACKETTRANSPORTINSPECTC_H
#define PACKETTRANSPORTINSPECTC_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_transport_inspect_c_sub_func(GOTRASDATA data, GOLENGTH length, GOLINKTYPE linkType, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (data == NULL || length == NULL || linkType == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using PACKETTRANSPORTINSPECTC = GOWIFICTRLAPIRESULT(*)(GOTRASDATA, GOLENGTH, GOLINKTYPE);
    PACKETTRANSPORTINSPECTC packetTransportInspectC = reinterpret_cast<PACKETTRANSPORTINSPECTC>(GetProcAddress(dll, "PacketTransportInspectC"));
    if (packetTransportInspectC == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketTransportInspectC");
        return false;
    }

    if (packetTransportInspectC(data, length, linkType) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketTransportInspectC");
        return false;
    }

    return true;
}

#endif // PACKETTRANSPORTINSPECTC_H