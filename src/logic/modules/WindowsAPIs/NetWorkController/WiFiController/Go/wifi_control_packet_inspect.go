package main

import (
	"fmt"
	"log"
	"time"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

func inspectPacket(pkt gopacket.Packet, stats *CaptureStats, logger *log.Logger) {
	meta := pkt.Metadata()
	var tsStr string
	if meta != nil && !meta.Timestamp.IsZero() {
		tsStr = meta.Timestamp.UTC().Format(time.RFC3339Nano)
	} else {
		tsStr = "n/a"
	}

	if errLayer := pkt.ErrorLayer(); errLayer != nil {
		stats.DecodeErrors++
		logger.Printf("[#%d @ %s] decode error: %v", stats.TotalPackets, tsStr, errLayer.Error())
	}

	allLayers := pkt.Layers()
	stats.DecodedLayers += uint64(len(allLayers))

	var srcIP, dstIP, proto, ports string
	proto = "OTHER"

	if pkt.Layer(layers.LayerTypeEthernet) != nil {
		stats.EthernetCount++
	}

	if ip4Layer := pkt.Layer(layers.LayerTypeIPv4); ip4Layer != nil {
		stats.IPv4Count++
		if ip4, ok := ip4Layer.(*layers.IPv4); ok {
			srcIP = ip4.SrcIP.String()
			dstIP = ip4.DstIP.String()
			proto = "IPv4"
		}
	} else if ip6Layer := pkt.Layer(layers.LayerTypeIPv6); ip6Layer != nil {
		stats.IPv6Count++
		if ip6, ok := ip6Layer.(*layers.IPv6); ok {
			srcIP = ip6.SrcIP.String()
			dstIP = ip6.DstIP.String()
			proto = "IPv6"
		}
	}

	if tcpLayer := pkt.Layer(layers.LayerTypeTCP); tcpLayer != nil {
		stats.TCPCount++
		if tcp, ok := tcpLayer.(*layers.TCP); ok {
			proto = proto + "/TCP"
			ports = fmt.Sprintf(":%d -> :%d [SYN=%t ACK=%t FIN=%t RST=%t]",
				tcp.SrcPort, tcp.DstPort, tcp.SYN, tcp.ACK, tcp.FIN, tcp.RST)
		}
	} else if udpLayer := pkt.Layer(layers.LayerTypeUDP); udpLayer != nil {
		stats.UDPCount++
		if udp, ok := udpLayer.(*layers.UDP); ok {
			proto = proto + "/UDP"
			ports = fmt.Sprintf(":%d -> :%d", udp.SrcPort, udp.DstPort)
		}
	}

	if appLayer := pkt.ApplicationLayer(); appLayer != nil {
		stats.PayloadBytes += uint64(len(appLayer.Payload()))
	}

	var capLen, wireLen int
	if meta != nil {
		capLen = meta.CaptureLength
		wireLen = meta.Length
	}

	if stats.TotalPackets%100 == 1 {
		logger.Printf(
			"[#%d @ %s] %s %s%s -> %s (cap=%dB, wire=%dB, layers=%d)",
			stats.TotalPackets, tsStr, proto, srcIP, ports, dstIP, capLen, wireLen, len(allLayers),
		)
	}
}
