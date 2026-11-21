package main

import "log"

func printSummary(logger *log.Logger, s CaptureStats) {
	logger.Println("--- Capture Summary ---")
	logger.Printf("Total packets processed : %d", s.TotalPackets)
	logger.Printf("Total layers decoded    : %d", s.DecodedLayers)
	logger.Printf("Ethernet / IPv4 / IPv6  : %d / %d / %d", s.EthernetCount, s.IPv4Count, s.IPv6Count)
	logger.Printf("TCP / UDP               : %d / %d", s.TCPCount, s.UDPCount)
	logger.Printf("Application payload     : %d bytes", s.PayloadBytes)
	logger.Printf("Decode error layers     : %d", s.DecodeErrors)
	logger.Printf("Source read errors      : %d", s.ReadErrors)
}
