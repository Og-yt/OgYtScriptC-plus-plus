package main

/*
#include <stdint.h>
#include <stdlib.h>

typedef struct {
	int      has_app_layer;
	uint8_t *payload;
	int      payload_len;
} ApplicationInfo;
*/
import "C"
import (
	"fmt"
	"unsafe"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

//export PacketAppInspectApplicationC
func PacketAppInspectApplicationC(data *C.uint8_t, length C.int, linkType C.int) C.ApplicationInfo {
	var info C.ApplicationInfo
	if data == nil || length <= 0 {
		return info
	}

	raw := C.GoBytes(unsafe.Pointer(data), length)
	packet := gopacket.NewPacket(raw, gopacket.LayerType(linkType), gopacket.Default)

	app := packet.ApplicationLayer()
	if app == nil {
		info.has_app_layer = 0
		return info
	}

	payload := app.Payload()
	info.has_app_layer = 1
	info.payload_len = C.int(len(payload))

	if len(payload) > 0 {
		info.payload = (*C.uint8_t)(C.CBytes(payload))
	}

	return info
}

func buildSampleHTTPPacket() []byte {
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
		DstIP:    []byte{93, 184, 216, 34},
		Protocol: layers.IPProtocolTCP,
	}

	tcp := &layers.TCP{
		SrcPort: 54321,
		DstPort: 80,
		PSH:     true,
		ACK:     true,
		Seq:     1001,
		Ack:     1,
		Window:  65535,
	}

	_ = tcp.SetNetworkLayerForChecksum(ip)

	httpPayload := gopacket.Payload([]byte("GET / HTTP/1.1\r\nHost: google.com\r\n\r\n"))
	if err := gopacket.SerializeLayers(buf, opts, eth, ip, tcp, httpPayload); err != nil {
		panic(err)
	}

	return buf.Bytes()
}

func main_sub_2() {
	goBytes := buildSampleHTTPPacket()

	cBuf := (*C.uint8_t)(C.CBytes(goBytes))
	defer C.free(unsafe.Pointer(cBuf))

	res := PacketAppInspectApplicationC(cBuf, C.int(len(goBytes)), C.int(layers.LayerTypeEthernet))
	if res.payload != nil {
		defer C.free(unsafe.Pointer(res.payload))
	}

	if res.has_app_layer == 0 {
		fmt.Println("No application layer payload present")
		return
	}

	goPayload := C.GoBytes(unsafe.Pointer(res.payload), res.payload_len)
	fmt.Printf("Application Payload (%d bytes): %q\n", len(goPayload), string(goPayload))
}
