#ifndef CHTIMES_H
#define CHTIMES_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_chtimes_sub_func(GOFILENAME fileName, GOFIY1 y1, GOFIMH1 mh1, GOFID1 d1, GOFIH1 h1, GOFIM1 m1, GOFIS1 s1, GOFINS1 ns1, GOFIY2 y2, GOFIMH2 mh2, GOFID2 d2, GOFIH2 h2, GOFIM2 m2, GOFIS2 s2, GOFINS2 ns2, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (fileName == NULL ||
        y1 == NULL || y2 == NULL ||
        mh1 == NULL || mh2 == NULL ||
        d1 == NULL || d2 == NULL ||
        h1 == NULL || h2 == NULL ||
        m1 == NULL || m2 == NULL ||
        s1 == NULL || s2 == NULL ||
        ns1 == NULL || ns2 == NULL)
    {
        return false;
    }

    HMODULE dll = GoFileModuleImport(GOFILEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOFILEREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using CHTIMES = GOFILEAPIRESULT(*)(
        GOFILENAME,
        GOFIY1, GOFIY2,
        GOFIMH1, GOFIMH2,
        GOFID1, GOFID2,
        GOFIH1, GOFIH2,
        GOFIM1, GOFIM2,
        GOFIS1, GOFIS2,
        GOFINS1, GOFINS2
    );
    CHTIMES chtimes = reinterpret_cast<CHTIMES>(GetProcAddress(dll, "Chtimes"));
    if (chtimes == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "Chtimes");
        return false;
    }

    if (chtimes(fileName, y1, y2, mh1, mh2, d1, d2, h1, h2, m1, m2, s1, s2, ns1, ns2) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "Chtimes");
        return false;
    }

    return true;
}

#endif // CHTIMES_H