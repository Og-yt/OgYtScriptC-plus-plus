package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"fmt"
	"net"
)

//export LookupAddr
func LookupAddr(ipAddress *C.char) C.int {
	if ipAddress == nil {
		return -1
	}

	ipAddr := C.GoString(ipAddress)
	names, err := net.LookupAddr(ipAddr)
	if err != nil {
		return -1
	}

	for _, name := range names {
		fmt.Printf("- %s\n", name)
	}
	return 0
}
