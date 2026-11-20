package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

//export NewInactiveHandleSetTimeout
func NewInactiveHandleSetTimeout(cDeviceCode C.int) C.int {
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disbled handle failed: %v", err)
	}
	defer inactive.CleanUp()

	if err := inactive.SetTimeout(pcap.BlockForever); err != nil {
		log.Fatal("SetTimeout error: %v", err)
	}

	return C.int(0)
}
