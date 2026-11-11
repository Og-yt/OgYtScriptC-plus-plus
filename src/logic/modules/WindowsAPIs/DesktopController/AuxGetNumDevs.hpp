#ifndef AUXGETNUMDEVS_HPP
#define AUXGETNUMDEVS_HPP

#include <windows.h>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_aux_get_num_devs_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    DESKTOP result = auxGetNumDevs();
    if (result == 0) // success
    {
        if (result == NULL)
        {
            result_text += "SUCCESS!!\n";
        }
        else
        {
            result_text += result;
        }
    }
    else
    {
        DesktopError::handle_desktop_invalid_error(line_num, result_text, buffer, result, "AuxGetNumDevs");
    }

    return false;
}

#endif // AUXGETNUMDEVS_HPP