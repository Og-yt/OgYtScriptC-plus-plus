#ifndef GETCOMPRESSEDFILESIZEW_HPP
#define GETCOMPRESSEDFILESIZEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_compressed_file_size_w_sub_func(LPCWSTR filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    DWORD highSize = 0;
    DWORD lowSize = GetCompressedFileSizeW(filePath, &highSize);

    if (lowSize == INVALID_FILE_SIZE)
    {
        DWORD err = GetLastError();

        if (err != NO_ERROR)
        {
            FileError::handle_file_invalid_error(line_num, result_text, buffer, err, "GetCompressedFileSizeW");
            return 1;
        }
    }
    else if (highSize == NULL)
    {
        return false;
    }

    ULONG64 compressedSize = ((ULONG64)highSize << 32) | lowSize;

    oss << "File: " << filePath << "\n";
    oss << "Actual Disk Size (Compressed): " << compressedSize << " bytes\n";

    result_text += oss.str();
    return true;
}

#endif // GETCOMPRESSEDFILESIZEW_HPP