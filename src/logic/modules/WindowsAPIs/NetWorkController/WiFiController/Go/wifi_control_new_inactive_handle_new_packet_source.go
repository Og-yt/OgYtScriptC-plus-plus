package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"

	"github.com/google/gopacket"
	"github.com/google/gopacket/pcap"
)

//export NewInactiveHandleNewPacketSource
func NewInactiveHandleNewPacketSource(cDeviceCode C.int, cExpr *C.char) C.int {
	expr := C.GoString(cExpr)
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)

	inactive, err := pcap.NewInactiveHandle(device)
	if err != nil {
		log.Fatal("create in disbled handle failed: %v", err)
	}

	handle, err := inactive.Activate()
	if err != nil {
		log.Fatalf("failed to Enabled handle: %v", err)
	}
	defer handle.Close()

	if err := handle.SetBPFFilter(expr); err != nil {
		log.Fatalf("failed to BPF filter setting: %v", err)
	}

	fmt.Printf("%s Capture State...\n", device)
	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())
	for packet := range packetSource.Packets() {
		fmt.Println(packet)
	}

	return C.int(0)
}
