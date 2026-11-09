package main

import (
	"fmt"
	"log"
	"net"
)

/*
#include <stdlib.h>
*/

//export LookupHost
func LookupHost() {
	host := "golang.org"

	ips, err := net.LookupHost(host)
	if err != nil {
		log.Fatalf("Failed to lookup host: %v", err)
	}

	fmt.Printf("IP addresses for %s:\n", host)
	for _, ip := range ips {
		fmt.Printf("- %s\n", ip)
	}
}
