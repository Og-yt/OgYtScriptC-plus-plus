#ifndef RUSTSECURITY_H
#define RUSTSECURITY_H

#pragma once

#include <memory>
#include <string>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

#include "RustSecurity/RustSecurityAPIConfig.h"

namespace RustSecurity
{
    inline bool GenerateTokenRust(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        return GenerateTokenRust_sub_func(line_num, result_text, buffer);
    }

    inline bool SecureCompareRust(const std::string &left, const std::string &right, bool &are_equal, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        return SecureCompareRust_sub_func(left, right, are_equal, line_num, result_text, buffer);
    }

    inline bool PrintFileAclRust(const std::wstring &path, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        return PrintFileAclRust_sub_func(path, line_num, result_text, buffer);
    }

    inline bool FileAccessRightControl(const std::wstring &path, const std::wstring &sid, uint32_t access_mask, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        return FileAccessRightControl_sub_func(path, sid, access_mask, line_num, result_text, buffer);
    }
}

#endif // RUSTSECURITY_H