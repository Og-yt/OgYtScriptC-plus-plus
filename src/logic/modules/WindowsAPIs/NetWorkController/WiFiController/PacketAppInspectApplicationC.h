#ifndef PACKETAPPINSPECTAPPLICATIONC_H
#define PACKETAPPINSPECTAPPLICATIONC_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_app_inspect_application_c_sub_func(GOTRASDATA data, GOLENGTH length, GOLINKTYPE linkType, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using PACKETAPPINSPECTAPPLICATIONC = GOWIFICTRLAPIRESULT(*)(GOTRASDATA, GOLENGTH, GOLINKTYPE);
    PACKETAPPINSPECTAPPLICATIONC packetAppInspectApplicationC = reinterpret_cast<PACKETAPPINSPECTAPPLICATIONC>(GetProcAddress(dll, "PacketAppInspectApplicationC"));
    if (packetAppInspectApplicationC == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketAppInspectApplicationC");
        return false;
    }

    if (packetAppInspectApplicationC(data, length, linkType) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketAppInspectApplicationC");
        return false;
    }

    return true;
}

#endif // PACKETAPPINSPECTAPPLICATIONC_H