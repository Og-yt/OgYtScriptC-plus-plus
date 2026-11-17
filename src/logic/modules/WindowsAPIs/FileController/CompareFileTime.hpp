#ifndef COMPAREFILETIME_HPP
#define COMPAREFILETIME_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_compare_file_time_sub_func(FILEPATH filePath1, FILEPATH filePath2, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    WIN32_FILE_ATTRIBUTE_DATA attr1, attr2 = {0};

    if (!GetFileAttributesExW(filePath1, GetFileExInfoStandard, &attr1))
    {
        oss << L"Failed to get attributes for: " << filePath1 << "\n";
        return false;
    }

    if (!GetFileAttributesExW(filePath2, GetFileExInfoStandard, &attr2))
    {
        oss << L"Failed to get attributes for: " << filePath2 << "\n";
        return false;
    }

    FILECTRL4 result = CompareFileTime(&attr1.ftLastWriteTime, &attr2.ftLastWriteTime);
    if (result < 0)
    {
        oss << filePath1 << L" is older than " << filePath2 << "\n";
    }
    else if (result > 0)
    {
        oss << filePath1 << L" is newer than " << filePath2 << "\n";
    }
    else
    {
        oss << filePath1 << L" and" << filePath2 << L" have the exact same modification time.\n";
    }

    result_text += oss.str();
    return true;
}

#endif // COMPAREFILETIME_HPP