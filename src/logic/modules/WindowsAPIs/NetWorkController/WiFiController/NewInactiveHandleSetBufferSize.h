#ifndef NEWINACTIVEHANDLESETBUFFERSIZE_H
#define NEWINACTIVEHANDLESETBUFFERSIZE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_set_buffer_size_sub_func(GODEVICECODE deviceCode, GOBUFFERSIZE bufferSize, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL || bufferSize == NULL)
    {
        return false;
    }
    else if (bufferSize < 1 || bufferSize > 1024)
    {
        result_text += "NewInactiveHandleSetBufferSize: BufferSize Error";
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWINACTIVEHANDLESETBUFFERSIZE = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOBUFFERSIZE);
    NEWINACTIVEHANDLESETBUFFERSIZE newInactiveHandleSetBufferSize = reinterpret_cast<NEWINACTIVEHANDLESETBUFFERSIZE>(GetProcAddress(dll, "NewInactiveHandleSetBufferSize"));
    if (newInactiveHandleSetBufferSize == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleSetBufferSize");
        return false;
    }

    if (newInactiveHandleSetBufferSize(deviceCode, bufferSize) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleSetBufferSize");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLESETBUFFERSIZE_H