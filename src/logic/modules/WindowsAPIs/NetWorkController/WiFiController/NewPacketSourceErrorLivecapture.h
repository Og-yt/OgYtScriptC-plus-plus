#ifndef NEWPACKETSOURCEERRORLIVECAPTURE_H
#define NEWPACKETSOURCEERRORLIVECAPTURE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_packet_source_error_live_capture_sub_func(GOFILE file, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (file == nil)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWPACKETSOURCEERRORLIVECAPTURE = GOWIFICTRLAPIRESULT(*)(GOFILE);
    NEWPACKETSOURCEERRORLIVECAPTURE newPacketSourceErrorLivecapture = reinterpret_cast<NEWPACKETSOURCEERRORLIVECAPTURE>(GetProcAddress(dll, "NewPacketSourceErrorLivecapture"));
    if (newPacketSourceErrorLivecapture == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewPacketSourceErrorLivecapture");
        return false;
    }

    if (newPacketSourceErrorLivecapture(file) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewPacketSourceErrorLivecapture");
        return false;
    }

    return true;
}

#endif // NEWPACKETSOURCEERRORLIVECAPTURE_H