#ifndef GETDRIVETYPEW_HPP
#define GETDRIVETYPEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_drive_type_w_sub_func(FILEPATH filePath, LINE line, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;;
    FILECTRL4 type = GetDriveTypeW(filePath);

    oss << "Drive: -> " << filePath;

    switch (type)
    {
    case DRIVE_UNKNOWN:
        oss << "The drive type cannot be determined.\n";
        break;
    case DRIVE_NO_ROOT_DIR:
        oss << "The root path is invalid.\n";
        break;
    case DRIVE_REMOVABLE:
        oss << "Removable Drive (e.g., USB flash drive)\n";
        break;
    case DRIVE_FIXED:
        oss << "Remove (Network) Drive.\n";
        break;
    case DRIVE_CDROM:
        oss << "CD-ROM / Optical Drive.\n";
        break;
    case DRIVE_RAMDISK:
        oss << "RAM Disk.\n";
        break;
    default:
        oss << "Unknown type code (" << type << ")\n";
        break;
    }

    result_text += oss.str();
    return true;
}

#endif // GETDRIVETYPEW_HPP