#ifndef DETECTCONTENTTYPE_H
#define DETECTCONTENTTYPE_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_detect_content_type_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using DECTCONTTYPE = GONETAPIRESULT(*)();
    DECTCONTTYPE decConType = reinterpret_cast<DECTCONTTYPE>(GetProcAddress(dll, "DetectContentType"));
    if (decConType == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "DectContentType");
        return false;
    }

    if (decConType() != 0)
    {
        return false;
    }

    return true;
}

#endif // DETECTCONTENTYPE_H