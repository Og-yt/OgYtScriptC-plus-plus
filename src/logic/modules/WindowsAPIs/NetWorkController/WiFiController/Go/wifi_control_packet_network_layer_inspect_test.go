package main

import (
	"net"
	"testing"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
)

func TestExtractNetworkLayerCGOIPv4Addresses(t *testing.T) {
	frame := make([]byte, 14+20)
	frame[12], frame[13] = 0x08, 0x00
	frame[14] = 0x45
	frame[16], frame[17] = 0, 20
	frame[22] = 64
	frame[23] = 6
	copy(frame[26:30], net.ParseIP("192.0.2.1").To4())
	copy(frame[30:34], net.ParseIP("198.51.100.2").To4())

	info := ExtractNetworkLayerCGO(gopacket.NewPacket(frame, layers.LayerTypeEthernet, gopacket.Default))

	if !info.HasNetworkLayer || info.Kind != "IPv4" {
		t.Fatalf("expected IPv4 network layer, got %+v", info)
	}
	if info.SrcIP != "192.0.2.1" || info.DstIP != "198.51.100.2" {
		t.Fatalf("unexpected IPv4 addresses: %s -> %s", info.SrcIP, info.DstIP)
	}
}

func TestExtractNetworkLayerCGOIPv6Addresses(t *testing.T) {
	frame := make([]byte, 14+40)
	frame[12], frame[13] = 0x86, 0xdd
	frame[14] = 0x60
	frame[20] = 17
	frame[21] = 64
	copy(frame[22:38], net.ParseIP("2001:db8::1").To16())
	copy(frame[38:54], net.ParseIP("2001:db8::2").To16())

	info := ExtractNetworkLayerCGO(gopacket.NewPacket(frame, layers.LayerTypeEthernet, gopacket.Default))

	if !info.HasNetworkLayer || info.Kind != "IPv6" {
		t.Fatalf("expected IPv6 network layer, got %+v", info)
	}
	if info.SrcIP != "2001:db8::1" || info.DstIP != "2001:db8::2" {
		t.Fatalf("unexpected IPv6 addresses: %s -> %s", info.SrcIP, info.DstIP)
	}
}
