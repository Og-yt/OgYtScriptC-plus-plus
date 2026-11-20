package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
	"github.com/google/gopacket/pcap"
)

//export NewPacketSourceDecodeOption
func NewPacketSourceDecodeOption(cFile *C.char) C.int {
	file := C.GoString(cFile)

	handle, err := pcap.OpenOffline(file)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())

	packetSource.NoCopy = true
	packetSource.Lazy = true

	for packet := range packetSource.Packets() {
		if ipLayer := packet.Layer(layers.LayerTypeIPv4); ipLayer != nil {
			ip := ipLayer.(*layers.IPv4)
			fmt.Printf("%s -> %s\n", ip.SrcIP, ip.DstIP)
		}
	}

	return C.int(0)
}
