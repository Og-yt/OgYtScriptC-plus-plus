package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"

	"github.com/google/gopacket"
	"github.com/google/gopacket/pcap"
)

//export OpenOffline
func OpenOffline(cFile *C.char) C.int {
	file := C.GoString(cFile)

	handle, err := pcap.OpenOffline(file)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	packetSource := gopacket.NewPacketSource(handle, handle.LinkType())
	for packet := range packetSource.Packets() {
		fmt.Println(packet)
	}

	return C.int(0)
}
