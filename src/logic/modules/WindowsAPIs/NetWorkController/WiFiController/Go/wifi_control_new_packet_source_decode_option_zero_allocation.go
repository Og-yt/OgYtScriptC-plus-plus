package main

/*
#include <stdlib.h>
#include <stdbool.h>

*/
import "C"
import (
	"errors"
	"fmt"
	"io"
	"log"
	"time"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
	"github.com/google/gopacket/pcap"
)

//export NewPacketSourceDecodeOptionZeroAllocation
func NewPacketSourceDecodeOptionZeroAllocation(cDeviceCode C.int, cSnapLen C.int, cPromisc C.bool, cTimeOut C.int) C.int {
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)
	snapLen := int32(cSnapLen)
	promisc := bool(cPromisc)
	timeOut := time.Duration(cTimeOut) * time.Second

	handle, err := pcap.OpenLive(device, snapLen, promisc, timeOut)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	if err := handle.SetBPFFilter("tcp or udp"); err != nil {
		log.Fatal(err)
	}

	var (
		eth     layers.Ethernet
		ip4     layers.IPv4
		ip6     layers.IPv6
		tcp     layers.TCP
		udp     layers.UDP
		payload gopacket.Payload
	)

	parser := gopacket.NewDecodingLayerParser(
		layers.LayerTypeEthernet,
		&eth,
		&ip4,
		&ip6,
		&tcp,
		&udp,
		&payload,
	)
	parser.IgnoreUnsupported = true
	decodedLayers := make([]gopacket.LayerType, 0, 10)

	for {
		data, _, err := handle.ZeroCopyReadPacketData()
		if errors.Is(err, io.EOF) {
			break
		}
		if err != nil {
			continue
		}

		if err := parser.DecodeLayers(data, &decodedLayers); err != nil {
			continue
		}

		for _, typ := range decodedLayers {
			switch typ {
			case layers.LayerTypeIPv4:
				_ = ip4.SrcIP
				_ = ip4.DstIP

			case layers.LayerTypeTCP:
				_ = tcp.SrcPort
				_ = tcp.DstPort

			case layers.LayerTypeUDP:
				_ = udp.SrcPort
				_ = udp.DstPort
			}
		}

		fmt.Printf("Decoded layers: %v\n", decodedLayers)
	}

	return C.int(0)
}
