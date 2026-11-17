#ifndef GETDISKFREESPACEEXW_HPP
#define GETDISKFREESPACEEXW_HPP

#define POWER1024_3 1024.0 * 1024.0 * 1024.0

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_disk_free_space_ex_w_sub_func(DIRNAME dirName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    ULARGE_INTEGER freeBytesAvailable;
    ULARGE_INTEGER totalBytes;
    ULARGE_INTEGER totalFreeBytes;

    if (GetDiskFreeSpaceExW(dirName, &freeBytesAvailable, &totalBytes, &totalFreeBytes))
    {
        double totalGB = (double)totalBytes.QuadPart / (POWER1024_3);
        double freeGB = (double)freeBytesAvailable.QuadPart / (POWER1024_3);

        oss << "Drive: " << dirName << "\n";
        oss << "Total Size: " << totalGB << " GB\n";
        oss << "Available Free: " << freeGB << " GB\n";
    }
    else
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetDiskFreeSpaceExW");
        return 1;
    }

    result_text += oss.str();
    return true;
}

#endif // GETDISKFREESPACEEXW_HPP