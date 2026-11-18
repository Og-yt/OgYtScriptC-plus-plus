#ifndef CREATETEMP_H
#define CREATETEMP_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_create_temp_sub_func(GOFILENAME fileName, GOFILECONTENT content, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (fileName == NULL || content == NULL)
    {
        return false;
    }

    HMODULE dll = GoFileModuleImport(GOFILEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOFILEREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using CREATETEMP = GOFILEAPIRESULT(*)(GOFILENAME, GOFILECONTENT);
    CREATETEMP createTemp = reinterpret_cast<CREATETEMP>(GetProcAddress(dll, "CreateTemp"));
    if (createTemp == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "CreateTemp");
        return false;
    }

    if (createTemp(fileName, content) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "CreateTemp");
        return false;
    }

    return true;
}

#endif // CREATETEMP_H