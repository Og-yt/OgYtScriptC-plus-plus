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

//export LookupTXT
func LookupTXT() {
	domain := "golang.org"

	txtRecords, err := net.LookupTXT(domain)
	if err != nil {
		log.Fatalf("Failed to lookup TXT records: %v", err)
	}

	for i, record := range txtRecords {
		fmt.Printf("[%d] %s\n", i+1, record)
	}
}
