package main

/*
#include <stdint.h>

typedef struct
{
	char sourceIP[46];
	char destinationIP[46];
	uint16_t sourcePort;
	uint16_t destinationPort;
	uint8_t protocol;
	uint32_t packetSize;
} WiFiPacket;
*/
import "C"
import (
	"errors"
	"sync"
	"time"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
	"github.com/google/gopacket/pcap"
)

type packetInfo struct {
	sourceIP        string
	destinationIP   string
	sourcePort      uint16
	destinationPort uint16
	protocol        uint8
	packetSize      uint32
}

type captureSession struct {
	stop    chan struct{}
	done    chan struct{}
	packets chan packetInfo
}

var (
	captureMu sync.Mutex
	capture   *captureSession
)

func captureLoop(
	handle *pcap.Handle,
	session *captureSession,
) {
	defer close(session.done)
	defer handle.Close()

	for {
		select {
		case <-session.stop:
			return
		default:
		}

		data, _, err := handle.ReadPacketData()
		if err != nil {
			if errors.Is(err, pcap.NextErrorTimeoutExpired) {
				continue
			}

			return
		}

		packet := gopacket.NewPacket(
			data,
			handle.LinkType(),
			gopacket.Default,
		)

		info := packetInfo{
			packetSize: uint32(len(data)),
		}

		if ip := packet.Layer(
			layers.LayerTypeIPv4,
		); ip != nil {
			layer := ip.(*layers.IPv4)
			info.sourceIP = layer.SrcIP.String()
			info.destinationIP = layer.DstIP.String()
			info.protocol = uint8(layer.Protocol)
		} else if ip := packet.Layer(
			layers.LayerTypeIPv6,
		); ip != nil {
			layer := ip.(*layers.IPv6)
			info.sourceIP = layer.SrcIP.String()
			info.destinationIP = layer.DstIP.String()
			info.protocol = uint8(layer.NextHeader)
		} else {
			continue
		}

		if tcp := packet.Layer(
			layers.LayerTypeTCP,
		); tcp != nil {
			layer := tcp.(*layers.TCP)
			info.sourcePort = uint16(layer.SrcPort)
			info.destinationPort = uint16(layer.DstPort)
		} else if udp := packet.Layer(
			layers.LayerTypeUDP,
		); udp != nil {
			layer := udp.(*layers.UDP)
			info.sourcePort = uint16(layer.SrcPort)
			info.destinationPort = uint16(layer.DstPort)
		}

		select {
		case session.packets <- info:
		default:
			// Queue full: drop this packet.
		}
	}
}

//export StartWiFiCapture
func StartWiFiCapture(
	device *C.char,
) C.int {
	if device == nil {
		return -1
	}

	captureMu.Lock()
	defer captureMu.Unlock()

	if capture != nil {
		return -2
	}

	handle, err := pcap.OpenLive(
		C.GoString(device),
		65535,
		false,
		250*time.Millisecond,
	)

	if err != nil {
		return -3
	}

	if err := handle.SetBPFFilter(
		"ip or ip6",
	); err != nil {
		handle.Close()
		return -4
	}

	session := &captureSession{
		stop:    make(chan struct{}),
		done:    make(chan struct{}),
		packets: make(chan packetInfo, 1024),
	}

	capture = session
	go captureLoop(handle, session)

	return 0
}

func writeIP(dst []C.char, src string) {
	for i := range dst {
		dst[i] = 0
	}

	for i := 0; i < len(src) && i < len(dst)-1; i++ {
		dst[i] = C.char(src[i])
	}
}

//export GetWiFiPacket
func GetWiFiPacket(
	output *C.WiFiPacket,
) C.int {
	if output == nil {
		return -1
	}

	captureMu.Lock()
	session := capture
	captureMu.Unlock()

	if session == nil {
		return -2
	}

	select {
	case info := <-session.packets:
		writeIP(
			output.sourceIP[:],
			info.sourceIP,
		)
		writeIP(
			output.destinationIP[:],
			info.destinationIP,
		)

		output.sourcePort = C.uint16_t(info.sourcePort)
		output.destinationPort = C.uint16_t(info.destinationPort)
		output.protocol = C.uint8_t(info.protocol)
		output.packetSize = C.uint32_t(info.packetSize)

		return 1
	default:
		return 0
	}
}

//export StopWiFiCapture
func StopWiFiCapture() C.int {
	captureMu.Lock()
	defer captureMu.Unlock()

	if capture == nil {
		return -1
	}

	close(capture.stop)
	<-capture.done
	capture = nil

	return 0
}
