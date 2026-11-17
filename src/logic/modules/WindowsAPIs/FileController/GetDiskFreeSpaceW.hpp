#ifndef GETDISKFREESPACEW_HPP
#define GETDISKFREESPACEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_disk_free_space_w_sub_func(DIRNAME dirName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    DWORD sectorPerCluster = 0;
    DWORD bytesPerSector = 0;
    DWORD freeClusters = 0;
    DWORD totalClusters = 0;

    if (GetDiskFreeSpaceW(
            dirName,
            &sectorPerCluster,
            &bytesPerSector,
            &freeClusters,
            &totalClusters))
    {
        ULONG64 totalBytes = (ULONG64)totalClusters * sectorPerCluster * bytesPerSector;
        ULONG64 freeBytes = (ULONG64)freeClusters * sectorPerCluster * bytesPerSector;

        double totalGB = (double)totalBytes / (1024.0 * 1024.0 * 1024.0);
        double freeGB = (double)freeBytes / (1024.0 * 1024.0 * 1024.0);

        oss << "Drive" << dirName << "\n";
        oss << "Sectors Per Cluster: " << sectorPerCluster << "\n";
        oss << "Bytes Per Sector: " << bytesPerSector << "\n";
        oss << "Total Size: " << totalGB << " GB (" << totalBytes << " bytes)\n";
        oss << "Free Space: " << freeGB << " GB (" << freeBytes << " bytes)\n";
    }
    else
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetDiskFreeSpaceW");
        return true;
    }

    result_text += oss.str();
    return true;
}

#endif // GETDISKFREESPACEW_HPP