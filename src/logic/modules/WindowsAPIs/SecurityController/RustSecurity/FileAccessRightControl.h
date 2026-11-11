#ifndef FILEACCESSRIGHTCONTROL_H
#define FILEACCESSRIGHTCONTROL_H

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool FileAccessRightControl_sub_func(const std::wstring &path, const std::wstring &sid, uint32_t access_mask, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (path.empty() || path.size() > 32767 ||
        sid.empty() || sid.size() > 256 ||
        path.find(L'\0') != std::wstring::npos ||
        sid.find(L'\0') != std::wstring::npos ||
        access_mask == 0)
    {
        SecurityError::Rust::handle_file_access_right_control_received_ia(line_num, result_text, buffer);
        return false;
    }

    static const wchar_t dll_path[] = L"src\\logic\\modules\\WindowsAPIs\\SecurityController\\Rust\\target\\aarch64-pc-windows-msvc\\release\\ogyt_security.dll";
    HMODULE dll = LoadLibraryW(dll_path);
    if (dll == NULL)
    {
        SecurityError::Rust::handle_dll_load_failed(line_num, result_text, buffer);
        return false;
    }

    std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    using FileAccessRightControlFn = uint32_t (*)(
        const uint16_t *, size_t,
        const uint16_t *, size_t,
        uint32_t
    );

    auto set_access = reinterpret_cast<FileAccessRightControlFn>(GetProcAddress(dll, "FileAccessRightControl"));

    if (set_access == NULL)
    {
        SecurityError::Rust::handle_rust_invalid_not_dll_file(line_num, result_text, buffer, "FileAccessRightControl", "ogyt_security");
        return false;
    }

    const uint32_t error = set_access(
        reinterpret_cast<const uint16_t *>(path.data()),
        path.size(),
        reinterpret_cast<const uint16_t *>(sid.data()),
        sid.size(),
        access_mask
    );

    if (error != 0)
    {
        SecurityError::Rust::handle_security_rust_api_invalid_error(line_num, result_text, buffer, error, "FileAccessRightControl");
        return false;
    }

    return true;
}

#endif // FILEACCESSRIGHTCONTROL_H