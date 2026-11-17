#ifndef FINDFIRSTVOLUMEW_HPP
#define FINDFIRSTVOLUMEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_find_first_volume_w_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    WCHAR szVolumeName[MAX_PATH] = {0};
    HANDLE hFind = FindFirstVolumeW(szVolumeName, ARRAYSIZE(szVolumeName));
    if (hFind == INVALID_HANDLE_VALUE)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "FindFirstVolumeW");
        return 1;
    }

    oss << "First Volume Found: " << szVolumeName << "\n";

    while (FindNextVolumeW(hFind, szVolumeName, ARRAYSIZE(szVolumeName)))
    {
        oss << "Next Volume Found: " << szVolumeName << "\n";
    }

    result_text += oss.str();

    FindVolumeClose(hFind);
    return true;
}

#endif // FINDFIRSTVOLUMEW_HPP