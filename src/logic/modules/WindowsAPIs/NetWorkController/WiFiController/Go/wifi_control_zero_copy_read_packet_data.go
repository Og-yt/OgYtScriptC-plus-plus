package main

/*
#include <stdint.h>
#include <stdio.h>

static void inspect_packet_in_c(const uint8_t *data, size_t len)
{
	if (len >= 14)
	{
		printf(":%zu, 0x%02x\n", len, data[0]);
	}
}
*/
import "C"
import (
	"fmt"
	"log"
	"unsafe"

	"github.com/google/gopacket/pcap"
)

//export ZeroCopyReadPacketData
func ZeroCopyReadPacketData(cDeviceCode C.int, cSnaplen C.int) C.int {
	snaplen := int32(cSnaplen)
	deviceCode := int32(cDeviceCode)
	device := DeviceId(deviceCode)

	handle, err := pcap.OpenLive(device, snaplen, true, pcap.BlockForever)
	if err != nil {
		log.Fatal(err)
	}
	defer handle.Close()

	for {
		data, ci, err := handle.ZeroCopyReadPacketData()
		if err != nil {
			fmt.Println("ERROR: ", err)
			break
		}

		if len(data) > 0 {
			ptr := (*C.uint8_t)(unsafe.Pointer(&data[0]))
			C.inspect_packet_in_c(ptr, C.size_t(len(data)))
		}

		_ = ci
	}

	return C.int(0)
}
