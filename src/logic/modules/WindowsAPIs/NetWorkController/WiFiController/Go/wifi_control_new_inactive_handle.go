package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

func DeviceId(device string, deviceCode int32) {
	if deviceCode == 0 {
		device = "eth0"
	} else if deviceCode == 1 {
		device = "en0"
	} else if deviceCode == 2 {
		device = "wl"
	} else if deviceCode == 3 {
		device = "ww"
	} else if deviceCode == 4 {
		device = "on"
	} else if deviceCode == 5 {
		device = "sn"
	} else if deviceCode == 6 {
		device = "pbussn"
	} else if deviceCode == 7 {
		device = "xMAC-Addr"
	} else {
		panic("identification error.")
	}
}

//export NewInactiveHandleSetSnaplen
func NewInactiveHandleSetSnaplen(cDeviceCode C.int, cByteCount C.int) C.int {
	deviceCode := int32(cDeviceCode)
	byteCount := int(cByteCount)
	device := ""

	DeviceId(device, deviceCode)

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
