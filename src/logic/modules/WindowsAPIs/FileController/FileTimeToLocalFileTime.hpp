#ifndef FILETIMETOLOCALFILETIME_HPP
#define FILETIMETOLOCALFILETIME_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_file_time_to_local_file_time_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    SYSTEMTIME utcSysTime;
    GetSystemTime(&utcSysTime);

    FILETIME utcFileTime;
    SystemTimeToFileTime(&utcSysTime, &utcFileTime);

    FILETIME localFileTime;

    if (FileTimeToLocalFileTime(&utcFileTime, &localFileTime))
    {
        SYSTEMTIME localSysTime;
        FileTimeToSystemTime(&localFileTime, &localSysTime);

        oss << "Successfully converted to local time!\n";
        oss << "Local Time:"
            << localSysTime.wYear << "-"
            << localSysTime.wMonth << "-"
            << localSysTime.wDay << "-"
            << localSysTime.wHour << "-"
            << localSysTime.wMinute << ":"
            << localSysTime.wSecond << "."
            << localSysTime.wMilliseconds << "\n";
    }
    else
    {
        DWORD err = GetLastError();
        FileError::handle_file_invalid_error(line_num, result_text, buffer, err, "FileTimeToLocalFileTime");
    }

    result_text += oss.str();
    return true;
}

#endif // FILETIMETOLOCALFILETIME_HPP