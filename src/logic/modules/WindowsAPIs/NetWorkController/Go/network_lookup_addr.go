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

//export LookupAddr
func LookupAddr() {
	ipAddr := "8.8.8.8"

	names, err := net.LookupAddr(ipAddr)
	if err != nil {
		log.Fatalf("Failed to lookup address: %v", err)
	}

	for _, name := range names {
		fmt.Printf("- %s\n", name)
	}
}