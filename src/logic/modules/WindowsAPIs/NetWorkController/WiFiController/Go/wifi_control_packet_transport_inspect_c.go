package main

/*
#include <stdint.h>
#include <stdlib.h>

typedef enum
{
	TRANSPORT_NONE = 0,
	TRANSPORT_TCP  = 1,
	TRANSPORT_UDP  = 2,
	TRANSPORT_OTHER = 3
} TransportKind;

typedef struct
{
	int kind;
	uint16_t src_port;
	uint16_t dst_port;
	uint32_t tcp_seq;
	uint32_t tcp_ack;
	uint8_t  tcp_syn;
	uint8_t  tcp_ack_flag;
	uint8_t  tcp_fin;
	uint16_t udp_length;
} TransportInfo;

*/
import "C"
import (
	"fmt"
	"unsafe"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

//export PacketTransportInspectC
func PacketTransportInspectC(data *C.uint8_t, length C.int, linkType C.int) C.TransportInfo {
	var info C.TransportInfo
	if data == nil || length <= 0 {
		return info
	}

	raw := C.GoBytes(unsafe.Pointer(data), length)
	packet := gopacket.NewPacket(raw, gopacket.LayerType(linkType), gopacket.Default)

	transport := packet.TransportLayer()
	if transport == nil {
		info.kind = C.TRANSPORT_NONE
		return info
	}

	flow := transport.TransportFlow()
	info.src_port = C.uint16_t(parsePort(flow.Src().String()))
	info.dst_port = C.uint16_t(parsePort(flow.Dst().String()))

	switch transport.LayerType() {
	case layers.LayerTypeTCP:
		info.kind = C.TRANSPORT_TCP

		if tcp, ok := transport.(*layers.TCP); ok {
			info.src_port = C.uint16_t(tcp.SrcPort)
			info.dst_port = C.uint16_t(tcp.DstPort)
			info.tcp_seq = C.uint32_t(tcp.Seq)
			info.tcp_ack = C.uint32_t(tcp.Ack)

			if tcp.SYN {
				info.tcp_syn = 1
			}

			if tcp.ACK {
				info.tcp_ack_flag = 1
			}

			if tcp.FIN {
				info.tcp_fin = 1
			}
		}

	case layers.LayerTypeUDP:
		info.kind = C.TRANSPORT_UDP

		if udp, ok := transport.(*layers.UDP); ok {
			info.src_port = C.uint16_t(udp.SrcPort)
			info.dst_port = C.uint16_t(udp.DstPort)
			info.udp_length = C.uint16_t(udp.Length)
		}

	default:
		info.kind = C.TRANSPORT_OTHER
	}

	return info
}

func parsePort(s string) uint16 {
	var p uint16
	_, _ = fmt.Sscanf(s, "%d", &p)

	return p
}

func buildSampleTCPPacket() []byte {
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
		DstPort: 443,
		SYN:     true,
		Seq:     1000,
		Window:  65535,
	}

	_ = tcp.SetNetworkLayerForChecksum(ip)

	if err := gopacket.SerializeLayers(buf, opts, eth, ip, tcp, gopacket.Payload([]byte("hello"))); err != nil {
		panic(err)
	}

	return buf.Bytes()
}

func main_sub_1() {
	goBytes := buildSampleTCPPacket()

	cBuf := (*C.uint8_t)(C.CBytes(goBytes))
	defer C.free(unsafe.Pointer(cBuf))

	res := PacketTransportInspectC(cBuf, C.int(len(goBytes)), C.int(layers.LayerTypeEthernet))

	switch res.kind {
	case C.TRANSPORT_TCP:
		fmt.Printf("TCP %d -> %d | Seq=%d Ack=%d SYN=%d ACK=%d FIN=%d\n",
			res.src_port, res.dst_port, res.tcp_seq, res.tcp_ack,
			res.tcp_syn, res.tcp_ack_flag, res.tcp_fin,
		)
	case C.TRANSPORT_UDP:
		fmt.Printf("UDP %d -> %d | Length=%d\n",
			res.src_port, res.dst_port, res.udp_length,
		)
	case C.TRANSPORT_NONE:
		fmt.Println("No transport layer present")
	default:
		fmt.Println("Other transport layer")
	}
}
