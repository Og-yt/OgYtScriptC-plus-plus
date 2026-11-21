package main

import (
	"context"
	"errors"
	"io"
	"log"

	"github.com/google/gopacket"
)

func consumePackets(
	ctx context.Context,
	src *gopacket.PacketSource,
	maxPackets uint64,
	logger *log.Logger,
) (CaptureStats, error) {
	var stats CaptureStats

	for {
		if err := ctx.Err(); err != nil {
			return stats, err
		}

		pkt, err := src.NextPacket()
		if err != nil {
			if errors.Is(err, io.EOF) {
				logger.Println("reached end of packet stream (io.EOF)")
				return stats, nil
			}

			stats.ReadErrors++
			logger.Printf("NextPacket read error (#%d): %v", stats.ReadErrors, err)
			continue
		}

		stats.TotalPackets++
		inspectPacket(pkt, &stats, logger)

		if maxPackets > 0 && stats.TotalPackets >= maxPackets {
			logger.Printf("reached max packet limit (%d)", maxPackets)
			return stats, nil
		}
	}
}
