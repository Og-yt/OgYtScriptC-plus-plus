package main

/*
#include <stdint.h>
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"time"
	"unsafe"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
	"github.com/google/gopacket/pcap"
)

//export HandleWritePacketDataC
func HandleWritePacketDataC(iface *C.char, data *C.uint8_t, length C.int) C.int {
	if iface == nil || data == nil || length <= 0 {
		return -1
	}

	device := C.GoString(iface)

	handle, err := pcap.OpenLive(device, 65536, false, pcap.BlockForever)
	if err != nil {
		fmt.Printf("pcap.OpenLive(%s) error: %v\n", device, err)
		return -2
	}
	defer handle.Close()

	raw := C.GoBytes(unsafe.Pointer(data), length)
	if err := handle.WritePacketData(raw); err != nil {
		fmt.Printf("WritePacketData error: %v\n", err)
		return -3
	}

	return 0
}

func buildSampleUDPFrame() []byte {
	buf := gopacket.NewSerializeBuffer()
	opts := gopacket.SerializeOptions{
		FixLengths:       true,
		ComputeChecksums: true,
	}

	eth := &layers.Ethernet{
		SrcMAC:       []byte{0x02, 0x00, 0x00, 0x00, 0x00, 0x01},
		DstMAC:       []byte{0xff, 0xff, 0xff, 0xff, 0xff, 0xff},
		EthernetType: layers.EthernetTypeIPv4,
	}

	ip := &layers.IPv4{
		Version:  4,
		TTL:      64,
		SrcIP:    []byte{192, 168, 1, 10},
		DstIP:    []byte{192, 168, 1, 255},
		Protocol: layers.IPProtocolUDP,
	}

	udp := &layers.UDP{
		SrcPort: 54321,
		DstPort: 9999,
	}

	_ = udp.SetNetworkLayerForChecksum(ip)

	msg := gopacket.Payload([]byte("cgo WritePacketData"))
	if err := gopacket.SerializeLayers(buf, opts, eth, ip, udp, msg); err != nil {
		panic(err)
	}

	return buf.Bytes()
}

func main_sub_5() {
	cIface := C.CString("eth0")
	defer C.free(unsafe.Pointer(&cIface))

	frame := buildSampleUDPFrame()
	cBuf := (*C.uint8_t)(C.CBytes(frame))
	defer C.free(unsafe.Pointer(cBuf))

	_ = time.Second

	rc := HandleWritePacketDataC(cIface, cBuf, C.int(len(frame)))
	if rc != 0 {
		fmt.Printf("WritePacketDataC failed with code %d\n", rc)
		return
	}

	fmt.Printf("Successfully transmitted %d bytes via Handle.WritePacketData\n", len(frame))
}
