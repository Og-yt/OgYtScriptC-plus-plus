package main

type CaptureStats struct {
	TotalPackets  uint64
	DecodedLayers uint64
	DecodeErrors  uint64
	ReadErrors    uint64
	EthernetCount uint64
	IPv4Count     uint64
	IPv6Count     uint64
	TCPCount      uint64
	UDPCount      uint64
	PayloadBytes  uint64
}
