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

//export LookupPort
func LookupPort(svcType int) {
	network := "tcp"
	service := ""
	if svcType == 0 {
		service := "https"
	} else if svc == 1 {
		service := "http"
	}

	port, err := net.LookupPort(network, service)
	if err != nil {
		log.Fatalf("Failed to lookup port: %v", err)
	}

	udpPort, err := net.LookupPort("udp", "domain")
	if err != nil {
		log.Fatalf("Failed to lookup port: %v", err)
	}
}