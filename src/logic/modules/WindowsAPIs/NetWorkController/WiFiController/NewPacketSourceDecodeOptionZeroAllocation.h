#ifndef NEWPACKETSOURCEDECODEOPTIONZEROALLOCATION_H
#define NEWPACKETSOURCEDECODEOPTIONZEROALLOCATION_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_packet_source_decode_option_zero_allocation_sub_func(GODEVICECODE deviceCode, GOSNAPLEN snapLen, GOPROMISCUOUS promicuous, GOTIMEOUT timeOut, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using NEWPACKETSOURCEDECODEOPTIONZEROALLOCATION = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOSNAPLEN, GOPROMISCUOUS, GOTIMEOUT);
    NEWPACKETSOURCEDECODEOPTIONZEROALLOCATION newPacketSourceDecodeOptionZeroAllocation = reinterpret_cast<NEWPACKETSOURCEDECODEOPTIONZEROALLOCATION>(GetProcAddress(dll, "NewPacketSourceDecodeOptionZeroAllocation"));
    if (newPacketSourceDecodeOptionZeroAllocation == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewPacketSourceDecodeOptionZeroAllocation");
        return false;
    }

    if (newPacketSourceDecodeOptionZeroAllocation(deviceCode, snapLen, promicuous, timeOut) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewPacketSourceDecodeOptionZeroAllocation");
        return false;
    }

    return true;
}

#endif // NEWPAKCETSOURCEDECODEOPTIONZEROALLOCATION_H