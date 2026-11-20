package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"

	"github.com/google/gopacket/pcap"
)

//export NewInactiveHandleSetBPFFilter
func NewInactiveHandleSetBPFFilter(cDeviceCode C.int, cExpr *C.char) C.int {
	expr := C.GoString(cExpr)
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disbled handle failed: %v", err)
	}
	defer inactive.CleanUp()

	handle, err := inactive.Activate()
	if err != nil {
		log.Fatalf("Enabled handle failed: %v", err)
	}
	defer handle.Close()

	if err := handle.SetBPFFilter(expr); err != nil {
		log.Fatalf("failed to BPF filter: %v", err)
	}

	return C.int(0)
}
