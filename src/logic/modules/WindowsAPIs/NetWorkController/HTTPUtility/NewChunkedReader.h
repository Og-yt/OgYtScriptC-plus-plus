#ifndef NEWCHUNKEDREADER_H
#define NEWCHUNKEDREADER_H

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline PCHAR handle_new_chunked_reader_sub_func(GODATA data, GOLENGTH length, GOOUTLEN outLen, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (data == NULL || length == NULL || outLen == NULL)
    {
        return 0;
    }

    HMODULE dll = GoModuleImport(GOHTTPUTILITYDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return 0;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using NEWCHUNKEDREADER = GONETAPIRESULT(*)(GODATA, GOLENGTH, GOOUTLEN);
    NEWCHUNKEDREADER newChunkedReader = reinterpret_cast<NEWCHUNKEDREADER>(GetProcAddress(dll, "NewChunkedReader"));
    if (newChunkedReader == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewChunkedReader");
        return 0;
    }

    if (newChunkedReader(data, length, outLen) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewChunkedReader");
        return 0;
    }

    return 0;
}

#endif // NEWCHUNKEDREADER_H