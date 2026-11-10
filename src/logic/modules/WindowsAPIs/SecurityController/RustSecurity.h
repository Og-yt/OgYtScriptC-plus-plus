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

namespace RustSecurity
{
    struct AclInfo
    {
        int32_t has_owner;
        int32_t has_dacl;
    };

    using GetFileAclFn = uint32_t (*)(const uint16_t *, size_t, AclInfo *);
    using SecureCompareFn = bool (*)(const uint8_t *, const uint8_t *, size_t);

    inline bool SecureCompareRust(const std::string &left,
                                  const std::string &right,
                                  bool &are_equal,
                                  LINE line_num,
                                  MESSAGE result_text,
                                  BUFFER buffer)
    {
        if (left.size() != right.size())
        {
            are_equal = false;
            return true;
        }

        static const wchar_t dll_path[] = L"src\\logic\\modules\\WindowsAPIs\\SecurityController\\Rust\\target\\aarch64-pc-windows-msvc\\release\\ogyt_security.dll";
        HMODULE dll = LoadLibraryW(dll_path);
        if (dll == nullptr)
        {
            SecurityError::Rust::handle_dll_load_failed(line_num, result_text, buffer);
            return false;
        }
        std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

        SecureCompareFn secure_compare = reinterpret_cast<SecureCompareFn>(
            GetProcAddress(dll, "SecureCompareRust"));
        if (secure_compare == nullptr)
        {
            result_text += ErrorLogic::build_msg(line_num, "SecureCompareRust function not found in ogyt_security.dll.\n");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }

        are_equal = secure_compare(
            reinterpret_cast<const uint8_t *>(left.data()),
            reinterpret_cast<const uint8_t *>(right.data()),
            left.size());
        return true;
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