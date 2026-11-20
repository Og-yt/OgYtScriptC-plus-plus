package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

//export NewInactiveHandleEnabledHandle
func NewInactiveHandleEnabledHandle(cDeviceCode C.int) C.int {
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disbled handle error: %v", err)
	}

	handle, err := inactive.Activate()
	if err != nil {
		log.Fatal("Enabled handle failed: %v", err)
	}
	defer handle.Close()

	return C.int(0)
}
