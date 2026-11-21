package main

/*
#include <stdlib.h>
#include <stdint.h>
*/
import "C"

import (
	"context"
	"errors"
	"flag"
	"log"
	"os"
	"os/signal"
	"syscall"

	"github.com/google/gopacket"
	"github.com/google/gopacket/pcap"
)

//export PacketSourceNextPacketDetail
func PacketSourceNextPacketDetail() C.int {
	pcapPath := flag.String("pcap", "capture.pcap", "Path to .pcap file to inspect")
	bpfFilter := flag.String("bpf", "", "Optional BPF filter expression (e.g., 'tcp port 443')")
	lazy := flag.Bool("lazy", false, "Enable lazy layer decoding (single-goroutine use only)")
	noCopy := flag.Bool("no-copy", false, "Avoid copying underlying buffer (only safe if packet is not retained past next read)")
	maxPackets := flag.Uint64("max", 0, "Stop after N packets (0 = unlimited)")
	flag.Parse()

	logger := log.New(os.Stdout, "[packet-inspector]", log.LstdFlags|log.Lmicroseconds)

	handle, err := pcap.OpenOffline(*pcapPath)
	if err != nil {
		logger.Fatalf("failed to open pcap file %q: %v", *pcapPath, err)
	}
	defer handle.Close()

	if *bpfFilter != "" {
		if err := handle.SetBPFFilter(*bpfFilter); err != nil {
			logger.Fatalf("failed to set BPF filter %q: %v\n", *bpfFilter, err)
		}
		logger.Printf("applied BPF filter: %s", *bpfFilter)
	}

	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())
	packetSource.DecodeOptions = gopacket.DecodeOptions{
		Lazy:                     *lazy,
		NoCopy:                   *noCopy,
		SkipDecodeRecovery:       false,
		DecodeStreamsAsDatagrams: false,
	}

	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt, syscall.SIGTERM)
	defer stop()

	stats, err := consumePackets(ctx, packetSource, *maxPackets, logger)
	if err != nil && !errors.Is(err, context.Canceled) {
		logger.Fatalf("packet look terminated with error: %v", err)
	}

	printSummary(logger, stats)
	return C.int(0)
}
