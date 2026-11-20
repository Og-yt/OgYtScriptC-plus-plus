package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"errors"
	"fmt"
	"io"
	"log"

	"github.com/google/gopacket"
	"github.com/google/gopacket/pcap"
)

//export NewPacketSourceErrorLivecapture
func NewPacketSourceErrorLivecapture(cFile *C.char) C.int {
	file := C.GoString(cFile)

	handle, err := pcap.OpenOffline(file)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())

	for {
		packet, err := packetSource.NextPacket()
		if errors.Is(err, io.EOF) {
			fmt.Println("")
			break
		}

		if err != nil {
			log.Printf("Reading error: %v\n", err)
			continue
		}

		fmt.Printf("[%s] %s\n", packet.Metadata().Timestamp, packet)
	}

	return C.int(0)
}
