package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"fmt"
	"log"
	"net"
)

//export LookupHost
func LookupHost(hostName *C.char) C.int {
	host := C.GoString(hostName)

	ips, err := net.LookupHost(host)
	if err != nil {
		log.Fatalf("Failed to lookup host: %v", err)
	}

	fmt.Printf("IP addresses for %s:\n", host)
	for _, ip := range ips {
		fmt.Printf("- %s\n", ip)
	}

	return 0
}
