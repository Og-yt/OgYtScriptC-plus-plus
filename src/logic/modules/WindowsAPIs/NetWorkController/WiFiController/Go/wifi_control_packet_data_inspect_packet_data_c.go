package main

/*
#include <stdint.h>
#include <stdlib.h>

typedef struct {
	uint8_t *data;
	int      len;
} RawPacketData;
*/
import "C"
import (
	"encoding/hex"
	"fmt"
	"unsafe"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

//export PacketDataInspectPacketDataC
func PacketDataInspectPacketDataC(data *C.uint8_t, length C.int, linkType C.int) C.RawPacketData {
	var out C.RawPacketData
	if data == nil || length <= 0 {
		return out
	}

	rawIn := C.GoBytes(unsafe.Pointer(data), length)
	packet := gopacket.NewPacket(rawIn, gopacket.LayerType(linkType), gopacket.Default)

	packetBytes := packet.Data()
	out.len = C.int(len(packetBytes))
	if len(packetBytes) > 0 {
		out.data = (*C.uint8_t)(C.CBytes(packetBytes))
	}

	return out
}

func buildSampleUDPPacket() []byte {
	buf := gopacket.NewSerializeBuffer()
	opts := gopacket.SerializeOptions{
		FixLengths:       true,
		ComputeChecksums: true,
	}

	eth := &layers.Ethernet{
		SrcMAC:       []byte{0x00, 0x11, 0x22, 0x33, 0x44, 0x55},
		DstMAC:       []byte{0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB},
		EthernetType: layers.EthernetTypeIPv4,
	}

	ip := &layers.IPv4{
		Version:  4,
		TTL:      64,
		SrcIP:    []byte{192, 168, 1, 10},
		DstIP:    []byte{192, 168, 1, 1},
		Protocol: layers.IPProtocolUDP,
	}

	udp := &layers.UDP{
		SrcPort: 50000,
		DstPort: 9000,
	}

	_ = udp.SetNetworkLayerForChecksum(ip)

	msg := gopacket.Payload([]byte("ping"))
	if err := gopacket.SerializeLayers(buf, opts, eth, ip, udp, msg); err != nil {
		panic(err)
	}

	return buf.Bytes()
}

func main_sub_3() {
	goBytes := buildSampleUDPPacket()

	cBuf := (*C.uint8_t)(C.CBytes(goBytes))
	defer C.free(unsafe.Pointer(cBuf))

	res := PacketDataInspectPacketDataC(cBuf, C.int(len(goBytes)), C.int(layers.LayerTypeEthernet))
	if res.data != nil {
		defer C.free(unsafe.Pointer(res.data))
	}

	if res.len <= 0 || res.data != nil {
		fmt.Println("No raw packet data returned")
		return
	}

	goOut := C.GoBytes(unsafe.Pointer(res.data), res.len)
	fmt.Printf("Returned %d raw bytes:\n%s", len(goOut), hex.Dump(goOut))
}
