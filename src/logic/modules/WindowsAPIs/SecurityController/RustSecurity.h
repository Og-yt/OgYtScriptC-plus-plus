#ifndef RUSTSECURITY_H
#define RUSTSECURITY_H

#pragma once

#include <windows.h>

#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

#include "RustSecurity/SecureCompareRust.h"

namespace RustSecurity
{
    inline bool SecureCompareRust(const std::string &left,
                                  const std::string &right,
                                  bool &are_equal,
                                  LINE line_num,
                                  MESSAGE result_text,
                                  BUFFER buffer)
    {
        return SecureCompareRust_sub_func(left, right, are_equal, line_num, result_text, buffer);
    }

    inline bool PrintFileAcl(const std::wstring &path, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        if (path.empty() || path.size() > 32767 || path.find(L'\0') != std::wstring::npos)
        {
            result_text += ErrorLogic::build_msg(line_num, "GetFileAcl received an invalid path.\n");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }

        static const wchar_t dll_path[] = L"src\\logic\\modules\\WindowsAPIs\\SecurityController\\Rust\\target\\aarch64-pc-windows-msvc\\release\\ogyt_security.dll";
        HMODULE dll = LoadLibraryW(dll_path);
        if (!dll)
        {
            SecurityError::Rust::handle_dll_load_failed(line_num, result_text, buffer);
            return false;
        }
        std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

        GetFileAclFn get_acl = reinterpret_cast<GetFileAclFn>(GetProcAddress(dll, "ogyt_get_file_acl"));
        if (get_acl == nullptr)
        {
            result_text += ErrorLogic::build_msg(line_num, "ogyt_get_file_acl function not found in ogyt_security.dll.\n");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }

        AclInfo info{};
        const uint32_t result = get_acl(reinterpret_cast<const uint16_t *>(path.data()), path.size(), &info);
        if (result != ERROR_SUCCESS)
        {
            result_text += ErrorLogic::build_msg(line_num, "GetFileAcl failed with Windows error " + std::to_string(result) + ".\n");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }

        result_text += ErrorLogic::build_msg(line_num, "Owner SID present: " + std::string(info.has_owner != 0 ? "Yes\n" : "No\n") + "DACL present: " + (info.has_dacl != 0 ? "Yes\n" : "No\n"));
        return true;
    }
}

#endif // RUSTSECURITY_H