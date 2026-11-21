package main

/*
#include <stdlib.h>
#include <stdbool.h>
*/
import "C"
import (
	"fmt"
	"log"
	"time"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
	"github.com/google/gopacket/pcap"
)

//export NewPacketSourcePacket
func NewPacketSourcePacket(cDeviceCode C.int, cSnapLen C.int, cPromiscuous C.bool, cTimeOut C.int) C.int {
	deviceCode := int32(cDeviceCode)
	snapLen := int32(cSnapLen)
	promiscuous := bool(cPromiscuous)
	timeOut := time.Duration(cTimeOut) * time.Second

	device := DeviceId(deviceCode)
	handle, err := pcap.OpenLive(device, snapLen, promiscuous, timeOut)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	if err := handle.SetBPFFilter("tcp"); err != nil {
		log.Fatal(err)
	}

	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())
	for packet := range packetSource.Packets() {
		ipLayer := packet.Layer(layers.LayerTypeIPv4)
		tcpLayer := packet.Layer(layers.LayerTypeTCP)

		if ipLayer != nil && tcpLayer != nil {
			ip, _ := ipLayer.(*layers.IPv4)
			tcp, _ := tcpLayer.(*layers.TCP)

			fmt.Printf("TCP packet: %s:%d -> %s:%d\n", ip.SrcIP, tcp.SrcPort, ip.DstIP, tcp.DstPort)
		}
	}

	return C.int(0)
}
