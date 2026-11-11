#ifndef GENERATETOKENRUST_H
#define GENERATETOKENRUST_H

#include <windows.h>

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool GenerateTokenRust_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    using GenerateTokenFn = bool(*)(PUINT8, size_t);
    constexpr size_t token_bytes = 32;

    static const wchar_t dll_path[] = L"src\\logic\\modules\\WindowsAPIs\\SecurityController\\Rust\\target\\aarch64-pc-windows-msvc\\release\\ogyt_security.dll";

    HMODULE dll = LoadLibraryW(dll_path);
    if (dll == NULL)
    {
        SecurityError::Rust::handle_dll_load_failed(line_num, result_text, buffer);
        return false;
    }

    std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    auto generate_token = reinterpret_cast<GenerateTokenFn>(GetProcAddress(dll, "GenerateTokenRust"));
    if (generate_token == NULL)
    {
        SecurityError::Rust::handle_rust_invalid_not_dll_file(line_num, result_text, buffer, "GenerateTokenRust", "ogyt_security.dll");
        return false;
    }

    std::array<UINT8, token_bytes> random_bytes{};
    if (!generate_token(random_bytes.data(), random_bytes.size()))
    {
        SecurityError::Rust::handle_generate_token_rust_failed_error(line_num, result_text, buffer);
        return false;
    }

    static constexpr char hexdigits[] = "0123456789abcdef";
    std::string token;
    token.reserve(token_bytes * 2);

    for (UINT8 byte : random_bytes)
    {
        token.push_back(hexdigits[byte >> 4]);
        token.push_back(hexdigits[byte & 0x0f]);
    }

    result_text += token + "\n";
    return true;
}

#endif // GENERATETOKENRUST_H