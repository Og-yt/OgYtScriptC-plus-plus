#ifndef EXPANDENV_H
#define EXPANDENV_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_expand_env_sub_func(GOFILEKEY1 key1, GOFILEKEY2 key2, GOFILEVALUE1 value1, GOFILEVALUE2 value2, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (key1 == NULL || key2 == NULL || value1 == NULL || value2 == NULL)
    {
        return false;
    }

    HMODULE dll = GoFileModuleImport(GOFILEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOFILEREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using EXPANDENV = GOFILEAPIRESULT(*)(GOFILEKEY1, GOFILEKEY2, GOFILEVALUE1, GOFILEVALUE2);
    EXPANDENV expandEnv = reinterpret_cast<EXPANDENV>(GetProcAddress(dll, "ExpandEnv"));
    if (expandEnv == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ExpandEnv");
        return false;
    }

    if (expandEnv(key1, key2, value1, value2) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ExpandEnv");
        return false;
    }

    return true;
}

#endif // EXPANDENV_H