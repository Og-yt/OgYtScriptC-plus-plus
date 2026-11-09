#ifndef LOOKUPADDR_H
#define LOOKUPADDR_H

#include <memory>
#include <type_traits>
#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_lookup_addr_sub_func(GOIPADDR ipAddr, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (ipAddr == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }
    std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    using LOOKUPADDRFN = GONETAPIRESULT (*)(GOIPADDR);
    LOOKUPADDRFN lookup_addr = reinterpret_cast<LOOKUPADDRFN>(GetProcAddress(dll, "LookupAddr"));
    if (lookup_addr == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, "LookupAddr function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    return lookup_addr(ipAddr) == 0;
}

#endif // LOOKUPADDR_H