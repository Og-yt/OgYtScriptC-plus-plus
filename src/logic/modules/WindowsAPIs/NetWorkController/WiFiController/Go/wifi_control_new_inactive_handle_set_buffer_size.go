package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

//export NewInactiveHandleSetBufferSize
func NewInactiveHandleSetBufferSize(cDeviceCode C.int, cBufferSize C.int) C.int {
	deviceCode := int32(cDeviceCode)
	bufferSize := int(cBufferSize)

	if bufferSize < 1 || bufferSize > 1024 {
		panic("buffer size overflow.")
	}

	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disabled handle failed: %v", err)
	}

	if err := inactive.SetBufferSize(bufferSize * 1024 * 1024); err != nil {
		log.Fatal("SetBufferSize error: %v", err)
	}

	return C.int(0)
}
