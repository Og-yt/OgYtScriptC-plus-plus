#ifndef BLUETOOTHSDPGETELEMNTDATA_HPP
#define BLUETOOTHSDPGETELEMNTDATA_HPP

#include <windows.h>
#include <bluetoothapis.h>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_bluetooth_sdp_get_element_data_sub_func(LPBYTE pSdpStream, ULONG cbSdpStreamLength, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    SDP_ELEMENT_DATA elementData = {};

    BLUETOOTH result = BluetoothSdpGetElementData(pSdpStream, cbSdpStreamLength, &elementData);
    if (result == ERROR_SUCCESS)
    {
        switch (elementData.type)
        {
        case SDP_TYPE_UINT:
            oss << "Data Type: Unsigned Integer" << "\n";
            oss << "Value: " << elementData.data.uint16 << "\n";
            break;
        case SDP_TYPE_UUID:
            oss << "Data Type: UUID" << "\n";
            oss << "Value 1: " << elementData.data.uuid128.Data1 << "\n";
            oss << "Value 2: " << elementData.data.uuid128.Data2 << "\n";
            oss << "Value 3: " << elementData.data.uuid128.Data3 << "\n";
            oss << "Value 4: " << elementData.data.uuid128.Data4 << "\n";
            break;
        case SDP_TYPE_STRING:
            oss << "Data Type: String" << "\n";
            break;
        default:
            oss << "Data Type Code: " << elementData.type << "\n";
            break;
        }
    }
    else
    {
        BluetoothError::handle_bluetooth_invalid_error(line_num, result_text, buffer, result, "BluetoothSdpGetElementData");
    }

    result_text += oss.str();

    return true;
}

#endif // BLUETOOTHSDPGETELEMNTDATA_HPP