#ifndef DETECTCONTENTTYPESELECT_H
#define DETECTCONTENTTYPESELECT_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_detect_content_type_select_sub_func(GODATA data, GOLENGTH length, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (data == NULL || length == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using DECTCONTTYPESELECT = GONETAPIRESULT(*)(GODATA, GOLENGTH);
    DECTCONTTYPESELECT dcts = reinterpret_cast<DECTCONTTYPESELECT>(GetProcAddress(dll, "DetectContentTypeSelect"));
    if (dcts == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "DetectContentTypeSelect");
        return false;
    }

    if (dcts(data, length) != 0)
    {
        return false;
    }

    return true;
}

#endif // DETECTCONTENTTYPESELECT_H