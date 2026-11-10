#ifndef SECURECOMPARERUST_H
#define SECURECOMPARERUST_H

#include <windows.h>

#include <type_traits>
#include <memory>

#include <string>

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool SecureCompareRust_sub_func(const std::string &left,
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

    SecureCompareFn secure_compare = reinterpret_cast<SecureCompareFn>(GetProcAddress(dll, "SecureCompareRust"));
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

#endif // SECURECOMPARERUST_H