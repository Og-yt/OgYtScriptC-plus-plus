package main

/*
#include <stdlib.h>
#include <stdbool.h>
typedef bool GoBool;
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

//export NewPacketSourceLiveCapture
func NewPacketSourceLiveCapture(cDeviceCode C.int, cSnapshotlen C.int, cPromiscuous C.bool, cTimeOut C.int) C.int {
	deviceCode := int32(cDeviceCode)
	snapshotLen := int32(cSnapshotlen)
	promiscuous := bool(C.GoBool(cPromiscuous))
	timeOut := time.Duration(cTimeOut) * time.Second
	device := DeviceId(deviceCode)

	handle, err := pcap.OpenLive(device, snapshotLen, promiscuous, timeOut)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	if err := handle.SetBPFFilter("tcp and port 80"); err != nil {
		log.Fatal(err)
	}

	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())

	for packet := range packetSource.Packets() {
		if ipLayer := packet.Layer(layers.LayerTypeIPv4); ipLayer != nil {
			ip, _ := ipLayer.(*layers.IPv4)
			fmt.Printf("SrcIP: %s -> DstIP: %s\n", ip.SrcIP, ip.DstIP)
		}

		if tcpLayer := packet.Layer(layers.LayerTypeTCP); tcpLayer != nil {
			tcp, _ := tcpLayer.(*layers.TCP)
			fmt.Printf("SrcPort: %d -> DstPort: %d\n", tcp.SrcPort, tcp.DstPort)

			if len(tcp.Payload) > 0 {
				fmt.Printf("Payload: %s\n", string(tcp.Payload))
			}
		}

		fmt.Println("---")
	}

	return C.int(0)
}
