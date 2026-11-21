package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"encoding/hex"
	"fmt"
	"log"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

//export NewPacketSourceDecodeOptionByte
func NewPacketSourceDecodeOptionByte(cEthernet *C.char, cIPv4 *C.char, cUDP *C.char, cMessage *C.char) C.int {
	Ethernet := C.GoString(cEthernet)
	IPv4 := C.GoString(cIPv4)
	UDP := C.GoString(cUDP)
	message := C.GoString(cMessage)

	var ethernetBytes [14]byte
	var ipv4Bytes [20]byte
	var udpBytes [8]byte

	copy(ethernetBytes[:], []byte(Ethernet))
	copy(ipv4Bytes[:], []byte(IPv4))
	copy(udpBytes[:], []byte(UDP))

	rawHex := append(append(append(ethernetBytes[:], ipv4Bytes[:]...), udpBytes[:]...), []byte(message)...)
	rawBytes, err := hex.DecodeString(string(rawHex))
	if err != nil {
		log.Fatal(err)
	}

	opts := gopacket.DecodeOptions{
		Lazy:   true,
		NoCopy: true,
	}

	packet := gopacket.NewPacket(rawBytes, layers.LayerTypeEthernet, opts)

	if errLayer := packet.ErrorLayer(); errLayer != nil {
		log.Printf("Decode error: %v\n", errLayer.Error())
	}

	if udpLayer := packet.Layer(layers.LayerTypeUDP); udpLayer != nil {
		udp := udpLayer.(*layers.UDP)

		fmt.Printf("UDP Port: %d -> %d\n", udp.SrcPort, udp.DstPort)
		fmt.Printf("Payload: %s\n", string(udp.Payload))
	}

	return C.int(0)
}
