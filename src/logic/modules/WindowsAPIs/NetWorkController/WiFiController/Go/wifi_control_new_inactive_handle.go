package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

func DeviceId(deviceCode int32) string {
	switch deviceCode {
	case 0:
		return "eth0"
	case 1:
		return "en0"
	case 2:
		return "wl"
	case 3:
		return "ww"
	case 4:
		return "on"
	case 5:
		return "sn"
	case 6:
		return "pbussn"
	case 7:
		return "xMAC-Addr"
	default:
		panic("identification error.")
	}
}

//export NewInactiveHandleSetSnaplen
func NewInactiveHandleSetSnaplen(cDeviceCode C.int, cByteCount C.int) C.int {
	deviceCode := int32(cDeviceCode)
	byteCount := int(cByteCount)
	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disabled handle failed: %v.", err)
	}
	defer inactive.CleanUp()

	if err := inactive.SetSnapLen(byteCount); err != nil {
		log.Fatal("SetSnapLen error: %v.", err)
	}

	return C.int(0)
}
