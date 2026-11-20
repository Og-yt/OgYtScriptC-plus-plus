package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

//export NewInactiveHandleSetimmediateMode
func NewInactiveHandleSetimmediateMode(cDeviceCode C.int) C.int {
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disabled handle failed: %v", err)
	}
	defer inactive.CleanUp()

	if err := inactive.SetImmediateMode(true); err != nil {
		log.Fatal("SetImmediateMode error: %v", err)
	}

	return C.int(0)
}
