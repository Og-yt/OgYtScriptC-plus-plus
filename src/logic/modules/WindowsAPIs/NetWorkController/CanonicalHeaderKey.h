#ifndef CANONICALHEADERKEY_H
#define CANONICALHEADERKEY_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_canonical_header_key_sub_func(GORAWKEY rawKey, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (rawKey == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using CANONICALHEADER = GONETAPIRESULT(*)(GORAWKEY);
    CANONICALHEADER canH = reinterpret_cast<CANONICALHEADER>(GetProcAddress(dll, "CanonicalHeaderKey"));
    if (canH == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "CanonicalHeaderKey");
        return false;
    }

    if (canH(rawKey) != 0)
    {
        return false;
    }

    return true;
}

#endif // CANONICALHEADERKEY_H