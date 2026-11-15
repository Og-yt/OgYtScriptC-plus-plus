#ifndef COOKIENEW_H
#define COOKIENEW_H

#include <windows.h>
#include <memory>

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_cookie_new_sub_func(GOCOOKIENAME cookieName, GOCOOKIEVALUE value1, GOCOOKIEVALUE value2, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (cookieName == NULL || value1 == NULL || value2 == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOCOOKIEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using COOKIENEW = GONETAPIRESULT(*)(GOCOOKIENAME, GOCOOKIEVALUE, GOCOOKIEVALUE);
    COOKIENEW cookieNew = reinterpret_cast<COOKIENEW>(GetProcAddress(dll, "CookieNew"));
    if (cookieNew == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "CookieNew");
        return false;
    }

    if (cookieNew(cookieName, value1, value2) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "CookieNew");
        return false;
    }

    return true;
}

#endif // COOKIENEW_H