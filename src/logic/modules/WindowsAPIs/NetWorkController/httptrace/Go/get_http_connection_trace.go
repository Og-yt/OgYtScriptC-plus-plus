package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"
	"net/http"
	"net/http/httptrace"
)

//export GetHTPPConnectionTrace
func GetHTPPConnectionTrace(pmethod *C.char, pURL *C.char) C.int {
	method := C.GoString(pmethod)
	URL := C.GoString(pURL)

	req, err := http.NewRequest(method, URL, nil)
	if err != nil {
		log.Fatal(err)
	}

	trace := &httptrace.ClientTrace{
		GotConn: func(info httptrace.GotConnInfo) {
			fmt.Println("Reused:", info.Reused)
			fmt.Println("WasIdle:", info.WasIdle)
		},
		DNSDone: func(info httptrace.DNSDoneInfo) {
			fmt.Println("Addresses:", info.Addrs)
			fmt.Println("DNS Error:", info.Err)
		},
	}

	ctx := httptrace.WithClientTrace(
		req.Context(),
		trace,
	)

	req = req.WithContext(ctx)

	resp, err := http.DefaultTransport.RoundTrip(req)
	if err != nil {
		log.Fatal(err)
	}
	defer resp.Body.Close()

	fmt.Println("Status:", resp.Status)

	return C.int(0)
}
