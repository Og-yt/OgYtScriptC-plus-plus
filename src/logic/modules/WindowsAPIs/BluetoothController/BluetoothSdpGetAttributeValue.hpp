#ifndef BLUETOOTHSDPGETATTRIBUTEVALUE_HPP
#define BLUETOOTHSDPGETATTRIBUTEVALUE_HPP

#include <windows.h>
#include <bluetoothapis.h>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_bluetooth_sdp_get_attribute_value_sub_func(LPBYTE pRecordStream, ULONG cbRecordLength, USHORT attrId, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    SDP_ELEMENT_DATA elementData = {};

    BLUETOOTH result = BluetoothSdpGetAttributeValue(pRecordStream, cbRecordLength, attrId, &elementData);
    if (result == ERROR_SUCCESS)
    {
        oss << "Successfully retrieved attribute 0x" << std::hex << attrId << "\n";

        switch (elementData.type)
        {
        case SDP_TYPE_UINT:
            oss << "Data Type: unsigned interger" << "\n";
            oss << "Value: " << elementData.data.uint16 << "\n";
            break;
        case SDP_TYPE_UUID:
            oss << "Data Type: UUID" << "\n";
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
        BluetoothError::handle_bluetooth_invalid_error(line_num, result_text, buffer, result, "BluetoothSqpGetAttributeValue");
    }

    result_text += oss.str();

    return true;
}

#endif // BLUETOOTHSDPGETATTRIBUTEVALUE_HPP