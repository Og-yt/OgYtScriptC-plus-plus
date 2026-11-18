#ifndef LOOKUPENV_H
#define LOOKUPENV_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_lookup_env_sub_func(GOFILEKEY key1, GOFILEKEY key2, GOFILEVALUE value1, GOFILEVALUE value2, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using LOOKUPENV = GOFILEAPIRESULT(*)(GOFILEKEY, GOFILEKEY, GOFILEVALUE, GOFILEVALUE);
    LOOKUPENV lookupEnv = reinterpret_cast<LOOKUPENV>(GetProcAddress(dll, "LookupEnv"));
    if (lookupEnv == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "LookupEnv");
        return false;
    }

    if (lookupEnv(key1, key2, value1, value2) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "LookupEnv");
        return false;
    }

    return true;
}

#endif // LOOOKUPENV_H