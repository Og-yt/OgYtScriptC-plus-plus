package main

/*
#include <stdint.h>
#include <stddef.h>
#include <string.h>

enum
{
	NET_KIND_NONE = 0,
	NET_KIND_IPV4 = 1,
	NET_KIND_IPV6 = 2,
	NET_KIND_OTHER = 3,
};

typedef struct
{
	int has_network_layer; // 1 if IPv4/IPv6/other L3 found, 0 if absent/truncated
	int kind;              // NET_KIND_*
	uint16_t ether_type;   // Host byte order
	uint8_t next_proto;    // IPv4 protocol or IPv6 next header
	uint8_t ttl_or_hop;    // IPv4 TTL or IPv6 Hop Limit
	uint16_t ip_id;        // IPv4 identification (0 for IPv6)
	uint16_t frag_offset;  // IPv4 fragment offset in 8-byte units (0 for IPv6)
	int more_fragments;    // IPv4 MF flag (0/1)
	int payload_len;       // Remaining bytes after L3 header within captured slice
	uint8_t src_ip[16];
	uint8_t dst_ip[16];
} CNetworkLayerInfo;

static CNetworkLayerInfo parse_eth_network_layer(const uint8_t* buf, size_t cap_len) {
	CNetworkLayerInfo info;
	memset(&info, 0, sizeof(info));

	if (buf == NULL || cap_len < 14)
	{
		return info; // Truncated before Ethernet header
	}

	uint16_t ethertype = ((uint16_t)buf[12] << 8) | (uint16_t)buf[13];
	size_t offset = 14;

	if (ethertype == 0x8100)
	{
		if (cap_len < 18)
		{
			return info;
		}
		ethertype = ((uint16_t)buf[16] << 8) | (uint16_t)buf[17];
		offset = 18;
	}

	info.ether_type = ethertype;

	if (ethertype == 0x0800) {
		if (cap_len < offset + 20)
		{
			return info;
		}
		const uint8_t* ip = buf + offset;
		uint8_t version = (ip[0] >> 4) & 0x0F;
		uint8_t ihl_words = ip[0] & 0x0F;
		size_t ip_hdr_len = (size_t)ihl_words * 4;

		if (version != 4 || ihl_words < 5 || cap_len < offset + ip_hdr_len)
		{
			return info;
		}

		uint16_t flags_frag = ((uint16_t)ip[6] << 8) | (uint16_t)ip[7];
		info.has_network_layer = 1;
		info.kind = NET_KIND_IPV4;
		info.ip_id = ((uint16_t)ip[4] << 8) | (uint16_t)ip[5];
		info.frag_offset = flags_frag & 0x1FFF;
		info.more_fragments = (flags_frag & 0x2000) != 0 ? 1 : 0;
		info.ttl_or_hop = ip[8];
		info.next_proto = ip[9];

		memcpy(info.src_ip, ip + 12, 4);
		memcpy(info.dst_ip, ip + 16, 4);

		size_t total_avail_after_hdr = cap_len - (offset + ip_hdr_len);
		uint16_t ip_total_len = ((uint16_t)ip[2] << 8) | (uint16_t)ip[3];
		if (ip_total_len >= ip_hdr_len)
		{
			size_t ip_payload = (size_t)ip_total_len - ip_hdr_len;
			info.payload_len = (int)(ip_payload < total_avail_after_hdr ? ip_payload : total_avail_after_hdr);
		}
		else
		{
			info.payload_len = (int)total_avail_after_hdr;
		}
		return info;
	}

	if (ethertype == 0x86DD)
	{
		if (cap_len < offset + 40)
		{
			return info;
		}
		const uint8_t* ip6 = buf + offset;
		uint8_t version = (ip6[0] >> 4) & 0x0F;
		if (version != 6)
		{
			return info;
		}

		uint32_t vtf = ((uint32_t)ip6[0] << 24) |
		               ((uint32_t)ip6[1] << 16) |
		               ((uint32_t)ip6[2] << 8)  |
		               (uint32_t)ip6[3];
		(void)vtf;

		uint16_t ipv6_payload_len = ((uint16_t)ip6[4] << 8) | (uint16_t)ip6[5];
		info.has_network_layer = 1;
		info.kind = NET_KIND_IPV6;
		info.next_proto = ip6[6];
		info.ttl_or_hop = ip6[7];

		memcpy(info.src_ip, ip6 + 8, 16);
		memcpy(info.dst_ip, ip6 + 24, 16);

		size_t avail_after_hdr = cap_len - (offset + 40);
		size_t plen = ipv6_payload_len;
		info.payload_len = (int)(plen < avail_after_hdr ? plen : avail_after_hdr);
		return info;
	}

	return info;
}
*/
import "C"
import (
	"errors"
	"flag"
	"fmt"
	"io"
	"log"
	"net"
	"os"
	"unsafe"

	"github.com/google/gopacket"
	"github.com/google/gopacket/layers"
	"github.com/google/gopacket/pcap"
)

type NetworkLayerInfo struct {
	HasNetworkLayer bool
	Kind            string
	SrcIP           string
	DstIP           string
	NextProto       uint8
	TTLOrHop        uint8
	IPv4ID          uint16
	FragOffset      uint16
	MoreFragments   bool
	PayloadLen      int
}

type CGONetworkSummary struct {
	TotalPackets   uint64
	WithNetwork    uint64
	WithoutNetwork uint64
	IPv4Packets    uint64
	IPv6Packets    uint64
	UniqueFlows    map[string]uint64
}

//export PacketNetworkLayerInspect
func PacketNetworkLayerInspect() C.int {
	pcapPath := flag.String("pcap", "capture.pcap", "Path to .pcap file to inspect")
	flag.Parse()

	logger := log.New(os.Stdout, "[cgo-netlayer] ", log.LstdFlags|log.Lmicroseconds)

	handle, err := pcap.OpenOffline(*pcapPath)
	if err != nil {
		logger.Fatalf("failed to open pcap file %q: %v", *pcapPath, err)
	}
	defer handle.Close()

	if handle.LinkType() != layers.LinkTypeEthernet {
		logger.Fatalf("expected Ethernet link type, got %s", handle.LinkType())
	}

	pktSource := gopacket.NewPacketSource(handle, handle.LinkType())
	summary := CGONetworkSummary{
		UniqueFlows: make(map[string]uint64),
	}

	for {
		pkt, err := pktSource.NextPacket()
		if err != nil {
			if errors.Is(err, io.EOF) {
				break
			}

			logger.Printf("read error: %v", err)
			continue
		}

		summary.TotalPackets++
		info := ExtractNetworkLayerCGO(pkt)

		if !info.HasNetworkLayer {
			summary.WithoutNetwork++
			continue
		}

		summary.WithNetwork++
		switch info.Kind {
		case "IPv4":
			summary.IPv4Packets++
		case "IPv6":
			summary.IPv6Packets++
		}

		flowkey := fmt.Sprintf("%s -> %s", info.SrcIP, info.DstIP)
		summary.UniqueFlows[flowkey]++

		if summary.TotalPackets%50 == 1 {
			logger.Printf(
				"[pkt #%d] %s flow = %s, proto = %d, ttl/hop = %d, fragOff = %d, mf = %t, netPayloadLen = %d",
				summary.TotalPackets, info.Kind, flowkey, info.NextProto,
				info.TTLOrHop, info.FragOffset, info.MoreFragments, info.PayloadLen,
			)
		}
	}

	logger.Println("--- CGO NetworkLayer Summary ---")
	logger.Printf("Total packets        : %d", summary.TotalPackets)
	logger.Printf("With NetworkLayer    : %d", summary.WithNetwork)
	logger.Printf("Without NetworkLayer : %d", summary.WithoutNetwork)
	logger.Printf("IPv4 packets         : %d", summary.IPv4Packets)
	logger.Printf("IPv6 packets         : %d", summary.IPv6Packets)
	logger.Printf("Distinct flows       : %d", len(summary.UniqueFlows))

	return C.int(0)
}

func ExtractNetworkLayerCGO(pkt gopacket.Packet) NetworkLayerInfo {
	raw := pkt.Data()
	if len(raw) == 0 {
		return NetworkLayerInfo{HasNetworkLayer: false}
	}

	cInfo := C.parse_eth_network_layer((*C.uint8_t)(unsafe.Pointer(&raw[0])), C.size_t(len(raw)))
	if cInfo.has_network_layer == 0 {
		return NetworkLayerInfo{HasNetworkLayer: false}
	}

	kind := "OTHER"
	addressLength := 0
	switch cInfo.kind {
	case C.NET_KIND_IPV4:
		kind = "IPv4"
		addressLength = net.IPv4len
	case C.NET_KIND_IPV6:
		kind = "IPv6"
		addressLength = net.IPv6len
	}

	srcIP := ""
	dstIP := ""
	if addressLength != 0 {
		srcIP = net.IP(C.GoBytes(unsafe.Pointer(&cInfo.src_ip[0]), C.int(addressLength))).String()
		dstIP = net.IP(C.GoBytes(unsafe.Pointer(&cInfo.dst_ip[0]), C.int(addressLength))).String()
	}

	return NetworkLayerInfo{
		HasNetworkLayer: true,
		Kind:            kind,
		SrcIP:           srcIP,
		DstIP:           dstIP,
		NextProto:       uint8(cInfo.next_proto),
		TTLOrHop:        uint8(cInfo.ttl_or_hop),
		IPv4ID:          uint16(cInfo.ip_id),
		FragOffset:      uint16(cInfo.frag_offset),
		MoreFragments:   cInfo.more_fragments != 0,
		PayloadLen:      int(cInfo.payload_len),
	}
}
