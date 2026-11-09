package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"encoding/json"
	"net"
)

type networkInterfaceInfo struct {
	Index        int      `json:"index"`
	Name         string   `json:"name"`
	HardwareAddr string   `json:"hardware_address"`
	Flags        string   `json:"flags"`
	IsUp         bool     `json:"is_up"`
	MTU          int      `json:"mtu"`
	Addresses    []string `json:"addresses"`
}

type wifiInterfaceInfo struct {
	GUID        string `json:"guid"`
	Description string `json:"description"`
	State       string `json:"state"`
}

//export GetNetworkInterfaces
func GetNetworkInterfaces(outData **C.uchar, outLen *C.size_t) C.int {
	if outData == nil || outLen == nil {
		return -1
	}
	*outData = nil
	*outLen = 0

	interfaces, err := net.Interfaces()
	if err != nil {
		return -1
	}

	result := make([]networkInterfaceInfo, 0, len(interfaces))
	for _, iface := range interfaces {
		addresses, err := iface.Addrs()
		if err != nil {
			return -1
		}

		addressStrings := make([]string, 0, len(addresses))
		for _, address := range addresses {
			addressStrings = append(addressStrings, address.String())
		}

		result = append(result, networkInterfaceInfo{
			Index:        iface.Index,
			Name:         iface.Name,
			HardwareAddr: iface.HardwareAddr.String(),
			Flags:        iface.Flags.String(),
			IsUp:         iface.Flags&net.FlagUp != 0,
			MTU:          iface.MTU,
			Addresses:    addressStrings,
		})
	}

	return writeJSONResponse(result, outData, outLen)
}

//export GetWiFiInterfaces
func GetWiFiInterfaces(outData **C.uchar, outLen *C.size_t) C.int {
	if outData == nil || outLen == nil {
		return -1
	}
	*outData = nil
	*outLen = 0

	interfaces, err := enumerateWiFiInterfaces()
	if err != nil {
		return -1
	}

	return writeJSONResponse(interfaces, outData, outLen)
}

func writeJSONResponse(value interface{}, outData **C.uchar, outLen *C.size_t) C.int {
	if outData == nil || outLen == nil {
		return -1
	}

	*outData = nil
	*outLen = 0

	body, err := json.MarshalIndent(value, "", "  ")
	if err != nil {
		return -1
	}

	body = append(body, '\n')
	response := C.CBytes(body)
	if response == nil {
		return -1
	}

	*outData = (*C.uchar)(response)
	*outLen = C.size_t(len(body))
	return 0
}
