package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"fmt"
	"net"
	"os"
)

//export LookupCNAME
func LookupCNAME(hostName *C.char) C.int {
	host := C.GoString(hostName)

	_, err := net.LookupCNAME(host)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error looking up CNAME for %s: %v\n", host, err)
		os.Exit(1)
	}

	return 0
}
