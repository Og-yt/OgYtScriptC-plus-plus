package main

/*
#include <stdlib.h>
*/

import "C"

import (
	"log"
	"net"
)

//export LookupPort
func LookupPort(svcType int) {
	network := "tcp"
	service := ""

	if svcType == 0 {
		service = "https"
	} else if svcType == 1 {
		service = "http"
	}

	_, err := net.LookupPort(network, service)
	if err != nil {
		log.Fatalf("Failed to lookup port: %v", err)
	}

	_, err = net.LookupPort("udp", "domain")
	if err != nil {
		log.Fatalf("Failed to lookup port: %v", err)
	}
}
