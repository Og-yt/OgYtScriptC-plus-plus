#ifndef FINDALLDEVS_H
#define FINDALLDEVS_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_find_all_devs_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using FINDALLDEVS = GOWIFICTRLAPIRESULT(*)();
    FINDALLDEVS findAllDevs = reinterpret_cast<FINDALLDEVS>(GetProcAddress(dll, "FindAllDevs"));
    if (findAllDevs == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "FindAllDevs");
        return false;
    }

    if (findAllDevs() != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "FindAllDevs");
        return false;
    }

    return true;
}

#endif // FINDALLDEVS_H