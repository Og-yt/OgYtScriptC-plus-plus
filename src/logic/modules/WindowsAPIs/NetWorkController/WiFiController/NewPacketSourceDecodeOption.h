#ifndef NEWPACKETSOURCEDECODEOPTION_H
#define NEWPACKETSOURCEDECODEOPTION_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_packet_source_decode_option_sub_func(GOFILE file, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using NEWPACKETSOURCEDECODEOPTION = GOWIFICTRLAPIRESULT(*)(GOFILE);
    NEWPACKETSOURCEDECODEOPTION newPacketSourceDecodeOption = reinterpret_cast<NEWPACKETSOURCEDECODEOPTION>(GetProcAddress(dll, "NewPacketSourceDecodeOption"));
    if (newPacketSourceDecodeOption == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewPacketSourceDecodeOption");
        return false;
    }

    if (newPacketSourceDecodeOption(file) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewPacketSourceDecodeOption");
        return false;
    }

    return true;
}

#endif // NEWPACKETSOURCEDECODEOPTION_H