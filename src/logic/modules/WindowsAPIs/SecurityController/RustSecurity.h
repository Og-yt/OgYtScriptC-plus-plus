#ifndef RUSTSECURITY_H
#define RUSTSECURITY_H

#pragma once

#include <windows.h>

#include <cstdint>
#include <iostream>
#include <string>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

namespace RustSecurity
{
    struct AclInfo
    {
        int32_t has_owner;
        int32_t has_dacl;
    };

    using GetFileAclFn = uint32_t (*)(
        const uint16_t*,
        size_t,
        AclInfo*
    );

    inline bool PrintFileAcl(const std::wstring &path, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        std::ostringstream oss;
        HMODULE dll = LoadLibraryW(L"ogyt_security.dll");

        if (!dll)
        {
            SecurityError::Rust::handle_dll_load_failed(line_num, result_text, buffer);
            return false;
        }

        auto getAcl = reinterpret_cast<GetFileAclFn>(
            GetProcAddress(dll, "ogyt_get_file_acl")
        );

        if (!getAcl)
        {
            result_text += "Function not found.\n";
            FreeLibrary(dll);

            return false;
        }

        AclInfo info{};
        uint32_t result = getAcl(
            reinterpret_cast<const uint16_t*>(path.data()),
            path.size(),
            &info
        );

        if (result == 0)
        {
            oss << "Owner SID present: " << info.has_owner << "\n";
            oss << "DACL present: " << info.has_dacl << "\n";
        }
        else
        {
            oss << "Win32 error: " << result << "\n";
        }

        FreeLibrary(dll);
    }
}

#endif // RUSTSECURITY_H