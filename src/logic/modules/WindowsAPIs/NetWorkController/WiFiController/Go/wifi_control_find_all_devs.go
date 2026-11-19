package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"

	"github.com/google/gopacket/pcap"
)

//export FindAllDevs
func FindAllDevs() C.int {
	devices, err := pcap.FindAllDevs()
	if err != nil {
		return -1
	}

	idx := 0
	for _, device := range devices {
		fmt.Printf("[%d] %s", idx, device.Name)
		if device.Description != "" {
			fmt.Printf(" (%s)", device.Description)
		}

		fmt.Println()
		idx++
	}

	return C.int(0)
}
