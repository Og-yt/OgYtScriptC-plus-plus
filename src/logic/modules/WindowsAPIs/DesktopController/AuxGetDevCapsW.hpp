#ifndef AUXGETDEVCAPSW_HPP
#define AUXGETDEVCAPSW_HPP

#include <windows.h>
#include <mmeapi.h>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_aux_get_dev_caps_w_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    UINT numDevs = auxGetNumDevs();
    if (numDevs == 0)
    {
        DesktopError::handle_no_auxiliary_audio_device_available(line_num, result_text, buffer);
        return false;
    }

    AUXCAPSW auxCaps;
    for (UINT i = 0; i < numDevs; ++i)
    {
        MMRESULT result = auxGetDevCapsW(i, &auxCaps, sizeof(AUXCAPSW));

        if (result == MMSYSERR_NOERROR)
        {
            oss << L"--- Device ID: " << i << L" ---\n";
            oss << L"  Product Name: " << auxCaps.szPname << L"\n";
            oss << L"  Manufacturer ID: " << auxCaps.wMid << L"\n";
            oss << L"  Product ID: " << auxCaps.wPid << L"\n";
            oss << L"  Driver Version: " << (auxCaps.vDriverVersion >> 8) << L"."
                << (auxCaps.vDriverVersion & 0xFF) << L"\n";
            oss << L"  Technology Type: " << auxCaps.wTechnology << L"\n\n";
        }
        else
        {
            DesktopError::handle_desktop_invalid_error(line_num, result_text, buffer, result, "AuxGetDevCapsW");
        }
    }

    result_text += oss.str();

    return true;
}

#endif // AUXGETDEVCAPSW_HPP