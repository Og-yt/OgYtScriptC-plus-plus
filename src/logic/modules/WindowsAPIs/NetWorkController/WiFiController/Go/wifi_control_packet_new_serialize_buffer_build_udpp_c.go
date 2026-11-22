package main

/*
#include <stdint.h>
#include <stdlib.h>

typedef struct {
	uint8_t *buf;
	int      len;
	int      err_code;
} SerializedPacket;
*/
import "C"
import (
	"encoding/hex"
	"fmt"
	"unsafe"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

//export PacketNewSerializeBufferBuildUDPPC
func PacketNewSerializeBufferBuildUDPPC(srcPort C.uint16_t, dstPort C.uint16_t, payload *C.char, payloadLen C.int) C.SerializedPacket {
	var out C.SerializedPacket

	buf := gopacket.NewSerializeBuffer()
	opts := gopacket.SerializeOptions{
		FixLengths:       true,
		ComputeChecksums: true,
	}

	eth := &layers.Ethernet{
		SrcMAC:       []byte{0x00, 0x11, 0x22, 0x33, 0x44, 0x55},
		DstMAC:       []byte{0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb},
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
		SrcPort: layers.UDPPort(srcPort),
		DstPort: layers.UDPPort(dstPort),
	}

	_ = udp.SetNetworkLayerForChecksum(ip)

	var appPayload []byte
	if payload != nil && payloadLen > 0 {
		appPayload = C.GoBytes(unsafe.Pointer(payload), payloadLen)
	}

	if err := gopacket.SerializeLayers(buf, opts, eth, ip, udp, gopacket.Payload(appPayload)); err != nil {
		out.err_code = 1
		return out
	}

	serialized := buf.Bytes()
	out.len = C.int(len(serialized))
	if len(serialized) > 0 {
		out.buf = (*C.uint8_t)(C.CBytes(serialized))
	}

	return out
}

func main_sub_4() {
	msg := "Hello from CGO"
	cMsg := C.CString(msg)
	defer C.free(unsafe.Pointer(cMsg))

	res := PacketNewSerializeBufferBuildUDPPC(54321, 9000, cMsg, C.int(len(msg)))
	if res.buf != nil {
		defer C.free(unsafe.Pointer(res.buf))
	}

	if res.err_code != 0 {
		fmt.Println("Failed to serialize packet")
		return
	}

	goBytes := C.GoBytes(unsafe.Pointer(res.buf), res.len)
	fmt.Printf("Serialized %d bytes using gopacket.NewSerializeBuffer:\n%s", len(goBytes), hex.Dump(goBytes))
}
