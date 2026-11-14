#ifndef DETECTCONTENTTYPESELECT_H
#define DETECTCONTENTTYPESELECT_H

#include <windows.h>

#include <cstdlib>
#include <memory>
#include <string>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_detect_content_type_select_sub_func(GODATA data, GOLENGTH length, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (length < 0 || (data == NULL && length > 0))
    {
        result_text += ErrorLogic::build_msg(line_num, "Invalid data or content length.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using DECTCONTTYPESELECT = char *(*)(GODATA, GOLENGTH);
    DECTCONTTYPESELECT dcts = reinterpret_cast<DECTCONTTYPESELECT>(GetProcAddress(dll, "DetectContentTypeSelect"));
    if (dcts == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "DetectContentTypeSelect");
        return false;
    }

    std::unique_ptr<char, decltype(&std::free)> content_type(dcts(data, length), &std::free);
    if (!content_type)
    {
        result_text += ErrorLogic::build_msg(line_num, "DetectContentTypeSelect failed.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    result_text += "Detected Content-Type: ";
    result_text += content_type.get();
    result_text += '\n';
    return true;
}

#endif // DETECTCONTENTTYPESELECT_H